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
    u8 pad[0x19A5C];
    s32 f19a5c;
} G800c76b0;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad1[0x1E1];
    s32 f1e8;
    u8 pad2[1];
    s8 f1ed;
    u8 pad3[0x2E];
    s32 f21c;
    s32 f220;
} Arg562d8;

extern void func_80089d54(Arg562d8 *, s32, s32, s32);
extern G800c76b0 D_800c76b0;
extern u16 D_8010dc98[];

void func_800562d8(Arg562d8 *arg0) {
    u32 v;

    switch (arg0->f06) {
    case 0:
        v = D_8010dc98[arg0->f1ed];
        arg0->f06 = 1;
        arg0->f1e8 = (v << 24) + 0x700;
        *((s8 *)arg0 + 0x1EA) = 7;
        D_800c76b0.f19a5c &= ~0x80;
        D_800c76b0.f19a5c &= ~0x40;
    case 1:
        func_80089d54(arg0, arg0->f21c, arg0->f220, 0x200);
        break;
    }
}
