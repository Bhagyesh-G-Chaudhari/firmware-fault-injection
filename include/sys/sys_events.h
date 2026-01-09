#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef enum {
    EVT_BOOT_START = 0,
    EVT_VALIDATE_A_OK,
    EVT_VALIDATE_A_FAIL,
    EVT_VALIDATE_B_OK,
    EVT_VALIDATE_B_FAIL,
    EVT_UPDATE_START,
    EVT_UPDATE_FAIL,
    EVT_UPDATE_SUCCESS,
    EVT_RECOVERY_RETRY,
    EVT_RECOVERY_ROLLBACK,
    EVT_WATCHDOG_RESET,
    EVT_COUNT
} event_id_t;

typedef struct {
    uint32_t counts[EVT_COUNT];
} event_counters_t;

void events_init(void);
void events_inc(event_id_t id);
uint32_t events_get(event_id_t id);
const event_counters_t* events_all(void);
const char* event_name(event_id_t id);
