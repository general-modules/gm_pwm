/**
 * @file      gm_pwm.h
 * @brief     PWM 模块头文件
 * @author    huenrong (sgyhy1028@outlook.com)
 * @date      2026-02-16 16:25:36
 *
 * @copyright Copyright (c) 2026 huenrong
 *
 */

#ifndef __GM_PWM_H
#define __GM_PWM_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C"
{
#endif

#define GM_PWM_VERSION_MAJOR 1
#define GM_PWM_VERSION_MINOR 0
#define GM_PWM_VERSION_PATCH 1

// PWM 极性
typedef enum _gm_pwm_polarity_e
{
    E_GM_PWM_POLARITY_NORMAL = 0, // 正极性：高电平负载导通，低电平负载关闭
    E_GM_PWM_POLARITY_INVERSED,   // 负极性：低电平负载导通，高电平负载关闭
} gm_pwm_polarity_e;

/**
 * @brief 导出 PWM 到用户空间
 *
 * @param[in] chip : PWM 组
 * @param[in] index: PWM 通道
 *
 * @return 0 : 成功
 * @return <0: 失败
 */
int gm_pwm_export(const uint8_t chip, const uint8_t index);

/**
 * @brief 取消导出 PWM
 *
 * @param[in] chip: PWM 组
 *
 * @return 0 : 成功
 * @return <0: 失败
 */
int gm_pwm_unexport(const uint8_t chip, const uint8_t index);

/**
 * @brief 设置 PWM 周期
 *
 * @note 确保 period_ns >= duty_cycle_ns
 *
 * @param[in] chip     : PWM 组
 * @param[in] index    : PWM 通道
 * @param[in] period_ns: 周期（单位：纳秒）
 *
 * @return 0 : 成功
 * @return <0: 失败
 */
int gm_pwm_set_period(const uint8_t chip, const uint8_t index, const uint64_t period_ns);

/**
 * @brief 设置 PWM 占空比
 *
 * @note 确保 duty_cycle_ns <= period_ns
 *
 * @param[in] chip         : PWM 组
 * @param[in] index        : PWM 通道
 * @param[in] duty_cycle_ns: 占空比（单位：纳秒）
 *
 * @return 0 : 成功
 * @return <0: 失败
 */
int gm_pwm_set_duty_cycle(const uint8_t chip, const uint8_t index, const uint64_t duty_cycle_ns);

/**
 * @brief 设置 PWM 极性
 *
 * @param[in] chip    : PWM 组
 * @param[in] index   : PWM 通道
 * @param[in] polarity: 极性
 *
 * @return 0 : 成功
 * @return <0: 失败
 */
int gm_pwm_set_polarity(const uint8_t chip, const uint8_t index, const gm_pwm_polarity_e polarity);

/**
 * @brief 使能 PWM
 *
 * @param[in] chip : PWM 组
 * @param[in] index: PWM 通道
 *
 * @return 0 : 成功
 * @return <0: 失败
 */
int gm_pwm_enable(const uint8_t chip, const uint8_t index);

/**
 * @brief 禁用 PWM
 *
 * @param[in] chip : PWM 组
 * @param[in] index: PWM 通道
 *
 * @return 0 : 成功
 * @return <0: 失败
 */
int gm_pwm_disable(const uint8_t chip, const uint8_t index);

#ifdef __cplusplus
}
#endif

#endif // __GM_PWM_H
