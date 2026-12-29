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
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad1[4];
    s32 **f1828c;
    u8 pad2[0x19A76 - 0x18290];
    u8 f19a76;
    u8 pad3[0x19D38 - 0x19A77];
    s32 *f19d38[32];
} S31ae0G;

extern S31ae0G D_800c76b0;

void func_80031ae0(void) {
    S31ae0G *g = &D_800c76b0;
    s32 cnt = g->f19a76;
    s32 cur = g->f18284;
    s32 idx = -1;
    s32 stride = 0x300;

    g->f18284 = cur + cnt * stride;
    do {
        cur = (cur + 8) & ~7;
        g->f19d38[idx + 2] = (s32 *)cur;
        *(s32 *)cur = 0;
        cur += stride;
        idx++;
    } while (--cnt != 0);
    g->f1828c = &g->f19d38[idx + 2];
}
