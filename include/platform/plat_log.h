#pragma once
#include <stdarg.h>

void plat_log_init(void);
void plat_log_info(const char* fmt, ...);
void plat_log_warn(const char* fmt, ...);
void plat_log_err (const char* fmt, ...);
