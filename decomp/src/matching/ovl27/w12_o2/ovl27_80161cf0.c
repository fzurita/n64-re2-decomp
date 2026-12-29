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
    u8 pad00[0x19A60];
    s32 f19A60;
} GState;

typedef struct {
    u8 pad00[0x20];
    u16 f20;
} Sub2B4;

typedef struct {
    u8 pad00[0x2B4];
    Sub2B4 f2B4;
} TargetWork;

typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 pad05[0x19F];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x34];
    TargetWork *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x4E];
    u8 f2BE;
    u8 pad2BF[7];
    u8 f2C6;
    u8 pad2C7;
    u8 f2C8;
} Work;

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern void ovl27_80163b50(Work *);
extern GState D_800c76b0;
extern void (*ovl27_D_80163d54[])(Work *, s32, s32);

void ovl27_80161cf0(Work *arg0) {
    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        if (arg0->f2BE != 0) {
            arg0->f2BE--;
        }
        ovl27_D_80163d54[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        if (arg0->f2C8 == 0) {
            Sub2B4 *p = &arg0->f250->f2B4;
            if (arg0->f2C6 != 0 && p->f20 != 0) {
                ovl27_80163b50(arg0);
            }
        }
        func_8004db5c(arg0);
        func_8004dcb8(arg0, 0x400);
    }
}
