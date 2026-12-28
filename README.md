# cmdeck/sdk

Pure Ring-3 C++20 user-space SDK and CMake build helpers for creating freestanding ELF64 PIE **`*.app`** executables targeting the **cmdeck** minimal bare-metal OS.

## SAST Tools

[![PVS-Studio](https://img.shields.io/badge/PVS--Studio-SAST%20Verified-01a8e5?style=for-the-badge)](https://pvs-studio.com/pvs-studio/?utm_source=website&utm_medium=github&utm_campaign=open_source)

[PVS-Studio](https://pvs-studio.com/pvs-studio/?utm_source=website&utm_medium=github&utm_campaign=open_source) - static code analyzer for Enterprise (C, C++, C#, Go, and Java) and Web (JS and TS) development.

## Highlights

- **Zero Ring-0 Dependencies**: Consumes only public `cmdeck/abi/*` headers and `keel`.
- **Multi-Arch Syscall Runtime (`src/user_rt.cpp`)**: Freestanding `_start` entry and syscall stubs for `x86_64`, `aarch64`, `riscv64`, and `loongarch64`.
- **`cmdeck_add_app` CMake Helper (`cmake/CmdeckApp.cmake`)**: Compiles and links Ring-3 applications into position-independent `*.app` binaries.

## License

BSD Zero Clause License (`0BSD`). See [LICENSE](LICENSE) for details.
