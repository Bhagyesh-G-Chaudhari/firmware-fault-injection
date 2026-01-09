#include "sys/sys_recovery.h"
#include "sys/sys_events.h"

void recovery_init(recovery_cfg_t* cfg, uint32_t max_retries) {
    cfg->max_retries = max_retries;
    cfg->retries = 0;
}

recovery_result_t recovery_handle_failure(boot_meta_t* m, recovery_cfg_t* cfg) {
    // Retry policy: retry validation/update failures a limited number of times
    if (cfg->retries < cfg->max_retries) {
        cfg->retries++;
        events_inc(EVT_RECOVERY_RETRY);
        return REC_DEGRADED;
    }

    // If we were in a pending update, rollback to confirmed
    if (m->pending_update) {
        m->active = m->confirmed;
        m->pending_update = false;
        events_inc(EVT_RECOVERY_ROLLBACK);
        return REC_ROLLBACKED;
    }

    return REC_FAILED;
}
