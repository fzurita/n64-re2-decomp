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
    u8 pad00[4];
    u8 f04;
    u8 pad05[0x23];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x16E];
    s8 f1A2;
    u8 pad1A3;
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x42];
    s16 f25E;
    u8 pad260[0x0F];
    u8 f26F;
    u8 pad270[0x69];
    u8 f2D9;
    u8 pad2DA;
    u8 f2DB;
} Work;

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern s32 func_80074d64(s32, s32);
extern void ovl17_801667b0(Work *);
extern void ovl17_80167a60(Work *);
extern GState D_800c76b0;
extern void (*ovl17_D_80167d90[])(Work *, s32, s32);

void ovl17_80161cf0(Work *arg0) {
    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        if (arg0->f2D9 != 0) {
            arg0->f2D9--;
        }
        ovl17_D_80167d90[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        arg0->f1A2 = -arg0->f2C / 1800;
        func_8004db5c(arg0);
        func_8004dcb8(arg0, 0x600);
        ovl17_801667b0(arg0);
        ovl17_80167a60(arg0);
    } else if (arg0->f2DB != 0) {
        s32 y = func_80074d64(arg0->f28, arg0->f30) + 0x46;
        if (y < arg0->f25E) {
            arg0->f2C = y;
        } else {
            arg0->f2C = arg0->f25E;
        }
    }
}
