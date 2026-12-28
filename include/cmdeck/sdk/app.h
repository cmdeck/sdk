#pragma once

#include "cmdeck/sdk/syscalls.h"
#include "keel/string.h"

namespace cmdeck::sdk {

inline i64 write_stdout(StringRef text) noexcept {
    if (text.empty()) return 0;
    return sys_write(kSysHandleStdout, text.data(), text.size());
}

inline i64 write_stderr(StringRef text) noexcept {
    if (text.empty()) return 0;
    return sys_write(kSysHandleStderr, text.data(), text.size());
}

} // namespace cmdeck::sdk

// Entry point implemented by every Ring-3 `*.app` executable.
extern "C" keel::i32 cmdeck_app_main(keel::u64 argc, const char* const* argv) noexcept;
