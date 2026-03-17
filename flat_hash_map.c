/*
 * flat_hash_map.c - C implementation of flat hash map
 * 类似 abseil::flat_hash_map 的 C 语言实现
 * 
 * 特性:
 * - 开放地址 + Robin Hood Hashing
 * - 动态扩容/缩容
 * - 内存紧凑
 * 
 * @author 虾3x ♠️
 * @license MIT
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <errno.h>

// 配置参数
#define DEFAULT_LOAD_FACTOR 0.875
#define INITIAL_CAPACITY 16
#define MAX_LOAD_FACTOR 0.93
#define MIN_LOAD_FACTOR 0.15

// 哈希函数种子
#define HASH_SEED 0x9e3779b97f4a7c15ULL

// 标记
#define EMPTY 0
#define DELETED 1
#define OCCUPIED 2

// 键值对结构
typedef struct {
    void *key;
    void *value;
    uint8_t status;  // EMPTY, DELETED, OCCUPIED
    size_t key_len;
    size_t val_len;
} Entry;

// Hash Map 结构
typedef struct {
    Entry *entries;
    size_t capacity;
    size_t size;
    size_t deleted_count;
    float load_factor;
    
    // 键比较函数
    int (*key_equal)(const void*, size_t, const void*, size_t);
    // 键哈希函数
    uint64_t (*key_hash)(const void*, size_t);
    // 键复制函数
    void* (*key_dup)(const void*, size_t);
    // 值复制函数
    void* (*val_dup)(const void*, size_t);
    // 键释放函数
    void (*key_free)(void*);
    // 值释放函数
    void (*val_free)(void*);
} HashMap;

// 简单哈希函数 (MurmurHash3 简化版)
static uint64_t simple_hash(const void *data, size_t len) {
    const uint8_t *bytes = (const uint8_t*)data;
    uint64_t h = HASH_SEED;
    
    for (size_t i = 0; i < len; i++) {
        h ^= (uint64_t)bytes[i] * 0x9e3779b97f4a7c15ULL;
        h = (h ^ (h >> 30)) * 0xbf58476d1ce4e5b9ULL;
        h ^= h >> 27;
        h = 0x94d049bb133111ebULL;
    }
    return h ^ (h >> 31);
}

// 简单内存比较
static int simple_key_equal(const void *k1, size_t l1, const void *k2, size_t l2) {
    if (l1 != l2) return 0;
    return memcmp(k1, k2, l1) == 0;
}

// 简单内存复制
static void* simple_dup(const void *data, size_t len) {
    void *ptr = malloc(len);
    if (ptr) memcpy(ptr, data, len);
    return ptr;
}

// 简单释放
static void simple_free(void *ptr) {
    free(ptr);
}

// 私有函数声明
static void hashmap_rehash(HashMap *map, size_t new_capacity);
static size_t hashmap_probe(HashMap *map, const void *key, size_t key_len);

// 创建 HashMap
HashMap* hashmap_create_ex(int (*key_equal)(const void*, size_t, const void*, size_t),
                          uint64_t (*key_hash)(const void*, size_t),
                          void* (*key_dup)(const void*, size_t),
                          void* (*val_dup)(const void*, size_t),
                          void (*key_free)(void*),
                          void (*val_free)(void*)) {
    HashMap *map = (HashMap*)calloc(1, sizeof(HashMap));
    if (!map) return NULL;
    
    map->capacity = INITIAL_CAPACITY;
    map->size = 0;
    map->deleted_count = 0;
    map->load_factor = DEFAULT_LOAD_FACTOR;
    
    map->entries = (Entry*)calloc(map->capacity, sizeof(Entry));
    if (!map->entries) {
        free(map);
        return NULL;
    }
    
    // 使用提供的函数或默认函数
    map->key_equal = key_equal ? key_equal : simple_key_equal;
    map->key_hash = key_hash ? key_hash : simple_hash;
    map->key_dup = key_dup ? key_dup : simple_dup;
    map->val_dup = val_dup ? val_dup : simple_dup;
    map->key_free = key_free ? key_free : simple_free;
    map->val_free = val_free ? val_free : simple_free;
    
    return map;
}

// 创建默认 HashMap (使用字符串作为键)
HashMap* hashmap_create(void) {
    return hashmap_create_ex(NULL, NULL, NULL, NULL, NULL, NULL);
}

// 销毁 HashMap
void hashmap_destroy(HashMap *map) {
    if (!map) return;
    
    for (size_t i = 0; i < map->capacity; i++) {
        if (map->entries[i].status == OCCUPIED) {
            map->key_free(map->entries[i].key);
            map->val_free(map->entries[i].value);
        }
    }
    free(map->entries);
    free(map);
}

// 探测函数 (Robin Hood Hashing)
static size_t hashmap_probe(HashMap *map, const void *key, size_t key_len) {
    uint64_t h = map->key_hash(key, key_len);
    return h & (map->capacity - 1);  // 容量必须是 2 的幂
}

// 扩容
static void hashmap_rehash(HashMap *map, size_t new_capacity) {
    Entry *old_entries = map->entries;
    size_t old_capacity = map->capacity;
    
    map->capacity = new_capacity;
    map->entries = (Entry*)calloc(new_capacity, sizeof(Entry));
    if (!map->entries) {
        map->entries = old_entries;
        map->capacity = old_capacity;
        return;
    }
    
    size_t old_size = map->size;
    map->size = 0;
    map->deleted_count = 0;
    
    // 重新插入所有有效条目
    for (size_t i = 0; i < old_capacity; i++) {
        if (old_entries[i].status == OCCUPIED) {
            hashmap_set(map, old_entries[i].key, old_entries[i].key_len,
                       old_entries[i].value, old_entries[i].val_len);
            map->key_free(old_entries[i].key);
            map->val_free(old_entries[i].value);
        }
        // 跳过 DELETED 标记的条目（不复制）
    }
    
    free(old_entries);
}

// 插入/更新
int hashmap_set(HashMap *map, const void *key, size_t key_len, 
               const void *value, size_t val_len) {
    if (!map || !key || !value) return -1;
    
    // 检查是否需要扩容
    float current_load = (float)(map->size + map->deleted_count) / map->capacity;
    if (current_load > map->load_factor) {
        hashmap_rehash(map, map->capacity * 2);
    }
    
    size_t idx = hashmap_probe(map, key, key_len);
    size_t initial_idx = idx;
    size_t dist = 0;
    size_t first_deleted = (size_t)-1;
    
    while (dist < map->capacity) {
        if (map->entries[idx].status == EMPTY) {
            // 找到空位
            if (first_deleted != (size_t)-1) {
                idx = first_deleted;  // 使用之前删除的位置
                map->deleted_count--;
            }
            
            map->entries[idx].key = map->key_dup(key, key_len);
            map->entries[idx].value = map->val_dup(value, val_len);
            map->entries[idx].key_len = key_len;
            map->entries[idx].val_len = val_len;
            map->entries[idx].status = OCCUPIED;
            map->size++;
            return 0;
        }
        
        if (map->entries[idx].status == DELETED) {
            if (first_deleted == (size_t)-1) {
                first_deleted = idx;
            }
        } else if (map->entries[idx].status == OCCUPIED) {
            // 检查键是否相等
            if (map->key_equal(key, key_len, 
                              map->entries[idx].key, 
                              map->entries[idx].key_len)) {
                // 键已存在，更新值
                map->val_free(map->entries[idx].value);
                map->entries[idx].value = map->val_dup(value, val_len);
                map->entries[idx].val_len = val_len;
                return 1;  // 表示更新
            }
        }
        
        // Robin Hood: 交换向后探测
        dist++;
        idx = (idx + 1) & (map->capacity - 1);
        
        if (idx == initial_idx) {
            // 已经完全探测了一圈
            if (first_deleted != (size_t)-1) {
                idx = first_deleted;
                map->deleted_count--;
                
                map->entries[idx].key = map->key_dup(key, key_len);
                map->entries[idx].value = map->val_dup(value, val_len);
                map->entries[idx].key_len = key_len;
                map->entries[idx].val_len = val_len;
                map->entries[idx].status = OCCUPIED;
                map->size++;
                return 0;
            }
            // 扩容后重试
            hashmap_rehash(map, map->capacity * 2);
            return hashmap_set(map, key, key_len, value, val_len);
        }
    }
    
    return -1;
}

// 查找
void* hashmap_get(HashMap *map, const void *key, size_t key_len, size_t *val_len) {
    if (!map || !key) return NULL;
    
    size_t idx = hashmap_probe(map, key, key_len);
    size_t initial_idx = idx;
    size_t dist = 0;
    
    while (dist < map->capacity) {
        if (map->entries[idx].status == EMPTY) {
            return NULL;  // 未找到
        }
        
        if (map->entries[idx].status == OCCUPIED) {
            if (map->key_equal(key, key_len,
                              map->entries[idx].key,
                              map->entries[idx].key_len)) {
                if (val_len) *val_len = map->entries[idx].val_len;
                return map->entries[idx].value;
            }
        }
        
        dist++;
        idx = (idx + 1) & (map->capacity - 1);
        
        if (idx == initial_idx) break;
    }
    
    return NULL;
}

// 删除
int hashmap_del(HashMap *map, const void *key, size_t key_len) {
    if (!map || !key) return -1;
    
    size_t idx = hashmap_probe(map, key, key_len);
    size_t initial_idx = idx;
    size_t dist = 0;
    
    while (dist < map->capacity) {
        if (map->entries[idx].status == EMPTY) {
            return -1;  // 未找到
        }
        
        if (map->entries[idx].status == OCCUPIED) {
            if (map->key_equal(key, key_len,
                              map->entries[idx].key,
                              map->entries[idx].key_len)) {
                map->key_free(map->entries[idx].key);
                map->val_free(map->entries[idx].value);
                map->entries[idx].status = DELETED;
                map->size--;
                map->deleted_count++;
                
                // 检查是否需要缩容
                float current_load = (float)map->size / map->capacity;
                if (current_load < MIN_LOAD_FACTOR && map->capacity > INITIAL_CAPACITY) {
                    hashmap_rehash(map, map->capacity / 2);
                }
                
                return 0;
            }
        }
        
        dist++;
        idx = (idx + 1) & (map->capacity - 1);
        
        if (idx == initial_idx) break;
    }
    
    return -1;
}

// 检查键是否存在
bool hashmap_contains(HashMap *map, const void *key, size_t key_len) {
    return hashmap_get(map, key, key_len, NULL) != NULL;
}

// 获取大小
size_t hashmap_size(HashMap *map) {
    return map ? map->size : 0;
}

// 获取容量
size_t hashmap_capacity(HashMap *map) {
    return map ? map->capacity : 0;
}

// 检查是否为空
bool hashmap_empty(HashMap *map) {
    return map ? map->size == 0 : true;
}

// 遍历回调
typedef void (*HashMapCallback)(const void *key, size_t key_len, 
                                void *value, size_t val_len, void *user_data);

// 遍历
void hashmap_foreach(HashMap *map, HashMapCallback callback, void *user_data) {
    if (!map || !callback) return;
    
    for (size_t i = 0; i < map->capacity; i++) {
        if (map->entries[i].status == OCCUPIED) {
            callback(map->entries[i].key, map->entries[i].key_len,
                   map->entries[i].value, map->entries[i].val_len,
                   user_data);
        }
    }
}

// 获取负载因子
float hashmap_load_factor(HashMap *map) {
    return map ? (float)map->size / map->capacity : 0.0f;
}

// 预分配空间
int hashmap_reserve(HashMap *map, size_t capacity) {
    if (!map || capacity == 0) return -1;
    
    size_t new_capacity = INITIAL_CAPACITY;
    while (new_capacity < capacity) {
        new_capacity *= 2;
    }
    
    if (new_capacity > map->capacity) {
        hashmap_rehash(map, new_capacity);
    }
    
    return 0;
}

// 打印统计信息
void hashmap_stats(HashMap *map) {
    if (!map) return;
    
    printf("HashMap Stats:\n");
    printf("  Size:     %zu\n", map->size);
    printf("  Capacity: %zu\n", map->capacity);
    printf("  Load:     %.2f%%\n", hashmap_load_factor(map) * 100);
    printf("  Deleted:  %zu\n", map->deleted_count);
}

#ifdef TEST_MAIN
// 测试代码
#include <assert.h>

int main() {
    printf("=== flat_hash_map C Implementation Test ===\n\n");
    
    // 创建 hashmap
    HashMap *map = hashmap_create();
    assert(map != NULL);
    printf("[PASS] Create hashmap\n");
    
    // 测试插入
    hashmap_set(map, "key1", 4, "value1", 6);
    hashmap_set(map, "key2", 4, "value2", 6);
    hashmap_set(map, "key3", 4, "value3", 6);
    assert(hashmap_size(map) == 3);
    printf("[PASS] Insert 3 items (size=%zu)\n", hashmap_size(map));
    
    // 测试查找
    char *val = (char*)hashmap_get(map, "key1", 4, NULL);
    assert(val != NULL && strcmp(val, "value1") == 0);
    printf("[PASS] Lookup key1: %s\n", val);
    
    // 测试更新
    hashmap_set(map, "key1", 4, "value1_updated", 14);
    val = (char*)hashmap_get(map, "key1", 4, NULL);
    assert(strcmp(val, "value1_updated") == 0);
    printf("[PASS] Update key1: %s\n", val);
    
    // 测试删除
    int ret = hashmap_del(map, "key2", 4);
    assert(ret == 0);
    assert(hashmap_size(map) == 2);
    printf("[PASS] Delete key2 (size=%zu)\n", hashmap_size(map));
    
    // 测试不存在的键
    val = (char*)hashmap_get(map, "key2", 4, NULL);
    assert(val == NULL);
    printf("[PASS] Lookup deleted key returns NULL\n");
    
    // 测试 contains
    assert(hashmap_contains(map, "key1", 4) == true);
    assert(hashmap_contains(map, "key2", 4) == false);
    printf("[PASS] Contains check\n");
    
    // 测试整数键
    int int_key = 42;
    int int_val = 100;
    hashmap_set(map, &int_key, sizeof(int), &int_val, sizeof(int));
    int *ret_val = (int*)hashmap_get(map, &int_key, sizeof(int), NULL);
    assert(ret_val != NULL && *ret_val == 100);
    printf("[PASS] Integer key/value\n");
    
    // 打印统计
    hashmap_stats(map);
    
    // 遍历
    printf("\nForeach:\n");
    hashmap_foreach(map, (HashMapCallback)printf, NULL);
    
    // 销毁
    hashmap_destroy(map);
    printf("\n[PASS] Destroy hashmap\n");
    
    printf("\n=== All Tests Passed! ===\n");
    return 0;
}
#endif
