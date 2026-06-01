#ifndef __LOG_H
#define __LOG_H
#include "kosal.h"

#define LOG_USE_RTT

#ifdef LOG_USE_RTT

#include "RTT_print/SEGGER_RTT.h"

#ifdef __cplusplus
extern "C" {
#endif
/* 时间戳须为字符串；勿将 HAL_GetTick() 等整数当作 %s 传入 */
const char *log_timestamp_str(void);
void log_init(void);
/* 实现见 log.c；宏将 LOG_TAG 传入以保留「每翻译单元」标签语义 */
void log_print_rtt(const char *tag, const char *type, const char *color, const char *fmt, ...);
void log_infof(const char *tag, const char *fmt, ...);

#ifdef __cplusplus
}
#endif

/* 在 #include "log.h" 之前 #define LOG_TAG "[模块名]"，未定义则使用 "[]" */
#ifndef LOG_TAG
#define LOG_TAG "[]"
#endif

/* 仅用尾部 ...，避免 ISO C++11「可变参数宏 ... 至少一个实参」告警 */
#define LOG_PRINT(type, color, ...) log_print_rtt(LOG_TAG, (type), (color), __VA_ARGS__)
#define LOG_CLEAR() SEGGER_RTT_WriteString(0, RTT_CTRL_CLEAR)
#define LOG(...) log_print_rtt(LOG_TAG, "", "", __VA_ARGS__)
#define LOG_INFO(...) log_infof(LOG_TAG, __VA_ARGS__)
#define LOG_WARNING(...) log_print_rtt(LOG_TAG, "[WAR]: ", RTT_CTRL_TEXT_BRIGHT_YELLOW, __VA_ARGS__)
#define LOG_ERROR(...) log_print_rtt(LOG_TAG, "[ERR]: ", RTT_CTRL_TEXT_BRIGHT_RED, __VA_ARGS__)
#else
#include "fifo.h"

#define LOG_CLEAR()
#define LOG(format, ...)
#define LOG_INFO(format, ...)
#define LOG_WARNING(format, ...)
#define LOG_ERROR(format, ...)

void log_task(void);
#endif


#define RTT_PRINTF(...)                SEGGER_RTT_printf(0, __VA_ARGS__)


#endif
