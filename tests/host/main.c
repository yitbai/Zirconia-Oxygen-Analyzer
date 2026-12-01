/**
 * @file main.c
 * @brief 主机侧单测入口：聚合各测试文件，按失败数决定退出码
 */

#include "test_util.h"

int g_checks = 0;
int g_failures = 0;

int main(void)
{
    printf("== o2_calc ==\n");
    test_o2_calc();
    printf("== digital_filter ==\n");
    test_digital_filter();
    printf("== pid ==\n");
    test_pid();

    printf("\n%d 项断言，%d 项失败\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
