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

extern u32 func_80004cfc(u16, u32, s32, void *);
extern u32 func_800844e4(u32);
extern s32 D_800b8700;
extern u16 D_800ebb30[];
extern u8 D_800ebb98[];
extern u32 D_800ebba8[];
extern u32 D_800ebca8[];

u32 func_8003751c(u8 *arg0, u32 arg1, s32 arg2) {
    u32 i = 0;

    do {
        u8 id;
        u32 ptr;
        u32 sz;
        u32 hdr;
        u32 hi;

        {
            s32 off = i;
            u8 *dst;
            off += arg2;
            dst = D_800ebb98 + off;
            id = *dst = arg0[i];
        }
        if (id == 0xFF) {
            return arg1;
        }
        i++;
        arg1 = (arg1 + 7) & ~7;
        ptr = arg1;
        D_800ebca8[id] = arg1;
        sz = func_80004cfc(D_800ebb30[id], arg1, 1, &D_800b8700);
        arg1 += sz;
        D_800ebba8[id] = ptr;
        hdr = func_800844e4(*(u32 *)ptr);
        hi = hdr >> 16;
        D_800ebca8[id] = ptr + ((((hdr & 0xFFFF) * 2) + hi + 2) * 4);
    } while (i < 8);
    return (arg1 + 7) & ~7;
}
