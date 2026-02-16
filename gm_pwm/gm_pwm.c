/**
 * @file      gm_pwm.c
 * @brief     PWM 模块源文件
 * @author    huenrong (sgyhy1028@outlook.com)
 * @date      2026-02-16 16:25:29
 *
 * @copyright Copyright (c) 2026 huenrong
 *
 */

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <inttypes.h>

#include "gm_pwm.h"

// PWM 路径
#define PWM_DIR                         "/sys/class/pwm"
#define PWM_CHIP_DIR(chip)              PWM_DIR "/pwmchip%d"
#define PWM_EXPORT_DIR(chip)            PWM_CHIP_DIR(chip) "/export"
#define PWM_UNEXPORT_DIR(chip)          PWM_CHIP_DIR(chip) "/unexport"
#define PWM_INDEX_DIR(chip, index)      PWM_CHIP_DIR(chip) "/pwm%d"
#define PWM_ENABLE_DIR(chip, index)     PWM_INDEX_DIR(chip, index) "/enable"
#define PWM_PERIOD_DIR(chip, index)     PWM_INDEX_DIR(chip, index) "/period"
#define PWM_DUTY_CYCLE_DIR(chip, index) PWM_INDEX_DIR(chip, index) "/duty_cycle"
#define PWM_POLARITY_DIR(chip, index)   PWM_INDEX_DIR(chip, index) "/polarity"

// buf 最大长度
#define BUF_MAX_LEN 128

int gm_pwm_export(const uint8_t chip, const uint8_t index)
{
    if (access(PWM_INDEX_DIR(chip, index), F_OK) == 0)
    {
        return 0;
    }

    int fd = open(PWM_EXPORT_DIR(chip), O_WRONLY);
    if (fd < 0)
    {
        return -1;
    }

    char buf[BUF_MAX_LEN] = {0};
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "%d", index);
    if (write(fd, buf, strlen(buf)) != strlen(buf))
    {
        close(fd);

        return -2;
    }

    close(fd);

    return 0;
}

int gm_pwm_unexport(const uint8_t chip, const uint8_t index)
{
    if (access(PWM_INDEX_DIR(chip, index), F_OK) != 0)
    {
        return 0;
    }

    int fd = open(PWM_UNEXPORT_DIR(chip), O_WRONLY);
    if (fd < 0)
    {
        return -1;
    }

    char buf[BUF_MAX_LEN] = {0};
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "%d", index);
    if (write(fd, buf, strlen(buf)) != strlen(buf))
    {
        close(fd);

        return -2;
    }

    close(fd);

    return 0;
}

int gm_pwm_set_period(const uint8_t chip, const uint8_t index, const uint64_t period_ns)
{
    if (access(PWM_INDEX_DIR(chip, index), F_OK) != 0)
    {
        return -1;
    }

    int enable_fd = open(PWM_ENABLE_DIR(chip, index), O_RDWR);
    if (enable_fd < 0)
    {
        return -2;
    }

    // 先记录 enable 状态
    char enable[4] = "";
    if (read(enable_fd, enable, 1) < 0)
    {
        close(enable_fd);

        return -3;
    }

    if (strcmp(enable, "1") == 0)
    {
        // PWM 已经使能，需要先关闭
        if (write(enable_fd, "0", 1) != 1)
        {
            close(enable_fd);

            return -4;
        }
    }

    int period_fd = open(PWM_PERIOD_DIR(chip, index), O_WRONLY);
    if (period_fd < 0)
    {
        close(enable_fd);

        return -5;
    }

    char buf[BUF_MAX_LEN] = {0};
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "%" PRIu64, period_ns);
    if (write(period_fd, buf, strlen(buf)) != strlen(buf))
    {
        close(period_fd);
        close(enable_fd);

        return -6;
    }
    close(period_fd);

    // 恢复 enable
    if (write(enable_fd, enable, 1) != 1)
    {
        close(enable_fd);

        return -7;
    }

    close(enable_fd);

    return 0;
}

int gm_pwm_set_duty_cycle(const uint8_t chip, const uint8_t index, const uint64_t duty_cycle_ns)
{
    if (access(PWM_INDEX_DIR(chip, index), F_OK) != 0)
    {
        return -1;
    }

    int enable_fd = open(PWM_ENABLE_DIR(chip, index), O_RDWR);
    if (enable_fd < 0)
    {
        return -2;
    }

    // 先记录 enable 状态
    char enable[4] = "";
    if (read(enable_fd, enable, 1) < 0)
    {
        close(enable_fd);

        return -3;
    }

    if (strcmp(enable, "1") == 0)
    {
        // PWM 已经使能，需要先关闭
        if (write(enable_fd, "0", 1) != 1)
        {
            close(enable_fd);

            return -4;
        }
    }

    int duty_cycle_fd = open(PWM_DUTY_CYCLE_DIR(chip, index), O_WRONLY);
    if (duty_cycle_fd < 0)
    {
        close(enable_fd);

        return -5;
    }

    char buf[BUF_MAX_LEN] = {0};
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "%" PRIu64, duty_cycle_ns);
    if (write(duty_cycle_fd, buf, strlen(buf)) != strlen(buf))
    {
        close(duty_cycle_fd);
        close(enable_fd);

        return -6;
    }
    close(duty_cycle_fd);

    // 恢复 enable
    if (write(enable_fd, enable, 1) != 1)
    {
        close(enable_fd);

        return -7;
    }

    close(enable_fd);

    return 0;
}

int gm_pwm_set_polarity(const uint8_t chip, const uint8_t index, const gm_pwm_polarity_e polarity)
{
    if (access(PWM_INDEX_DIR(chip, index), F_OK) != 0)
    {
        return -1;
    }

    int fd = open(PWM_POLARITY_DIR(chip, index), O_WRONLY);
    if (fd < 0)
    {
        return -2;
    }

    char buf[BUF_MAX_LEN] = {0};
    memset(buf, 0, sizeof(buf));
    switch (polarity)
    {
    case E_GM_PWM_POLARITY_NORMAL:
    {
        snprintf(buf, sizeof(buf), "normal");

        break;
    }

    case E_GM_PWM_POLARITY_INVERSED:
    {
        snprintf(buf, sizeof(buf), "inversed");

        break;
    }

    default:
    {
        close(fd);

        return -3;
    }
    }

    if (write(fd, buf, strlen(buf)) != strlen(buf))
    {
        close(fd);

        return -4;
    }

    close(fd);

    return 0;
}

int gm_pwm_enable(const uint8_t chip, const uint8_t index)
{
    if (access(PWM_INDEX_DIR(chip, index), F_OK) != 0)
    {
        return -1;
    }

    int fd = open(PWM_ENABLE_DIR(chip, index), O_WRONLY);
    if (fd < 0)
    {
        return -2;
    }

    if (write(fd, "1", 1) != 1)
    {
        close(fd);

        return -3;
    }

    close(fd);

    return 0;
}

int gm_pwm_disable(const uint8_t chip, const uint8_t index)
{
    if (access(PWM_INDEX_DIR(chip, index), F_OK) != 0)
    {
        return -1;
    }

    int fd = open(PWM_ENABLE_DIR(chip, index), O_WRONLY);
    if (fd < 0)
    {
        return -2;
    }

    if (write(fd, "0", 1) != 1)
    {
        close(fd);

        return -3;
    }

    close(fd);

    return 0;
}
