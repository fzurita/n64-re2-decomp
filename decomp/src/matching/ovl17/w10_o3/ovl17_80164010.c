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
    s32 w[8];
} Chunk32;

typedef struct Work Work;
struct Work {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    s16 f68;
    u8 pad6A[0xB6];
    Chunk32 f120;
    u8 pad140[0xA0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0xCA];
    s16 f2B6;
    u8 pad2B8[6];
    u8 f2BE;
    u8 pad2BF[2];
    s8 f2C1;
    s16 f2C2;
    u8 pad2C4[8];
    u8 f2CC;
    u8 pad2CD[1];
    u8 f2CE;
    u8 pad2CF[3];
    s8 f2D2;
    u8 pad2D3[9];
    Work *f2DC;
};

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GlobalC76B0;

extern void func_80032b5c(void *, s32);
extern void func_80032bd8(void *, s32, s32);
extern s32 func_80040bb4(s32);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl17_80167938(void *);
extern GlobalC76B0 D_800c76b0;
extern Chunk32 ovl17_D_80167d10[];

void ovl17_80164010(Work *arg0, s32 arg1, s32 arg2) {
    s32 dist;
    Work *s1;
    s32 dx;
    s32 dz;

    dist = 9999;
    switch (*((u8 *)arg0 + 6)) {
    case 0:
        *((u8 *)arg0 + 6) = 1;
        if (arg0->f2CC & 1) {
            arg0->f1E0 = 0;
            arg0->f1E2 = 25;
        } else {
            arg0->f1E0 = 25;
            arg0->f1E2 = 0;
        }
        arg0->f1E4 = 0;
        arg0->f120 = ovl17_D_80167d10[1];
        arg0->f1E8 = 0x300;
    case 1:
        s1 = arg0->f2DC;
        if (s1 != NULL && *((u8 *)s1 + 4) != 7) {
            dx = arg0->f28 - s1->f28;
            dz = arg0->f30 - s1->f30;
            dist = func_80040bb4(dx * dx + dz * dz);
            if (s1->f2BE != 1) {
                dist = 9999;
            }
        }
        if (dist > 2500) {
            *((u8 *)arg0 + 6) = 2;
            arg0->f1E8 = 0x0E000300;
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        func_80032bd8(arg0, 0, arg0->f2C2);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f2BE = 1;
            arg0->f2B6 = 0x800;
            if (arg0->f2CC & 1) {
                arg0->f66 = arg0->f64 + 0x800;
            } else {
                arg0->f66 += 0x800;
            }
            arg0->f68 = 0x800;
            arg0->f2CE = 150;
            arg0->f64 = 0;
            arg0->f1E0 = 1225;
            arg0->f2C -= 475;
            func_80032b5c(arg0, arg0->f2B6);
            arg0->f120 = ovl17_D_80167d10[0];
            *(s16 *)((u8 *)arg0 + 0x134) = 0;
            arg0->f4 = 0x01000000;
            arg0->f2D2 = 0;
            D_800c76b0.f19A78 &= ~0x20;
            arg0->f2C1 = 0;
        }
        break;
    }
    ovl17_80167938(arg0);
}
