typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad[0x38];
    union {
        u64 all;
        struct { s32 hi; s32 lo; } s;
    } u;
} S_4d320;
extern S_4d320 D_8010b700;
s32 func_8004d320(void) {
    s32 ret = D_8010b700.u.s.lo;
    D_8010b700.u.all = 0;
    return ret;
}
