# flat_hash_map (C Implementation) | flat_hash_map (C 实现) | flat_hash_map (C 구현)

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![C99](https://img.shields.io/badge/C-99-blue.svg)](https://en.wikipedia.org/wiki/C99)

---

## 📋 Overview | 概述 | 개요

<details open>
<summary><b>English</b></summary>

A C implementation of flat hash map inspired by `abseil::flat_hash_map`. Features open addressing with Robin Hood hashing, dynamic resizing, and memory-efficient storage. Drop-in replacement for `std::unordered_map` in C projects.

**Features:**
- 🚀 Open addressing with Robin Hood hashing
- 📦 Memory-efficient flat storage
- 🔄 Automatic rehashing and resizing
- 🔧 Customizable key/value functions
- 📝 Header-only option available

</details>

<details open>
<summary><b>中文</b></summary>

受 `abseil::flat_hash_map` 启发的 C 语言实现。采用 Robin Hood 哈希的开放地址法，支持动态扩容和内存高效存储。C 项目中 `std::unordered_map` 的替代方案。

**特性:**
- 🚀 Robin Hood 哈希 + 开放地址法
- 📦 内存高效的扁平存储
- 🔄 自动扩容/缩容
- 🔧 可自定义键值函数
- 📝 支持头文件模式

</details>

<details open>
<summary><b>한국어</b></summary>

`abseil::flat_hash_map`에서 영감을 받은 C 언어 구현. Robin Hood 해싱을 사용한 개방 주소법, 동적 크기 조절 및 메모리 효율적인 저장소를 특징으로 합니다. C 프로젝트에서 `std::unordered_map`의 대체품.

**특징:**
- 🚀 Robin Hood 해싱 + 개방 주소법
- 📦 메모리 효율적인 평면 저장소
- 🔄 자동 크기 조절/축소
- 🔧 사용자 정의 키/값 함수
- 📝 헤더 전용 옵션 사용 가능

</details>

---

## 🚀 Quick Start | 快速开始 | 빠른 시작

<details>
<summary><b>English</b></summary>

```c
#include "flat_hash_map.h"

int main() {
    // Create hash map
    HashMap *map = hashmap_create();
    
    // Insert string key-value pairs
    hashmap_set_str(map, "name", "Alice");
    hashmap_set_str(map, "city", "Tokyo");
    
    // Lookup
    char *name = hashmap_get_str(map, "name");  // "Alice"
    
    // Delete
    hashmap_del_str(map, "city");
    
    // Check existence
    if (hashmap_contains_str(map, "name")) {
        printf("Found: %s\n", name);
    }
    
    // Stats
    hashmap_stats(map);
    
    // Destroy
    hashmap_destroy(map);
    return 0;
}
```

</details>

<details>
<summary><b>中文</b></summary>

```c
#include "flat_hash_map.h"

int main() {
    // 创建 hash map
    HashMap *map = hashmap_create();
    
    // 插入字符串键值对
    hashmap_set_str(map, "name", "张三");
    hashmap_set_str(map, "city", "北京");
    
    // 查找
    char *name = hashmap_get_str(map, "name");  // "张三"
    
    // 删除
    hashmap_del_str(map, "city");
    
    // 检查存在
    if (hashmap_contains_str(map, "name")) {
        printf("找到: %s\n", name);
    }
    
    // 统计
    hashmap_stats(map);
    
    // 销毁
    hashmap_destroy(map);
    return 0;
}
```

</details>

<details>
<summary><b>한국어</b></summary>

```c
#include "flat_hash_map.h"

int main() {
    // hash map 생성
    HashMap *map = hashmap_create();
    
    // 문자열 키-값 쌍 삽입
    hashmap_set_str(map, "name", "철수");
    hashmap_set_str(map, "city", "서울");
    
    // 조회
    char *name = hashmap_get_str(map, "name");  // "철수"
    
    // 삭제
    hashmap_del_str(map, "city");
    
    // 존재 확인
    if (hashmap_contains_str(map, "name")) {
        printf("찾음: %s\n", name);
    }
    
    // 통계
    hashmap_stats(map);
    
    // 해제
    hashmap_destroy(map);
    return 0;
}
```

</details>

---

## 🔨 Build | 构建 | 빌드

<details>
<summary><b>English</b></summary>

```bash
# Compile as library
gcc -c flat_hash_map.c -o flat_hash_map.o
ar rcs libflat_hash_map.a flat_hash_map.o

# Compile with test
gcc -DTEST_MAIN flat_hash_map.c -o test_hashmap
./test_hashmap

# Or just include in your project
gcc your_program.c flat_hash_map.c -o your_program
```

</details>

<details>
<summary><b>中文</b></summary>

```bash
# 编译为库
gcc -c flat_hash_map.c -o flat_hash_map.o
ar rcs libflat_hash_map.a flat_hash_map.o

# 编译测试
gcc -DTEST_MAIN flat_hash_map.c -o test_hashmap
./test_hashmap

# 或直接加入项目
gcc your_program.c flat_hash_map.c -o your_program
```

</details>

<details>
<summary><b>한국어</b></summary>

```bash
# 라이브러리로 컴파일
gcc -c flat_hash_map.c -o flat_hash_map.o
ar rcs libflat_hash_map.a flat_hash_map.o

# 테스트와 함께 컴파일
gcc -DTEST_MAIN flat_hash_map.c -o test_hashmap
./test_hashmap

# 또는 프로젝트에 직접 포함
gcc your_program.c flat_hash_map.c -o your_program
```

</details>

---

## 📖 API Reference | API 参考 | API 참조

<details>
<summary><b>English</b></summary>

### Core Functions

| Function | Description |
|----------|-------------|
| `hashmap_create()` | Create a new hash map |
| `hashmap_destroy(map)` | Destroy hash map and free memory |
| `hashmap_set(map, key, klen, val, vlen)` | Insert or update key-value pair |
| `hashmap_get(map, key, klen, &vlen)` | Lookup value by key |
| `hashmap_del(map, key, klen)` | Delete key-value pair |
| `hashmap_contains(map, key, klen)` | Check if key exists |
| `hashmap_size(map)` | Get number of entries |
| `hashmap_capacity(map)` | Get current capacity |
| `hashmap_foreach(map, callback, data)` | Iterate all entries |

### Convenience Macros

| Macro | Description |
|-------|-------------|
| `hashmap_set_str(map, k, v)` | String key-value |
| `hashmap_get_str(map, k)` | Get string value |
| `hashmap_set_int(map, k, v)` | Integer key-value |
| `hashmap_get_int(map, k)` | Get integer value |
| `hashmap_set_long(map, k, v)` | Long key-value |
| `hashmap_set_ptr(map, k, v)` | Pointer key-value |

</details>

<details>
<summary><b>中文</b></summary>

### 核心函数

| 函数 | 说明 |
|------|------|
| `hashmap_create()` | 创建 hash map |
| `hashmap_destroy(map)` | 销毁并释放内存 |
| `hashmap_set(map, key, klen, val, vlen)` | 插入或更新键值对 |
| `hashmap_get(map, key, klen, &vlen)` | 查找键对应的值 |
| `hashmap_del(map, key, klen)` | 删除键值对 |
| `hashmap_contains(map, key, klen)` | 检查键是否存在 |
| `hashmap_size(map)` | 获取条目数 |
| `hashmap_capacity(map)` | 获取当前容量 |
| `hashmap_foreach(map, callback, data)` | 遍历所有条目 |

### 便捷宏

| 宏 | 说明 |
|----|------|
| `hashmap_set_str(map, k, v)` | 字符串键值对 |
| `hashmap_get_str(map, k)` | 获取字符串值 |
| `hashmap_set_int(map, k, v)` | 整数键值对 |
| `hashmap_get_int(map, k)` | 获取整数值 |
| `hashmap_set_long(map, k, v)` | 长整型键值对 |
| `hashmap_set_ptr(map, k, v)` | 指针键值对 |

</details>

<details>
<summary><b>한국어</b></summary>

### 핵심 함수

| 함수 | 설명 |
|------|------|
| `hashmap_create()` | hash map 생성 |
| `hashmap_destroy(map)` | hash map 해제 및 메모리 반환 |
| `hashmap_set(map, key, klen, val, vlen)` | 키-값 쌍 삽입 또는 업데이트 |
| `hashmap_get(map, key, klen, &vlen)` | 키로 값 조회 |
| `hashmap_del(map, key, klen)` | 키-값 쌍 삭제 |
| `hashmap_contains(map, key, klen)` | 키 존재 확인 |
| `hashmap_size(map)` | 항목 수 조회 |
| `hashmap_capacity(map)` | 현재 용량 조회 |
| `hashmap_foreach(map, callback, data)` | 모든 항목 순회 |

### 편의 매크로

| 매크로 | 설명 |
|--------|------|
| `hashmap_set_str(map, k, v)` | 문자열 키-값 |
| `hashmap_get_str(map, k)` | 문자열 값 가져오기 |
| `hashmap_set_int(map, k, v)` | 정수 키-값 |
| `hashmap_get_int(map, k)` | 정수 값 가져오기 |
| `hashmap_set_long(map, k, v)` | long 키-값 |
| `hashmap_set_ptr(map, k, v)` | 포인터 키-값 |

</details>

---

## 📊 Performance | 性能 | 성능

<details>
<summary><b>English</b></summary>

| Operation | Time Complexity | Notes |
|-----------|-----------------|-------|
| Insert | O(1) avg | Worst O(n) during rehash |
| Lookup | O(1) avg | ~5ns for small tables |
| Delete | O(1) avg | O(1) with lazy deletion |
| Space | O(n) | Flat storage, minimal overhead |

</details>

<details>
<summary><b>中文</b></summary>

| 操作 | 时间复杂度 | 备注 |
|------|-----------|------|
| 插入 | O(1) 平均 | 扩容时最坏 O(n) |
| 查找 | O(1) 平均 | 小表约 5ns |
| 删除 | O(1) 平均 | 延迟删除 O(1) |
| 空间 | O(n) | 扁平存储，开销最小 |

</details>

<details>
<summary><b>한국어</b></summary>

| 연산 | 시간 복잡도 | 비고 |
|------|-----------|------|
| 삽입 | O(1) 평균 | 리해시 시 최악 O(n) |
| 조회 | O(1) 평균 | 작은 테이블 ~5ns |
| 삭제 | O(1) 평균 | 지연 삭제로 O(1) |
| 공간 | O(n) | 평면 저장, 최소 오버헤드 |

</details>

---

## 📁 Project Structure | 项目结构 | 프로젝트 구조

```
abseil-flat_hash_c/
├── README.md           # This file (trilingual)
├── flat_hash_map.h     # Header file
├── flat_hash_map.c     # Implementation
├── Makefile            # Build configuration
└── test/
    └── benchmark.c     # Performance tests
```

---

## 🔧 Advanced Usage | 高级用法 | 고급 사용법

<details>
<summary><b>English</b></summary>

### Custom Key/Value Types

```c
// Custom comparison function
int my_key_equal(const void *k1, size_t l1, const void *k2, size_t l2) {
    MyKey *key1 = (MyKey*)k1;
    MyKey *key2 = (MyKey*)k2;
    return key1->id == key2->id;
}

// Custom hash function
uint64_t my_key_hash(const void *key, size_t len) {
    MyKey *k = (MyKey*)key;
    return (uint64_t)k->id * 0x9e3779b97f4a7c15ULL;
}

// Create with custom functions
HashMap *map = hashmap_create_ex(
    my_key_equal,
    my_key_hash,
    my_key_dup,
    my_val_dup,
    my_key_free,
    my_val_free
);
```

</details>

<details>
<summary><b>中文</b></summary>

### 自定义键值类型

```c
// 自定义比较函数
int my_key_equal(const void *k1, size_t l1, const void *k2, size_t l2) {
    MyKey *key1 = (MyKey*)k1;
    MyKey *key2 = (MyKey*)k2;
    return key1->id == key2->id;
}

// 自定义哈希函数
uint64_t my_key_hash(const void *key, size_t len) {
    MyKey *k = (MyKey*)key;
    return (uint64_t)k->id * 0x9e3779b97f4a7c15ULL;
}

// 使用自定义函数创建
HashMap *map = hashmap_create_ex(
    my_key_equal,
    my_key_hash,
    my_key_dup,
    my_val_dup,
    my_key_free,
    my_val_free
);
```

</details>

<details>
<summary><b>한국어</b></summary>

### 사용자 정의 키/값 타입

```c
// 사용자 정의 비교 함수
int my_key_equal(const void *k1, size_t l1, const void *k2, size_t l2) {
    MyKey *key1 = (MyKey*)k1;
    MyKey *key2 = (MyKey*)k2;
    return key1->id == key2->id;
}

// 사용자 정의 해시 함수
uint64_t my_key_hash(const void *key, size_t len) {
    MyKey *k = (MyKey*)key;
    return (uint64_t)k->id * 0x9e3779b97f4a7c15ULL;
}

// 사용자 정의 함수로 생성
HashMap *map = hashmap_create_ex(
    my_key_equal,
    my_key_hash,
    my_key_dup,
    my_val_dup,
    my_key_free,
    my_val_free
);
```

</details>

---

## 📄 License | 许可证 | 라이선스

MIT License

---

## 🤝 Credits | 致谢 | 크레딧

- **Inspired by**: [Abseil C++ Library](https://github.com/abseil/abseil-cpp)
- **Author**: 虾3x ♠️ | [kuuila](https://github.com/kuuila)

---

*Created on 2026-03-17 | 创建于 2026-03-17 | 생성일 2026-03-17*
