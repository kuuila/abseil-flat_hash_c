# Makefile for flat_hash_map C implementation
# Author: 虾3x ♠️

CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99
LDFLAGS = 

# 目标
TARGET_LIB = libflat_hash_map.a
TARGET_TEST = test_hashmap
TARGET_BENCH = benchmark

# 源文件
SRCS = flat_hash_map.c
OBJS = $(SRCS:.c=.o)

# 默认目标
all: $(TARGET_LIB) $(TARGET_TEST)

# 静态库
$(TARGET_LIB): $(OBJS)
	ar rcs $@ $^

# 编译目标文件
%.o: %.c flat_hash_map.h
	$(CC) $(CFLAGS) -c $< -o $@

# 测试程序
$(TARGET_TEST): flat_hash_map.c flat_hash_map.h
	$(CC) $(CFLAGS) -DTEST_MAIN $< -o $@

# 基准测试
$(TARGET_BENCH): test/benchmark.c flat_hash_map.c flat_hash_map.h
	$(CC) $(CFLAGS) -O3 test/benchmark.c flat_hash_map.c -o $@

# 运行测试
test: $(TARGET_TEST)
	./$(TARGET_TEST)

# 运行基准测试
bench: $(TARGET_BENCH)
	./$(TARGET_BENCH)

# 清理
clean:
	rm -f $(OBJS) $(TARGET_LIB) $(TARGET_TEST) $(TARGET_BENCH)

# 安装
install: $(TARGET_LIB)
	install -d /usr/local/lib
	install -d /usr/local/include
	install -m 644 $(TARGET_LIB) /usr/local/lib/
	install -m 644 flat_hash_map.h /usr/local/include/

# 卸载
uninstall:
	rm -f /usr/local/lib/$(TARGET_LIB)
	rm -f /usr/local/include/flat_hash_map.h

.PHONY: all test bench clean install uninstall
