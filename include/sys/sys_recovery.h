#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "sys_boot.h"

typedef enum {
    REC_OK = 0,
    REC_DEGRADED,
    REC_ROLLBACKED,
    REC_FAILED
} recovery_result_t;

typedef struct {
    uint32_t max_retries;
    uint32_t retries;
} recovery_cfg_t;

void recovery_init(recovery_cfg_t* cfg, uint32_t max_retries);

// Called when a step fails (validate/apply/boot self-test).
recovery_result_t recovery_handle_failure(boot_meta_t* m, recovery_cfg_t* cfg);
