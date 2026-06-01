#ifndef KOSAL_H
#define KOSAL_H

#include <stdint.h>
#include <stdbool.h>
#include "stm32f1xx_hal.h"


#ifdef __cplusplus
extern "C" {
#endif

#define KOSAL_TIMSTAMP_TICK_MS HAL_GetTick

/**
 * 高精度时间戳宏（基于 DWT 周期计数器）
 * 使用前需先调用 board_init()，其中会初始化 DWT
 */
#define KOSAL_TIMSTAMP_US()    dwt_get_us()
#define KOSAL_TIMSTAMP_MS()    dwt_get_ms()
#define KOSAL_TIMSTAMP_CYCLE() dwt_get_timestamp()

/**
 * 基于 DWT 的高精度阻塞延时（CPU 忙等）
 * 需要先调用 board_init() 初始化 DWT
 */
#define KOSAL_DELAY_US(us)    dwt_delay_us(us)
#define KOSAL_DELAY_MS(ms)    dwt_delay_ms(ms)

/* -------------------------------------------------------------------------- */
/* 临界区保护（全局中断控制）                                                  */
/* 基于 ARM Cortex-M PRIMASK，可嵌套使用（保存/恢复方式）                      */
/* 移植到其他平台时，在包含本头文件前定义以下宏即可覆盖                         */
/* -------------------------------------------------------------------------- */
#ifndef KOSAL_ENTER_CRITICAL

/** 声明临界区上下文变量（用于嵌套保存 PRIMASK 状态） */
#define KOSAL_CRITICAL_DECLARE()    uint32_t __kosal_primask_

/** 进入临界区（关全局中断），保存当前 PRIMASK */
#define KOSAL_ENTER_CRITICAL_SAVE() do {                \
    __kosal_primask_ = __get_PRIMASK();                 \
    __disable_irq();                                    \
} while (0)

/** 退出临界区，恢复保存的 PRIMASK */
#define KOSAL_EXIT_CRITICAL_RESTORE() do {              \
    __set_PRIMASK(__kosal_primask_);                    \
} while (0)

/** 进入临界区（关全局中断），不保存状态（不可嵌套） */
#define KOSAL_ENTER_CRITICAL()      __disable_irq()

/** 退出临界区（开全局中断） */
#define KOSAL_EXIT_CRITICAL()       __enable_irq()

#endif /* KOSAL_ENTER_CRITICAL */

#ifdef __cplusplus
}
#endif

#endif



