#include "cmdeck/sdk/app.h"
#include "keel/core.h"
#include "keel/format.h"

extern "C" keel::i32 cmdeck_app_main(keel::u64 /*argc*/, const char* const* /*argv*/) noexcept {
    return 0;
}

keel::i32 main() {
    using namespace cmdeck;
    if constexpr (kExtApp != ".app" || kExtDriver != ".drv" || kExtScript != ".m") {
        return 1;
    }
    if constexpr (sizeof(CmdeckIpcMsgHeader) != 16u) {
        return 2;
    }
    if constexpr (to_underlying(SyscallId::Poll) != 25u ||
                  to_underlying(SyscallId::UdpOpen) != 26u ||
                  to_underlying(SyscallId::NetGetMtu) != 33u) {
        return 3;
    }
    if constexpr (sizeof(CmdeckSysEndpointV4) != 8u || sizeof(CmdeckSysPollItem) != 16u) {
        return 4;
    }
    if constexpr (sdk::pack_ipv4_host(192u, 168u, 10u, 2u) != 0xC0A80A02u) {
        return 5;
    }
    keel::println("cmdeck test_sdk_host: passed=5 failed=0");
    return 0;
}
