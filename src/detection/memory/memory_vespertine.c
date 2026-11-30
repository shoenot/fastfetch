#include "memory.h"
#include <vespertine/system.h>

#include "memory.h"
#include <vespertine/system.h>

const char* ffDetectMemory(FFMemoryResult* ram)
{
    struct vespertine_sysinfo info;

    if (vespertine_system_get_snapshot(&info, sizeof(info)) != VESPERTINE_OK)
        return "Could not read Vespertine system information";

    ram->bytesTotal = info.managed_memory_bytes;
    ram->bytesUsed = info.managed_memory_bytes - info.free_memory_bytes;

    return NULL;
}
