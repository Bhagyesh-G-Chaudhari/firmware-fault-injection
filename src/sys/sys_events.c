#include "sys/sys_events.h"
#include <string.h>

static event_counters_t g_evt;

void events_init(void) {
    memset(&g_evt, 0, sizeof(g_evt));
}

void events_inc(event_id_t id) {
    if (id < EVT_COUNT) g_evt.counts[id]++;
}

uint32_t events_get(event_id_t id) {
    if (id < EVT_COUNT) return g_evt.counts[id];
    return 0;
}

const event_counters_t* events_all(void) { return &g_evt; }

const char* event_name(event_id_t id) {
    switch (id) {
        case EVT_BOOT_START: return "BOOT_START";
        case EVT_VALIDATE_A_OK: return "VALIDATE_A_OK";
        case EVT_VALIDATE_A_FAIL: return "VALIDATE_A_FAIL";
        case EVT_VALIDATE_B_OK: return "VALIDATE_B_OK";
        case EVT_VALIDATE_B_FAIL: return "VALIDATE_B_FAIL";
        case EVT_UPDATE_START: return "UPDATE_START";
        case EVT_UPDATE_FAIL: return "UPDATE_FAIL";
        case EVT_UPDATE_SUCCESS: return "UPDATE_SUCCESS";
        case EVT_RECOVERY_RETRY: return "RECOVERY_RETRY";
        case EVT_RECOVERY_ROLLBACK: return "RECOVERY_ROLLBACK";
        case EVT_WATCHDOG_RESET: return "WATCHDOG_RESET";
        default: return "UNKNOWN";
    }
}
