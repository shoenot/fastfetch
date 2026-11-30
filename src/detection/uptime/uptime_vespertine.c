#include "detection/uptime/uptime.h"

#include <time.h>
#include <vespertine/system.h>

const char* ffDetectUptime(FFUptimeResult* result) {
    struct vespertine_sysinfo info;
    if (vespertine_system_get_snapshot(&info, sizeof(info)) != VESPERTINE_OK)
        return "Could not read Vespertine system information";

    result->uptime = info.uptime_ns / UINT64_C(1000000);
    result->bootTime = 0;

    struct timespec now;
    if (clock_gettime(CLOCK_REALTIME, &now) == 0 && now.tv_sec >= 0) {
        uint64_t now_ms = (uint64_t) now.tv_sec * UINT64_C(1000) + (uint64_t) now.tv_nsec / UINT64_C(1000000);
        if (now_ms >= result->uptime)
            result->bootTime = now_ms - result->uptime;
    }
    return NULL;
}
