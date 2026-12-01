/**
 * @file test_digital_filter.c
 * @brief 两级数字滤波的窗口语义与退化输入测试
 */

#include "digital_filter.h"
#include "test_util.h"

int test_digital_filter(void)
{
    float buf[4];

    /* ---- 滑动平均：窗口未填满时除以实际点数 ---- */
    DigitalFilter_Mean_t mean;
    DigitalFilter_MeanInit(&mean, buf, 4);

    CHECK_NEAR(DigitalFilter_MeanUpdate(&mean, 1.0f), 1.0f, 1e-6f);
    CHECK_NEAR(DigitalFilter_MeanUpdate(&mean, 2.0f), 1.5f, 1e-6f);
    CHECK_NEAR(DigitalFilter_MeanUpdate(&mean, 3.0f), 2.0f, 1e-6f);

    /* 窗口填满后是 4 点算术平均 */
    CHECK_NEAR(DigitalFilter_MeanUpdate(&mean, 4.0f), 2.5f, 1e-6f);

    /* 后续按环形覆盖：丢掉最旧的 1，窗口变为 2,3,4,5 → 3.5 */
    CHECK_NEAR(DigitalFilter_MeanUpdate(&mean, 5.0f), 3.5f, 1e-6f);

    /* ---- 退化输入：不崩、不产生 NaN，原值透传 ---- */
    CHECK_NEAR(DigitalFilter_MeanUpdate(NULL, 7.0f), 7.0f, 1e-6f);
    DigitalFilter_MeanInit(&mean, NULL, 4); /* 缓冲区为空 → 退化为透传 */
    CHECK_NEAR(DigitalFilter_MeanUpdate(&mean, 7.0f), 7.0f, 1e-6f);

    /* ---- 一阶惯性：首帧直通，之后按 α 逼近 ---- */
    DigitalFilter_Inertia_t inertia;
    DigitalFilter_InertiaInit(&inertia, 0.2f);

    CHECK_NEAR(DigitalFilter_InertiaUpdate(&inertia, 10.0f), 10.0f, 1e-6f);
    CHECK_NEAR(DigitalFilter_InertiaUpdate(&inertia, 20.0f), 12.0f, 1e-6f);
    CHECK_NEAR(DigitalFilter_InertiaUpdate(&inertia, 20.0f), 13.6f, 1e-6f);

    /* α 越界时回落到 1.0（不滤波），不会把输出算成常数 */
    DigitalFilter_InertiaInit(&inertia, 0.0f);
    CHECK_NEAR(DigitalFilter_InertiaUpdate(&inertia, 5.0f), 5.0f, 1e-6f);
    CHECK_NEAR(DigitalFilter_InertiaUpdate(&inertia, 9.0f), 9.0f, 1e-6f);

    DigitalFilter_InertiaInit(&inertia, 1.5f);
    CHECK_NEAR(DigitalFilter_InertiaUpdate(&inertia, 9.0f), 9.0f, 1e-6f);

    CHECK_NEAR(DigitalFilter_InertiaUpdate(NULL, 3.0f), 3.0f, 1e-6f);

    return 0;
}
