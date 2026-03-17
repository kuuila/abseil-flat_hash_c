/*
 * flat_hash_map.h - C implementation of flat hash map
 * 类似 abseil::flat_hash_map 的 C 语言实现
 * 
 * @author 虾3x ♠️
 * @license MIT
 */

#ifndef FLAT_HASH_MAP_H
#define FLAT_HASH_MAP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Hash Map 结构 (不透明指针)
typedef struct HashMap HashMap;

// 回调函数类型
typedef void (*HashMapCallback)(const void *key, size_t key_len, 
                                void *value, size_t val_len, void *user_data);

// 键比较函数类型
typedef int (*KeyEqualFunc)(const void*, size_t, const void*, size_t);
// 键哈希函数类型
typedef uint64_t (*KeyHashFunc)(const void*, size_t);
// 复制函数类型
typedef void* (*DupFunc)(const void*, size_t);
// 释放函数类型
typedef void (*FreeFunc)(void*);

// ===== 创建/销毁 =====

// 创建默认 HashMap (使用内存比较)
HashMap* hashmap_create(void);

// 创建自定义 HashMap (自定义函数)
HashMap* hashmap_create_ex(KeyEqualFunc key_equal,
                          KeyHashFunc key_hash,
                          DupFunc key_dup,
                          DupFunc val_dup,
                          FreeFunc key_free,
                          FreeFunc val_free);

// 销毁 HashMap
void hashmap_destroy(HashMap *map);

// ===== 插入/更新/删除/查找 =====

// 插入或更新键值对
// 返回: 0=插入, 1=更新, -1=错误
int hashmap_set(HashMap *map, const void *key, size_t key_len,
               const void *value, size_t val_len);

// 查找键对应的值
// val_len: 可选，返回值的长度
// 返回: 值指针，未找到返回 NULL
void* hashmap_get(HashMap *map, const void *key, size_t key_len, size_t *val_len);

// 删除键值对
// 返回: 0=成功, -1=未找到/错误
int hashmap_del(HashMap *map, const void *key, size_t key_len);

// 检查键是否存在
bool hashmap_contains(HashMap *map, const void *key, size_t key_len);

// ===== 属性 =====

// 获取大小
size_t hashmap_size(HashMap *map);

// 获取容量
size_t hashmap_capacity(HashMap *map);

// 检查是否为空
bool hashmap_empty(HashMap *map);

// 获取负载因子
float hashmap_load_factor(HashMap *map);

// ===== 工具函数 =====

// 预分配空间
int hashmap_reserve(HashMap *map, size_t capacity);

// 遍历
void hashmap_foreach(HashMap *map, HashMapCallback callback, void *user_data);

// 打印统计信息
void hashmap_stats(HashMap *map);

// ===== 便捷宏 =====

// 字符串键操作
#define hashmap_set_str(map, k, v) hashmap_set(map, k, strlen(k)+1, v, strlen(v)+1)
#define hashmap_get_str(map, k) ((char*)hashmap_get(map, k, strlen(k)+1, NULL))
#define hashmap_del_str(map, k) hashmap_del(map, k, strlen(k)+1)
#define hashmap_contains_str(map, k) hashmap_contains(map, k, strlen(k)+1)

// 整数键操作
#define hashmap_set_int(map, k, v) hashmap_set(map, &k, sizeof(int), &v, sizeof(int))
#define hashmap_get_int(map, k) (*((int*)hashmap_get(map, &k, sizeof(int), NULL)))
#define hashmap_del_int(map, k) hashmap_del(map, &k, sizeof(int))

// 长整型键操作
#define hashmap_set_long(map, k, v) hashmap_set(map, &k, sizeof(long), &v, sizeof(long))
#define hashmap_get_long(map, k) (*((long*)hashmap_get(map, &k, sizeof(long), NULL)))

// 指针键操作
#define hashmap_set_ptr(map, k, v) hashmap_set(map, &k, sizeof(void*), &v, sizeof(void*))
#define hashmap_get_ptr(map, k) (*((void**)hashmap_get(map, &k, sizeof(void*), NULL)))

#ifdef __cplusplus
}
#endif

#endif /* FLAT_HASH_MAP_H */
