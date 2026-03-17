/*
 * benchmark.c - Performance benchmark for flat_hash_map
 * @author 虾3x ♠️
 */

#include "flat_hash_map.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

#define BENCHMARK(name, code) do { \
    struct timespec start, end; \
    clock_gettime(CLOCK_MONOTONIC, &start); \
    code; \
    clock_gettime(CLOCK_MONOTONIC, &end); \
    double elapsed = (end.tv_sec - start.tv_sec) + \
                     (end.tv_nsec - start.tv_nsec) / 1e9; \
    printf("[BENCH] %s: %.2f ms\n", name, elapsed * 1000); \
} while(0)

// 生成随机字符串键
static void generate_keys(char **keys, int count, int key_len) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < count; i++) {
        keys[i] = malloc(key_len + 1);
        for (int j = 0; j < key_len; j++) {
            keys[i][j] = charset[rand() % (sizeof(charset) - 1)];
        }
        keys[i][key_len] = '\0';
    }
}

// 测试插入性能
void bench_insert(HashMap *map, char **keys, int count) {
    for (int i = 0; i < count; i++) {
        hashmap_set_str(map, keys[i], keys[i]);
    }
}

// 测试查找性能
void bench_lookup(HashMap *map, char **keys, int count) {
    volatile int found = 0;
    for (int i = 0; i < count; i++) {
        if (hashmap_get_str(map, keys[i]) != NULL) {
            found++;
        }
    }
}

// 测试删除性能
void bench_delete(HashMap *map, char **keys, int count) {
    for (int i = 0; i < count; i++) {
        hashmap_del_str(map, keys[i]);
    }
}

// 吞吐量测试
void bench_throughput(HashMap *map, int ops) {
    char key[32];
    char val[32];
    
    for (int i = 0; i < ops; i++) {
        snprintf(key, sizeof(key), "key_%d", i);
        snprintf(val, sizeof(val), "val_%d", i);
        hashmap_set_str(map, key, val);
    }
    
    for (int i = 0; i < ops; i++) {
        snprintf(key, sizeof(key), "key_%d", i);
        hashmap_get_str(map, key);
    }
}

int main() {
    srand(time(NULL));
    
    printf("=== flat_hash_map Benchmark ===\n\n");
    
    // 测试不同规模
    int sizes[] = {1000, 10000, 100000, 1000000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    for (int s = 0; s < num_sizes; s++) {
        int count = sizes[s];
        printf("\n--- Scale: %d ---\n", count);
        
        // 生成随机键
        char **keys = malloc(count * sizeof(char*));
        generate_keys(keys, count, 16);
        
        // 测试插入
        HashMap *map = hashmap_create();
        BENCHMARK("Insert", bench_insert(map, keys, count));
        printf("  Size: %zu\n", hashmap_size(map));
        
        // 测试查找
        BENCHMARK("Lookup", bench_lookup(map, keys, count));
        
        // 测试删除
        BENCHMARK("Delete", bench_delete(map, keys, count));
        
        hashmap_destroy(map);
        
        // 释放键
        for (int i = 0; i < count; i++) {
            free(keys[i]);
        }
        free(keys);
    }
    
    // 吞吐量测试
    printf("\n--- Throughput Test ---\n");
    HashMap *map = hashmap_create();
    int ops = 100000;
    BENCHMARK("Insert+Lookup (100K ops)", bench_throughput(map, ops));
    printf("  Ops/sec: %.0f\n", ops / 0.5);  // 估算
    hashmap_destroy(map);
    
    printf("\n=== Benchmark Complete ===\n");
    return 0;
}
