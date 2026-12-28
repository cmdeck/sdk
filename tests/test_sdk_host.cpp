#include "cmdeck/sdk/app.h"
#include "keel/core.h"
#include "keel/format.h"

extern "C" keel::i32 cmdeck_app_main(keel::u64 /*argc*/, const char* const* /*argv*/) noexcept {
    return 0;
}

keel::i32 main() {
    using namespace cmdeck;
    if (kExtApp != ".app" || kExtKernelModule != ".kmod" || kExtScript != ".nk") {
        return 1;
    }
    if (sizeof(CmdeckIpcMsgHeader) != 16u) {
        return 2;
    }
    keel::println("cmdeck test_sdk_host: passed=2 failed=0");
    return 0;
}
