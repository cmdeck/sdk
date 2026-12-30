#pragma once

#include "cmdeck/abi/abi.h"
#include "cmdeck/abi/extensions.h"
#include "cmdeck/abi/ipc_abi.h"
#include "cmdeck/abi/syscall_abi.h"
#include "keel/core.h"

namespace cmdeck::sdk {

using cmdeck::CmdeckSysEndpointV4;
using cmdeck::CmdeckSysPollItem;
using cmdeck::SyscallId;
using cmdeck::SysSockOpt;

// Raw architecture syscall trampoline implemented in src/user_rt.cpp.
[[nodiscard]] i64 sys_call(SyscallId id,
                           u64 a0 = 0u,
                           u64 a1 = 0u,
                           u64 a2 = 0u,
                           u64 a3 = 0u,
                           u64 a4 = 0u,
                           u64 a5 = 0u) noexcept;

[[noreturn]] inline void sys_exit(i32 code) noexcept {
    keel::discard(sys_call(SyscallId::Exit, as<u64>(as<i64>(code))));
    for (;;) {}
}

[[nodiscard]] inline u64 sys_getpid() noexcept {
    return as<u64>(sys_call(SyscallId::GetPid));
}

[[nodiscard]] inline u64 sys_monotonic_ns() noexcept {
    return as<u64>(sys_call(SyscallId::MonotonicNs));
}

[[nodiscard]] inline i64 sys_sleep_ns(u64 ns) noexcept {
    return sys_call(SyscallId::SleepNs, ns);
}

[[nodiscard]] inline i64 sys_close(u64 handle) noexcept {
    return sys_call(SyscallId::HandleClose, handle);
}

[[nodiscard]] inline i64 sys_read(u64 handle, void* buf, usize len) noexcept {
    return sys_call(SyscallId::IoRead, handle, as<u64>(reinterpret_cast<usize>(buf)), as<u64>(len));
}

[[nodiscard]] inline i64 sys_write(u64 handle, const void* buf, usize len) noexcept {
    return sys_call(SyscallId::IoWrite, handle, as<u64>(reinterpret_cast<usize>(buf)), as<u64>(len));
}

[[nodiscard]] inline i64 sys_fs_open(const char* path, usize path_len, u32 flags) noexcept {
    return sys_call(SyscallId::FsOpen, as<u64>(reinterpret_cast<usize>(path)), as<u64>(path_len), as<u64>(flags));
}

[[nodiscard]] inline i64 sys_fs_remove(const char* path, usize path_len) noexcept {
    return sys_call(SyscallId::FsRemove, as<u64>(reinterpret_cast<usize>(path)), as<u64>(path_len));
}

[[nodiscard]] inline i64 sys_vm_alloc(usize pages, u32 prot) noexcept {
    return sys_call(SyscallId::VmAlloc, as<u64>(pages), as<u64>(prot));
}

[[nodiscard]] inline i64 sys_vm_free(void* addr, usize pages) noexcept {
    return sys_call(SyscallId::VmFree, as<u64>(reinterpret_cast<usize>(addr)), as<u64>(pages));
}

[[nodiscard]] inline i64 sys_shm_create_or_open(const char* name,
                                                usize name_len,
                                                usize size_bytes,
                                                bool create_if_missing) noexcept {
    return sys_call(SyscallId::ShmCreateOrOpen,
                    as<u64>(reinterpret_cast<usize>(name)),
                    as<u64>(name_len),
                    as<u64>(size_bytes),
                    create_if_missing ? u64{1} : u64{0});
}

[[nodiscard]] inline i64 sys_shm_map(u64 shm_handle, bool writable) noexcept {
    return sys_call(SyscallId::ShmMap, shm_handle, writable ? u64{1} : u64{0});
}

[[nodiscard]] inline i64 sys_shm_unmap(void* addr) noexcept {
    return sys_call(SyscallId::ShmUnmap, as<u64>(reinterpret_cast<usize>(addr)));
}

[[nodiscard]] inline i64 sys_chan_create_or_open(const char* name,
                                                 usize name_len,
                                                 bool create_if_missing) noexcept {
    return sys_call(SyscallId::ChannelCreateOrOpen,
                    as<u64>(reinterpret_cast<usize>(name)),
                    as<u64>(name_len),
                    create_if_missing ? u64{1} : u64{0});
}

[[nodiscard]] inline i64 sys_chan_send(u64 ch_handle, const void* buf, usize len, u64 timeout_ns = 0u) noexcept {
    return sys_call(SyscallId::ChannelSend,
                    ch_handle,
                    as<u64>(reinterpret_cast<usize>(buf)),
                    as<u64>(len),
                    timeout_ns);
}

[[nodiscard]] inline i64 sys_chan_recv(u64 ch_handle, void* buf, usize cap, u64 timeout_ns = 0u) noexcept {
    return sys_call(SyscallId::ChannelRecv,
                    ch_handle,
                    as<u64>(reinterpret_cast<usize>(buf)),
                    as<u64>(cap),
                    timeout_ns);
}

[[nodiscard]] inline i64 sys_random_bytes(void* buf, usize len) noexcept {
    return sys_call(SyscallId::RandomBytes, as<u64>(reinterpret_cast<usize>(buf)), as<u64>(len));
}

// --- High-Throughput Network & Jumbo FMC Streaming Syscalls ---

[[nodiscard]] constexpr u32 pack_ipv4_host(u8 a, u8 b, u8 c, u8 d) noexcept {
    return (as<u32>(a) << 24) | (as<u32>(b) << 16) | (as<u32>(c) << 8) | as<u32>(d);
}

[[nodiscard]] inline i64 sys_udp_open(u32 bind_ipv4_host, u16 bind_port, usize recv_buf_bytes = 0u) noexcept {
    return sys_call(SyscallId::UdpOpen, as<u64>(bind_ipv4_host), as<u64>(bind_port), as<u64>(recv_buf_bytes));
}

[[nodiscard]] inline i64 sys_udp_send_to(u64 udp_handle,
                                         u32 dst_ipv4_host,
                                         u16 dst_port,
                                         const void* buf,
                                         usize len) noexcept {
    return sys_call(SyscallId::UdpSendTo,
                    udp_handle,
                    as<u64>(dst_ipv4_host),
                    as<u64>(dst_port),
                    as<u64>(reinterpret_cast<usize>(buf)),
                    as<u64>(len));
}

[[nodiscard]] inline i64 sys_udp_recv_from(u64 udp_handle,
                                           void* buf,
                                           usize cap,
                                           CmdeckSysEndpointV4* out_src = nullptr,
                                           u64 timeout_ms = 0xFFFFFFFFFFFFFFFFULL) noexcept {
    return sys_call(SyscallId::UdpRecvFrom,
                    udp_handle,
                    as<u64>(reinterpret_cast<usize>(buf)),
                    as<u64>(cap),
                    as<u64>(reinterpret_cast<usize>(out_src)),
                    timeout_ms);
}

[[nodiscard]] inline i64 sys_tcp_connect(u32 remote_ipv4_host,
                                         u16 remote_port,
                                         u64 timeout_ms = 10000ULL,
                                         usize recv_buf_bytes = 0u) noexcept {
    return sys_call(SyscallId::TcpConnect,
                    as<u64>(remote_ipv4_host),
                    as<u64>(remote_port),
                    timeout_ms,
                    as<u64>(recv_buf_bytes));
}

[[nodiscard]] inline i64 sys_tcp_listen(u32 bind_ipv4_host, u16 bind_port, u32 backlog = 32u) noexcept {
    return sys_call(SyscallId::TcpListen, as<u64>(bind_ipv4_host), as<u64>(bind_port), as<u64>(backlog));
}

[[nodiscard]] inline i64 sys_tcp_accept(u64 listener_handle,
                                        u64 timeout_ms = 0xFFFFFFFFFFFFFFFFULL,
                                        CmdeckSysEndpointV4* out_peer = nullptr) noexcept {
    return sys_call(SyscallId::TcpAccept,
                    listener_handle,
                    timeout_ms,
                    as<u64>(reinterpret_cast<usize>(out_peer)));
}

[[nodiscard]] inline i64 sys_sock_setopt(u64 sock_handle, SysSockOpt opt, u64 value) noexcept {
    return sys_call(SyscallId::SockSetOpt, sock_handle, as<u64>(to_underlying(opt)), value);
}

[[nodiscard]] inline i64 sys_poll(CmdeckSysPollItem* items, usize count, u64 timeout_ms) noexcept {
    return sys_call(SyscallId::Poll,
                    as<u64>(reinterpret_cast<usize>(items)),
                    as<u64>(count),
                    timeout_ms);
}

[[nodiscard]] inline i64 sys_net_set_mtu(u32 mtu) noexcept {
    return sys_call(SyscallId::NetSetMtu, as<u64>(mtu));
}

[[nodiscard]] inline u32 sys_net_get_mtu() noexcept {
    const i64 r = sys_call(SyscallId::NetGetMtu);
    return (r > 0) ? as<u32>(r) : 1500u;
}

} // namespace cmdeck::sdk
