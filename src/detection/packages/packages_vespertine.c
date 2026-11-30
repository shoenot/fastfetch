#include "packages.h"

#include <vespertine/service.h>

static const uintptr_t VREG_CONNECT = 0x2101;
static const uint32_t VREG_COUNT = UINT32_C(0x4a04);

static const char* ffDetectPackagesVespertine(uint32_t* installed) {
    vespertine_service_t* session = NULL;
    vespertine_result_t* reply = NULL;
    const char* error = NULL;

    if (vespertine_service_open(
            "/System/Services/VRegistry", VREG_CONNECT, &session) != VESPERTINE_OK) {
        return "Could not connect to VReg";
    }

    if (vespertine_service_call(session, VREG_COUNT, NULL, 0, &reply) != VESPERTINE_OK) {
        error = "VReg Count call failed";
        goto cleanup;
    }

    uint32_t remoteStatus;
    const uint8_t* bytes;
    size_t length;
    if (vespertine_result_view(reply, &remoteStatus, &bytes, &length) != VESPERTINE_OK) {
        error = "Could not inspect the VReg Count reply";
        goto cleanup;
    }

    if (remoteStatus != 0) {
        error = "VReg rejected Count";
        goto cleanup;
    }

    uint64_t count;
    if (vespertine_result_as_u64(reply, &count) != VESPERTINE_OK) {
        error = "VReg Count reply did not contain a u64";
        goto cleanup;
    }

    if (count > UINT32_MAX) {
        error = "VReg Count exceeds Fastfetch's package count range";
        goto cleanup;
    }

    *installed = (uint32_t) count;

cleanup:
    vespertine_result_destroy(reply);
    vespertine_service_close(session);
    return error;
}

void ffDetectPackagesImpl(FFPackagesResult* result, FFPackagesOptions* options) {
    (void) options;

    uint32_t installed;
    if (ffDetectPackagesVespertine(&installed) == NULL) {
        result->nyx = installed;
    }
}
