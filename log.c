
#include "log.h"

#include <stdarg.h>

void log_init(void)
{
    #ifdef LOG_USE_RTT
    SEGGER_RTT_Init();
    #endif
}

#ifdef LOG_USE_RTT

#include <stdint.h>
#include <stdio.h>

const char *log_timestamp_str(void)
{
  static char buf[32];
  (void)snprintf(buf, sizeof(buf), "[%lu]", (unsigned long)KOSAL_TIMSTAMP_TICK_MS());
  return buf;
}

void log_print_rtt(const char *tag, const char *type, const char *color, const char *fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  (void)SEGGER_RTT_printf(0, "%s%s%s%s", tag, color, log_timestamp_str(), type);
  (void)SEGGER_RTT_vprintf(0, fmt, &ap);
  (void)SEGGER_RTT_printf(0, "%s", RTT_CTRL_RESET);
  va_end(ap);
}

void log_infof(const char *tag, const char *fmt, ...)
{
  va_list ap;
  va_start(ap, fmt);
  (void)SEGGER_RTT_printf(0, "%s%s%s%s", tag, RTT_CTRL_TEXT_BRIGHT_WHITE, log_timestamp_str(),
                          "[LOG]");
  (void)SEGGER_RTT_vprintf(0, fmt, &ap);
  (void)SEGGER_RTT_printf(0, "%s", RTT_CTRL_RESET);
  va_end(ap);
}

#endif /* LOG_USE_RTT */

#ifdef LOG_USE_UART
#include "fifo.h"

static fifo_t log_fifo;
#define LOG_MAX_SIZE (512)
static uint8_t log_buffer[LOG_MAX_SIZE];
static uint8_t log_fifo_pool[10*LOG_MAX_SIZE];

void log_init(void)
{
    fifo_init(&log_fifo, log_fifo_pool, sizeof(log_fifo_pool));
}


void log_task(void)
{
    uint32_t fifo_used;
    fifo_used = fifo_get(&log_fifo, log_buffer, sizeof(log_buffer));
    if(fifo_used > 0)
    {

    }
}

#endif
