/**
 * @file      example_pwm.c
 * @brief     PWM 模块示例代码源文件
 * @author    huenrong (sgyhy1028@outlook.com)
 * @date      2026-02-16 16:25:44
 *
 * @copyright Copyright (c) 2026 huenrong
 *
 */

#include <stdio.h>

#include "gm_pwm.h"

#define PWM_CHIP_0  0
#define PWM_INDEX_0 0

/**
 * @brief 程序入口
 *
 * @param[in] argc: 参数个数
 * @param[in] argv: 参数列表
 *
 * @return 成功: 0
 * @return 失败: 其它
 */
int main(int argc, char *argv[])
{
    int ret = gm_pwm_export(PWM_CHIP_0, PWM_INDEX_0);
    if (ret != 0)
    {
        printf("export pwm failed. ret: %d\n", ret);

        return -1;
    }
    printf("export pwm success.\n");

    ret = gm_pwm_set_period(PWM_CHIP_0, PWM_INDEX_0, 1000000);
    if (ret != 0)
    {
        printf("set period failed. ret: %d\n", ret);

        return -1;
    }
    printf("set period success.\n");

    ret = gm_pwm_set_duty_cycle(PWM_CHIP_0, PWM_INDEX_0, 500000);
    if (ret != 0)
    {
        printf("set duty cycle failed. ret: %d\n", ret);

        return -1;
    }
    printf("set duty cycle success.\n");

    ret = gm_pwm_set_polarity(PWM_CHIP_0, PWM_INDEX_0, E_GM_PWM_POLARITY_NORMAL);
    if (ret != 0)
    {
        printf("set polarity failed. ret: %d\n", ret);

        return -1;
    }
    printf("set polarity success.\n");

    ret = gm_pwm_enable(PWM_CHIP_0, PWM_INDEX_0);
    if (ret != 0)
    {
        printf("enable pwm failed. ret: %d\n", ret);

        return -1;
    }

    ret = gm_pwm_unexport(PWM_CHIP_0, PWM_INDEX_0);
    if (ret != 0)
    {
        printf("unexport pwm failed. ret: %d\n", ret);

        return -1;
    }
    printf("unexport pwm success.\n");

    return 0;
}
