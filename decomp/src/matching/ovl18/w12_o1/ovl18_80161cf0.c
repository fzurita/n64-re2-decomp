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
    u32 f00;
    u8 f04;
    u8 pad05[0x27];
    s32 f2C;
    u8 pad30[0x172];
    s8 f1A2;
    u8 pad1A3;
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
} Work;

typedef struct {
    u8 pad[0x19A60];
    u32 f19A60;
} GState;

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern GState D_800c76b0;
extern void (*ovl18_D_80162d10[])(Work *, s32, s32);

void ovl18_80161cf0(Work *arg0) {
    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        ovl18_D_80162d10[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        arg0->f1A2 = -arg0->f2C / 1800;
        if (arg0->f00 != 0) {
            func_8004db5c(arg0);
            func_8004dcb8(arg0, 0x400);
        }
    }
}
