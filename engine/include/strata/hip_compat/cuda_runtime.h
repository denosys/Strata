#pragma once
// Included only by STRATA_ENABLE_HIP builds. CUDA builds use NVIDIA headers.
#if defined(_WIN32)
// hip_runtime.h pulls in <windows.h> on Windows: keep its min/max macros and the rarely used APIs out of the engine.
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#endif
#include <cstdlib>
#if defined(_WIN32)
#include <cstdio>
#include <malloc.h>
#include <mutex>
#include <unordered_set>
#endif
#include <hip/hip_runtime.h>
#include <hip/hip_version.h>
// Do not let HIP's legacy macro corrupt libstdc++ attribute names.
#ifdef __noinline__
#undef __noinline__
#endif
#define cudaDevAttrMaxSharedMemoryPerBlockOptin hipDeviceAttributeMaxSharedMemoryPerBlock
#define cudaDevAttrMultiProcessorCount hipDeviceAttributeMultiprocessorCount
#define cudaDevAttrClockRate hipDeviceAttributeClockRate
#define cudaDevAttrMemoryClockRate hipDeviceAttributeMemoryClockRate
#define cudaDevAttrGlobalMemoryBusWidth hipDeviceAttributeMemoryBusWidth
#define cudaDevAttrComputeCapabilityMajor hipDeviceAttributeComputeCapabilityMajor
#define cudaDevAttrComputeCapabilityMinor hipDeviceAttributeComputeCapabilityMinor
#define cudaDevAttrIntegrated hipDeviceAttributeIntegrated
#define cudaDeviceGetAttribute hipDeviceGetAttribute
#define cudaDeviceGetPCIBusId hipDeviceGetPCIBusId
#define cudaDeviceCanAccessPeer hipDeviceCanAccessPeer
#define cudaDeviceEnablePeerAccess hipDeviceEnablePeerAccess
#define cudaDeviceDisablePeerAccess hipDeviceDisablePeerAccess
#define cudaDeviceProp hipDeviceProp_t
#define cudaDeviceSynchronize hipDeviceSynchronize
#define cudaDriverGetVersion hipDriverGetVersion
#define cudaErrorNotReady hipErrorNotReady
#define cudaErrorMemoryAllocation hipErrorOutOfMemory
#define cudaErrorPeerAccessAlreadyEnabled hipErrorPeerAccessAlreadyEnabled
#define cudaErrorStreamCaptureUnsupported hipErrorStreamCaptureUnsupported
#define cudaError_t hipError_t
#define cudaEventCreate hipEventCreate
#define cudaEventCreateWithFlags hipEventCreateWithFlags
#define cudaEventDestroy hipEventDestroy
#define cudaEventDisableTiming hipEventDisableTiming
#define cudaEventBlockingSync hipEventBlockingSync
#define cudaEventElapsedTime hipEventElapsedTime
#define cudaEventQuery hipEventQuery
#define cudaEventRecord hipEventRecord
#define cudaEventSynchronize hipEventSynchronize
#define cudaEvent_t hipEvent_t
#define cudaFree hipFree
#if defined(_WIN32)
#define cudaFreeHost ::strata::hip_compat::host_free   // also frees the registered-page fallback below
#elif HIP_VERSION_MAJOR < 7
#define cudaFreeHost hipHostFree
#else
#define cudaFreeHost hipFreeHost
#endif
#define cudaFuncAttributeMaxDynamicSharedMemorySize hipFuncAttributeMaxDynamicSharedMemorySize
#define cudaFuncAttributePreferredSharedMemoryCarveout hipFuncAttributePreferredSharedMemoryCarveout
#define cudaGetDevice hipGetDevice
#define cudaGetDeviceCount hipGetDeviceCount
#define cudaGetDeviceProperties hipGetDeviceProperties
#define cudaGetErrorString hipGetErrorString
#define cudaGetLastError hipGetLastError
#define cudaGraphDestroy hipGraphDestroy
#define cudaGraphExecDestroy hipGraphExecDestroy
#define cudaGraphExec_t hipGraphExec_t
#define cudaGraphGetNodes hipGraphGetNodes
#define cudaGraphLaunch hipGraphLaunch
#define cudaGraphUpload hipGraphUpload
#define cudaGraph_t hipGraph_t
#define cudaHostAlloc(...) (::strata::hip_compat::host_alloc(__VA_ARGS__))
#if HIP_VERSION_MAJOR < 7
#define cudaHostAllocDefault hipHostMallocDefault
#define cudaHostAllocMapped hipHostMallocMapped
#define cudaHostAllocPortable hipHostMallocPortable
#else
#define cudaHostAllocDefault hipHostAllocDefault
#define cudaHostAllocMapped hipHostAllocMapped
#define cudaHostAllocPortable hipHostAllocPortable
#endif
#define cudaHostGetDevicePointer hipHostGetDevicePointer
#define cudaHostRegister hipHostRegister
#define cudaHostRegisterMapped hipHostRegisterMapped
#define cudaHostRegisterPortable hipHostRegisterPortable
#define cudaHostRegisterReadOnly hipHostRegisterReadOnly
#define cudaHostUnregister hipHostUnregister
#define cudaLaunchHostFunc hipLaunchHostFunc
#define cudaMalloc hipMalloc
#define cudaOccupancyMaxActiveBlocksPerMultiprocessor hipOccupancyMaxActiveBlocksPerMultiprocessor
#define cudaMallocHost(...) (::strata::hip_compat::malloc_host(__VA_ARGS__))
#if defined(_WIN32)
// Windows: hipMemGetInfo counts this process's own allocations only, so the desktop's and other programs' share of
// the card is invisible to it, and VRAM sized by it overfills the card (WDDM then moves memory out to system RAM and
// the GPU slows down).  Its free figure is lowered by what Windows' video memory budget for this process withholds
// (src/core/device.cu; STRATA_WDDM_BUDGET=0: hipMemGetInfo as it is).
namespace strata::hip_compat {
hipError_t mem_get_info(size_t* free_bytes, size_t* total_bytes);
}
#define cudaMemGetInfo ::strata::hip_compat::mem_get_info
#else
#define cudaMemGetInfo hipMemGetInfo
#endif
#define cudaMemcpy hipMemcpy
#define cudaMemcpy2DAsync hipMemcpy2DAsync
#define cudaMemcpyAsync hipMemcpyAsync
#define cudaMemcpyPeerAsync hipMemcpyPeerAsync
#define cudaMemcpyPeer hipMemcpyPeer
#define cudaMemcpyDefault hipMemcpyDefault
#define cudaMemcpyDeviceToDevice hipMemcpyDeviceToDevice
#define cudaMemcpyDeviceToHost hipMemcpyDeviceToHost
#define cudaMemcpyHostToDevice hipMemcpyHostToDevice
#define cudaMemset hipMemset
#define cudaMemsetAsync hipMemsetAsync
#define cudaPeekAtLastError hipPeekAtLastError
#define cudaRuntimeGetVersion hipRuntimeGetVersion
#define cudaSetDevice hipSetDevice
#define cudaStreamBeginCapture hipStreamBeginCapture
#define cudaStreamCaptureModeThreadLocal hipStreamCaptureModeThreadLocal
#define cudaStreamCaptureModeGlobal hipStreamCaptureModeGlobal
#define cudaErrorInvalidValue hipErrorInvalidValue
#ifndef CUDART_CB
#define CUDART_CB
#endif
#define cudaStreamCaptureStatus hipStreamCaptureStatus
#define cudaStreamCaptureStatusNone hipStreamCaptureStatusNone
#define cudaStreamCreate hipStreamCreate
#define cudaStreamCreateWithFlags hipStreamCreateWithFlags
#define cudaStreamDestroy hipStreamDestroy
#define cudaStreamEndCapture hipStreamEndCapture
#define cudaStreamIsCapturing hipStreamIsCapturing
#define cudaStreamNonBlocking hipStreamNonBlocking
#define cudaStreamQuery hipStreamQuery
#define cudaStreamSynchronize hipStreamSynchronize
#define cudaStreamWaitEvent hipStreamWaitEvent
#define cudaStream_t hipStream_t
#define cudaSuccess hipSuccess

namespace strata::hip_compat {
inline bool mapped_coherent_enabled() noexcept {
    static const bool on = [] {
        const char* v = std::getenv("STRATA_HIP_MAPPED_COHERENT");
        return !(v != nullptr && v[0] == '0');
    }();
    return on;
}
#if defined(_WIN32)
// Some Windows guests (Hyper-V GPU-P, #10086) refuse EVERY hipHostMalloc with OOM but can register ordinary pages.
// STRATA_HIP_HOST_REGISTER: unset = register only if even a 4 KiB pinned allocation is refused (a real out-of-memory
// keeps failing as before); "0" = never; "1" = always (to test this path on a machine whose driver allocation works).
struct RegisteredHost {
    std::mutex mu;
    std::unordered_set<void*> pages;
    bool used = false;
};
inline RegisteredHost& registered_host() { static RegisteredHost r; return r; }
inline bool host_register_used() {
    std::lock_guard<std::mutex> g(registered_host().mu);
    return registered_host().used;
}
inline int host_register_setting() noexcept {
    static const int s = [] {
        const char* v = std::getenv("STRATA_HIP_HOST_REGISTER");
        return v == nullptr ? -1 : (v[0] == '0' ? 0 : 1);
    }();
    return s;
}
inline bool driver_pinning_absent() {
    static const bool absent = [] {
        void* p = nullptr;
        const hipError_t e = hipHostMalloc(&p, 4096, hipHostMallocMapped | hipHostMallocCoherent);
        if (e == hipSuccess) { (void) hipHostFree(p); return false; }
        (void) hipGetLastError();
        return e == hipErrorOutOfMemory;
    }();
    return absent;
}
inline hipError_t register_pages(void** out, size_t bytes, unsigned int flags) {
    const size_t n = (bytes + 4095u) & ~static_cast<size_t>(4095u);
    void* p = _aligned_malloc(n, 4096);
    if (p == nullptr) return hipErrorOutOfMemory;
    unsigned int reg = hipHostRegisterMapped;
    if ((flags & cudaHostAllocPortable) != 0u) reg |= hipHostRegisterPortable;
    const hipError_t e = hipHostRegister(p, n, reg);
    if (e != hipSuccess) { _aligned_free(p); return e; }
    RegisteredHost& r = registered_host();
    std::lock_guard<std::mutex> g(r.mu);
    if (!r.used) std::fprintf(stderr, "strata: hipHostMalloc is unavailable on this system: host buffers use registered pages\n");
    r.used = true;
    r.pages.insert(p);
    *out = p;
    return hipSuccess;
}
inline hipError_t host_alloc_or_register(void** out, size_t bytes, unsigned int flags) {
    const int setting = host_register_setting();
    if (setting == 1 && bytes != 0) return register_pages(out, bytes, flags);
    const hipError_t e = hipHostMalloc(out, bytes, flags);
    if (e != hipErrorOutOfMemory || setting == 0 || !driver_pinning_absent()) return e;
    (void) hipGetLastError();
    return register_pages(out, bytes, flags);
}
inline hipError_t host_free(void* p) {
    bool mine = false;
    {
        std::lock_guard<std::mutex> g(registered_host().mu);
        mine = registered_host().pages.count(p) != 0;
    }
    if (!mine) {
#if HIP_VERSION_MAJOR < 7
        return hipHostFree(p);
#else
        return hipFreeHost(p);
#endif
    }
    const hipError_t e = hipHostUnregister(p);
    if (e != hipSuccess) return e;   // still pinned: leaking is safer than releasing
    {
        std::lock_guard<std::mutex> g(registered_host().mu);
        registered_host().pages.erase(p);
    }
    _aligned_free(p);
    return hipSuccess;
}
#endif
template <typename T>
inline hipError_t host_alloc(T** pointer, size_t bytes, unsigned int flags = cudaHostAllocDefault) {
#if defined(_WIN32)
    // Windows WDDM: hipHostMallocMapped without hipHostMallocCoherent allocates cached host pages
    // whose CPU writes and GPU PCIe reads/atomics do not snoop each other, causing doorbell hangs
    // and stale y_miss reads.  STRATA_HIP_MAPPED_COHERENT=0 restores plain flags for diagnostics.
    if ((flags & cudaHostAllocMapped) != 0u && mapped_coherent_enabled()) {
        flags |= hipHostMallocCoherent;
    }
#endif
#if defined(_WIN32)
    return host_alloc_or_register(reinterpret_cast<void**>(pointer), bytes, flags);
#else
    return hipHostMalloc(reinterpret_cast<void**>(pointer), bytes, flags);
#endif
}
template <typename T>
inline hipError_t malloc_host(T** pointer, size_t bytes) {
#if defined(_WIN32)
    return host_alloc_or_register(reinterpret_cast<void**>(pointer), bytes, hipHostMallocDefault);
#else
    return hipHostMalloc(reinterpret_cast<void**>(pointer), bytes, hipHostMallocDefault);
#endif
}
}  // namespace strata::hip_compat

template <typename Kernel>
inline hipError_t cudaFuncSetAttribute(Kernel kernel, hipFuncAttribute attribute, int value) {
    return hipFuncSetAttribute(reinterpret_cast<const void*>(kernel), attribute, value);
}
inline hipError_t cudaGraphInstantiate(hipGraphExec_t* exec, hipGraph_t graph, unsigned long long flags) {
    return hipGraphInstantiateWithFlags(exec, graph, flags);
}
inline hipError_t cudaGraphInstantiate(hipGraphExec_t* exec, hipGraph_t graph,
                                     hipGraphNode_t* error, char* log, size_t size) {
    return hipGraphInstantiate(exec, graph, error, log, size);
}
#define __trap() __builtin_trap()   // the compiled-out sm_80 paths (never selected on AMD)
#define cudaMemcpyToSymbol(symbol, ...) hipMemcpyToSymbol(HIP_SYMBOL(symbol), __VA_ARGS__)
#define cudaMemcpyFromSymbol(dst, symbol, ...) hipMemcpyFromSymbol(dst, HIP_SYMBOL(symbol), __VA_ARGS__)

#include "intrinsics.hpp"
