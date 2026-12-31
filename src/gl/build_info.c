#include <stdio.h>
#include "gl4es.h"
#include "build_info.h"
#include "logs.h"
#include "../../version.h"

// NOTE: deliberately calls LogPrintf_NoPrefix() directly instead of
// SHUT_LOGD()/LOGD(): release builds define GL4ES_SILENCE_MESSAGES, which
// compiles out every per-call debug call site, but the one-line startup
// banner must survive so users/launchers can still identify the library
// and its version at runtime. The caller already honors LIBGL_NOBANNER
// before invoking this (see initialize_gl4es()).
void print_build_infos() {
    LogPrintf_NoPrefix("Sky Wrapper (SW) v%d.%d.%d built on %s %s", MAJOR, MINOR, REVISION, __DATE__, __TIME__);
}
