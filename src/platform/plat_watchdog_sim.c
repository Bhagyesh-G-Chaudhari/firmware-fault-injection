#include "platform/plat_watchdog.h"
#include "platform/platform.h"
#include "platform/plat_log.h"
#include "platform/plat_time.h"
#include "fi/fi_points.h"

static uint32_t g_timeout_ms = 0;
static uint64_t g_last_kick_ms = 0;
static bool g_forced_expire = false;

void plat_watchdog_init(uint32_t timeout_ms) {
    g_timeout_ms = timeout_ms;
    g_last_kick_ms = plat_time_ms();
    g_forced_expire = false;
}

bool plat_watchdog_kick(void) {
    platform_ctx_t* p = platform_get();
    if (fi_should_fault(&p->fi, FI_WATCHDOG_KICK)) {
        plat_log_warn("Fault injected: WATCHDOG_KICK dropped");
        return false;
    }
    g_last_kick_ms = plat_time_ms();
    return true;
}

bool plat_watchdog_expired(void) {
    if (g_forced_expire) return true;
    uint64_t now = plat_time_ms();
    return (g_timeout_ms > 0) && (now - g_last_kick_ms > g_timeout_ms);
}

void plat_watchdog_force_expire(void) {
    g_forced_expire = true;
}
