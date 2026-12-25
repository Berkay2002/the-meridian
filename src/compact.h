#pragma once
#ifdef __CUDACC__
#define ONCE static __noinline__ __device__
#define SHARED static __forceinline__ __device__
#define ROLLED _Pragma("unroll 1")
#define TABLE __constant__ constexpr
#else
#define ONCE inline
#define SHARED inline
#define ROLLED
#define TABLE inline constexpr
#endif
