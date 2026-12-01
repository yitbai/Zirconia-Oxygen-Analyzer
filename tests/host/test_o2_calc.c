/**
 * @file test_o2_calc.c
 * @brief 能斯特方程反解的边界与方向性测试
 *
 * 约定（见 Docs/业务逻辑.md）：输入为 ADS1115 采到的电压（V），输出单位为
 * 0.1 % Vol，显示时 ×10 得到百分比。
 */

#include "o2_calc.h"
#include "test_util.h"

int test_o2_calc(void)
{
    /* 参考气自洽：emf = 0 时测得的就是参考气浓度 20.6 %（输出单位 0.1 %） */
    CHECK_NEAR(O2_Calculate(0.0f, 700.0f), 2.060f, 0.001f);
    CHECK_NEAR(O2_Calculate(0.0f, 25.0f), 2.060f, 0.001f);   /* 与温度无关 */

    /* 方向性：emf 为正 → 样气比参考气稀 → 读数应更小 */
    CHECK(O2_Calculate(10.0f, 700.0f) < O2_Calculate(0.0f, 700.0f));
    CHECK(O2_Calculate(-10.0f, 700.0f) > O2_Calculate(0.0f, 700.0f));

    /* 温度补偿：同一 emf 下，温度升高 → 指数绝对值变小 → 读数回到参考值 */
    CHECK(O2_Calculate(10.0f, 800.0f) > O2_Calculate(10.0f, 600.0f));

    /* 非物理输入 */
    CHECK_NEAR(O2_Calculate(0.0f, 700.0f) * 10.0f, 20.6f, 0.01f);  /* 换算成百分比 */
    CHECK_NEAR(O2_Calculate(10.0f, -300.0f), -1.0f, 1e-6f);         /* 开氏温度 < 1 K */
    CHECK_NEAR(O2_Calculate(200.0f, 700.0f), -1.0f, 1e-6f);         /* 指数超出 ±50 */

    return 0;
}
