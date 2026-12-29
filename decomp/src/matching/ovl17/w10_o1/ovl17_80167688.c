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
} Copy32;

typedef struct {
    u8 pad0[0x60];
    Copy32 f60;
} S_80167d10;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xB8];
    Copy32 f120;
    u8 pad140[0x68];
    s16 f1A8;
    s16 f1AA;
    u8 pad1AC[0xD8];
    s32 f284;
    u8 pad288[0x36];
    u8 f2BE;
    u8 pad2BF[0xD];
    u8 f2CC;
    u8 pad2CD[0xB];
    u8 f2D8;
} Work;

extern Work *func_80031ff0(s32);
extern s32 func_80033604(void);
extern u32 func_80036ed8(void *, s32, s32, s32);
extern S_80167d10 ovl17_D_80167d10;

void ovl17_80167688(Work *arg0, u16 arg1, u8 arg2) {
    Work *em;
    u32 n;

    if (arg0->f2D8 == 14) {
        return;
    }
    n = func_80036ed8(arg0, 0, 38, 0);
    if (n + arg2 >= 18) {
        if ((arg2 = 17 - n) == 0) {
            return;
        }
    }
    while (arg2--) {
        em = func_80031ff0(38);
        if (em == NULL) {
            break;
        }
        em->f1AA = arg1 | (arg0->f1A8 != 0);
        em->f28 = arg0->f28;
        em->f2C = arg0->f2C;
        em->f30 = arg0->f30;
        if (arg0->f2BE < 2) {
            em->f66 = (func_80033604() & 0xFF) << 4;
        } else {
            s32 r = (func_80033604() & 0xFF) << 2;
            s32 base = (arg0->f2CC << 10) - 0x200;
            em->f66 = base + r;
        }
        em->f284 = 1;
        em->f120 = ovl17_D_80167d10.f60;
    }
}
