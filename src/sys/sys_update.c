#include "sys/sys_update.h"
#include "sys/sys_events.h"
#include "platform/platform.h"
#include "platform/plat_log.h"
#include "fi/fi_points.h"
#include "sys/sys_boot.h"

bool update_apply_to_inactive(const uint8_t* new_img, uint32_t size, boot_meta_t* m) {
    events_inc(EVT_UPDATE_START);

    platform_ctx_t* p = platform_get();
    if (fi_should_fault(&p->fi, FI_UPDATE_APPLY)) {
        plat_log_warn("Fault injected: UPDATE_APPLY forced failure");
        events_inc(EVT_UPDATE_FAIL);
        return false;
    }

    // Inactive slot:
    slot_t target = (m->active == SLOT_A) ? SLOT_B : SLOT_A;

    if (!boot_install_image(target, new_img, size, m)) {
        events_inc(EVT_UPDATE_FAIL);
        return false;
    }

    // Activate it, but not confirmed yet
    m->active = target;
    m->pending_update = true;

    events_inc(EVT_UPDATE_SUCCESS);
    return true;
}
