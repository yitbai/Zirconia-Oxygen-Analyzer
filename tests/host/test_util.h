/**
 * @file test_util.h
 * @brief 主机侧单测的最小断言工具（不依赖任何测试框架）
 *
 * 只做两件事：计数、失败时打印文件与行号。main() 根据失败数返回进程退出码，
 * 因此 `make test` 和 CI 都能直接用退出码判断成败。
 */

#ifndef TEST_UTIL_H
#define TEST_UTIL_H

#include <math.h>
#include <stdio.h>

extern int g_checks;
extern int g_failures;

#define CHECK(cond)                                                            \
    do {                                                                       \
        g_checks++;                                                            \
        if (!(cond)) {                                                         \
            g_failures++;                                                      \
            printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond);             \
        }                                                                      \
    } while (0)

#define CHECK_NEAR(actual, expected, tol)                                      \
    do {                                                                       \
        double a_ = (double)(actual);                                          \
        double e_ = (double)(expected);                                        \
        g_checks++;                                                            \
        if (!(fabs(a_ - e_) <= (double)(tol))) {                               \
            g_failures++;                                                      \
            printf("FAIL %s:%d  %s = %.6f，期望 %.6f（±%g）\n", __FILE__,      \
                   __LINE__, #actual, a_, e_, (double)(tol));                  \
        }                                                                      \
    } while (0)

int test_o2_calc(void);
int test_digital_filter(void);
int test_pid(void);

#endif /* TEST_UTIL_H */
