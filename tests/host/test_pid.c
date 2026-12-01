/**
 * @file test_pid.c
 * @brief PID 的位置式输出、限幅与复位测试
 *
 * 这里只验证数值行为，不评价整定是否合理。已知缺陷（积分钳到输出限幅、
 * 未对 dt == 0 做保护）不在此断言，见 README「已知问题」。
 */

#include "pid.h"
#include "test_util.h"

int test_pid(void)
{
    PID_Controller pid;

    /* ---- 纯比例 ---- */
    PID_Init(&pid, 2.0f, 0.0f, 0.0f, 100.0f, -100.0f);
    CHECK_NEAR(PID_Compute(&pid, 10.0f, 0.0f, 0.1f), 20.0f, 1e-4f);

    /* ---- 纯积分：误差持续存在时输出线性增长 ---- */
    PID_Init(&pid, 0.0f, 1.0f, 0.0f, 100.0f, -100.0f);
    CHECK_NEAR(PID_Compute(&pid, 10.0f, 0.0f, 0.1f), 1.0f, 1e-4f);
    CHECK_NEAR(PID_Compute(&pid, 10.0f, 0.0f, 0.1f), 2.0f, 1e-4f);

    /* ---- 输出限幅 ---- */
    PID_Init(&pid, 1000.0f, 0.0f, 0.0f, 50.0f, -50.0f);
    CHECK_NEAR(PID_Compute(&pid, 10.0f, 0.0f, 0.1f), 50.0f, 1e-4f);
    CHECK_NEAR(PID_Compute(&pid, -10.0f, 0.0f, 0.1f), -50.0f, 1e-4f);

    /* ---- 抗积分饱和：积分项被钳在输出限幅内，不发生无限累积 ---- */
    PID_Init(&pid, 0.0f, 10.0f, 0.0f, 5.0f, -5.0f);
    for (int i = 0; i < 100; i++) {
        (void)PID_Compute(&pid, 10.0f, 0.0f, 0.1f);
    }
    CHECK_NEAR(pid.integral, 5.0f, 1e-4f);   /* 钳位值 = out_max */
    CHECK_NEAR(PID_Compute(&pid, 0.0f, 0.0f, 0.1f), 5.0f, 1e-4f); /* 误差归零后仍被钳住 */

    /* ---- 微分项作用在误差上 ---- */
    PID_Init(&pid, 0.0f, 0.0f, 1.0f, 100.0f, -100.0f);
    CHECK_NEAR(PID_Compute(&pid, 10.0f, 0.0f, 0.1f), 100.0f, 1e-4f); /* 首次跃变 */

    /* ---- 复位 ---- */
    PID_Init(&pid, 1.0f, 1.0f, 0.0f, 100.0f, -100.0f);
    (void)PID_Compute(&pid, 10.0f, 0.0f, 0.1f);
    PID_Reset(&pid);
    CHECK_NEAR(pid.integral, 0.0f, 1e-6f);
    CHECK_NEAR(pid.prev_error, 0.0f, 1e-6f);
    CHECK_NEAR(PID_Compute(&pid, 0.0f, 0.0f, 0.1f), 0.0f, 1e-6f);

    return 0;
}
