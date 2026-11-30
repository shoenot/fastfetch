#include "common/processing.h"
#include "detection/os/os.h"
#include "detection/terminalsize/terminalsize.h"

#include <sys/ioctl.h>
#include <unistd.h>

bool ffDetectTerminalSize(FFTerminalSizeResult* result, bool fastOnly) {
    (void) fastOnly;
    *result = (FFTerminalSizeResult) {};

    struct winsize size = {};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) < 0)
        return false;

    *result = (FFTerminalSizeResult) {
        .rows = size.ws_row,
        .columns = size.ws_col,
        .width = size.ws_xpixel,
        .height = size.ws_ypixel,
    };
    return result->rows > 0 && result->columns > 0;
}

void ffDetectOSImpl(FFOSResult* os) {
    ffStrbufSetStatic(&os->name, "Vespertine");
    ffStrbufSetStatic(&os->prettyName, "Vespertine");
    ffStrbufSetStatic(&os->id, "vespertine");
}

const char* ffProcessSpawn(char* const argv[], FFProcessOutputType useOutput,
    FFNativeFD stdinFd, FFProcessHandle* outHandle) {
    (void) argv;
    (void) useOutput;
    (void) stdinFd;
    (void) outHandle;
    return "Process spawning is unavailable on this Fastfetch build";
}

const char* ffProcessReadOutput(FFProcessHandle* handle, FFstrbuf* buffer) {
    (void) handle;
    (void) buffer;
    return "Process output is unavailable on this Fastfetch build";
}
