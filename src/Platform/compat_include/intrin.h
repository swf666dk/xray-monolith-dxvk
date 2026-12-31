#pragma once
#ifdef _MSC_VER
#include_next <intrin.h>
#else
// Non-MSVC replacement for <intrin.h>: the small subset used by X-Ray.
#include <x86intrin.h>
#include <stdint.h>

static inline void __xr_cpuid_regs(int regs[4], int leaf, int subleaf)
{
    int a, b, c, d;
    __asm__ __volatile__("cpuid"
                         : "=a"(a), "=b"(b), "=c"(c), "=d"(d)
                         : "a"(leaf), "c"(subleaf));
    regs[0] = a;
    regs[1] = b;
    regs[2] = c;
    regs[3] = d;
}
#undef __cpuid
#undef __cpuidex
#define __cpuid(regs, leaf) __xr_cpuid_regs((int*)(regs), (int)(leaf), 0)
#define __cpuidex(regs, leaf, sub) __xr_cpuid_regs((int*)(regs), (int)(leaf), (int)(sub))

#ifndef __rdtsc
#define __rdtsc() __builtin_ia32_rdtsc()
#endif
#ifndef __rdtscp
static inline unsigned long long __xr_rdtscp(int* aux)
{
    unsigned int lo, hi, a;
    __asm__ __volatile__("rdtscp" : "=a"(lo), "=d"(hi), "=c"(a)::);
    if (aux)
        *aux = (int)a;
    return ((unsigned long long)hi << 32) | lo;
}
#define __rdtscp(x) __xr_rdtscp(x)
#endif
#ifndef _ReadWriteBarrier
#define _ReadWriteBarrier() __asm__ __volatile__("" ::: "memory")
#endif
#ifndef _ReadBarrier
#define _ReadBarrier() __asm__ __volatile__("" ::: "memory")
#endif
#ifndef _WriteBarrier
#define _WriteBarrier() __asm__ __volatile__("" ::: "memory")
#endif
#ifndef _mm_pause
#define _mm_pause() __builtin_ia32_pause()
#endif
#ifndef _bittest
#define _bittest(p, b) ((((*(const long*)(p)) >> (b)) & 1))
#endif
static inline unsigned char __xr_bittestandset(volatile long* p, long b)
{
    long mask = 1L << b;
    unsigned char old = (*p & mask) ? 1 : 0;
    __atomic_fetch_or(p, mask, __ATOMIC_SEQ_CST);
    return old;
}
static inline unsigned char __xr_bittestandreset(volatile long* p, long b)
{
    long mask = 1L << b;
    unsigned char old = (*p & mask) ? 1 : 0;
    __atomic_fetch_and(p, ~mask, __ATOMIC_SEQ_CST);
    return old;
}
#ifndef _interlockedbittestandset
#define _interlockedbittestandset(p, b) __xr_bittestandset((volatile long*)(p), (long)(b))
#endif
#ifndef _interlockedbittestandreset
#define _interlockedbittestandreset(p, b) __xr_bittestandreset((volatile long*)(p), (long)(b))
#endif
#ifndef _BitScanForward
static inline unsigned char _BitScanForward(unsigned long* index, unsigned long mask)
{
    if (!mask)
        return 0;
    *index = (unsigned long)__builtin_ctzl(mask);
    return 1;
}
#endif
#ifndef _BitScanReverse
static inline unsigned char _BitScanReverse(unsigned long* index, unsigned long mask)
{
    if (!mask)
        return 0;
    *index = (unsigned long)(31 - __builtin_clzl(mask));
    return 1;
}
#endif
#ifndef _BitScanForward64
static inline unsigned char _BitScanForward64(unsigned long* index, unsigned long long mask)
{
    if (!mask)
        return 0;
    *index = (unsigned long)__builtin_ctzll(mask);
    return 1;
}
#endif
#ifndef _BitScanReverse64
static inline unsigned char _BitScanReverse64(unsigned long* index, unsigned long long mask)
{
    if (!mask)
        return 0;
    *index = (unsigned long)(63 - __builtin_clzll(mask));
    return 1;
}
#endif
#if !defined(__clang__)
#ifndef __popcnt
static inline unsigned int __popcnt(unsigned int v)
{
    return (unsigned int)__builtin_popcount(v);
}
#endif
#ifndef __popcnt64
static inline unsigned long long __popcnt64(unsigned long long v)
{
    return (unsigned long long)__builtin_popcountll(v);
}
#endif
#endif
#endif

#ifndef _InterlockedCompareExchange
extern "C"
{
    int InterlockedIncrement(volatile int*);
    int InterlockedDecrement(volatile int*);
    int InterlockedExchange(volatile int* Target, int Value);
    int InterlockedCompareExchange(volatile int* Destination, int Exch, int Comperand);
    int InterlockedExchangeAdd(volatile int* Addend, int Value);
}
#define _InterlockedCompareExchange InterlockedCompareExchange
#define _InterlockedExchange InterlockedExchange
#define _InterlockedIncrement InterlockedIncrement
#define _InterlockedDecrement InterlockedDecrement
#define _InterlockedExchangeAdd InterlockedExchangeAdd
#endif
