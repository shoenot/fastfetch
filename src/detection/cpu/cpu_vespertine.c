#include "detection/cpu/cpu.h"
#include <vespertine/system.h>

const char* ffDetectCPUImpl(const FFCPUOptions* options, FFCPUResult* cpu) {
    (void) options;
    struct vespertine_sysinfo info;
    if (vespertine_system_get_snapshot(&info, sizeof(info)) != VESPERTINE_OK)
        return "Could not read Vespertine system information";

    if (info.cpu_model_len > sizeof(info.cpu_model))
        return "Invalid CPU information in Vespertine system snapshot";

    ffStrbufSetNS(&cpu->name, info.cpu_model_len, (const char*) info.cpu_model);
    cpu->coresOnline = (uint16_t) info.online_logical_cpus;

    return NULL;
}
