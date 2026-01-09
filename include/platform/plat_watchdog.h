#pragma once
#include <stdbool.h>
#include <stdint.h>

void plat_watchdog_init(uint32_t timeout_ms);
bool plat_watchdog_kick(void);
bool plat_watchdog_expired(void);
void plat_watchdog_force_expire(void);
