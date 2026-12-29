typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x1E8];
    u8 f1e8;
    u8 f1e9;
    u8 pad1[0x214 - 0x1EA];
    void *f214;
} S8a994;

extern void func_8008aa08(s32, void *, void *, u32);

void func_8008a994(S8a994 *arg0, s32 arg1, u8 *arg2, u32 arg3) {
    u32 val;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *ptr;

    ptr = arg2 + arg0->f1e8 * 4;
    val = *(u32 *)ptr;
    cnt = val & 0xFFFF;
    if ((arg3 & 0xFFFF0000U) != 0) {
        base = arg2 + (val >> 16);
        idx = cnt - arg0->f1e9 - 1;
    } else {
        val >>= 16;
        idx = arg0->f1e9;
        base = arg2 + val;
    }
    idx <<= 2;
    ptr = base + idx;
    arg0->f214 = ptr;
    func_8008aa08(arg1, arg2, ptr, arg3);
}