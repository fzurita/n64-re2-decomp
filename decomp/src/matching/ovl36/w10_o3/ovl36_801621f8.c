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
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    u8 pad0[4];
    u8 f4;
} Sub2B4;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 f7;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[0x12];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0x59];
    s16 f260;
    s16 f262;
    u8 pad264[0x28];
    u32 f28C;
    u8 pad290[0x24];
    Sub2B4 f2B4;
} Work;

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x2E];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
} GlobalC76B0;

extern void func_80032b5c(void *, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_800653d0(void *, void *, s32, s32);
extern void func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern Work D_800e1130;

void ovl36_801621f8(Work *arg0, s32 arg1, s32 arg2) {
    VECTOR pos;
    Sub2B4 *s2 = &arg0->f2B4;
    s16 turn;

    pos.vx = D_800e1130.f28;
    pos.vz = D_800e1130.f30;
    switch (arg0->f7) {
    case 0:
        arg0->f7 = 1;
        arg0->f1E0 = 2;
        arg0->f206 = (func_80033604() + 1) & 7;
    case 1:
        if (arg0->f206 == 0) {
            turn = func_80032e74(arg0, pos.vx, pos.vz, 2);
            arg0->f206 = 4;
        } else {
            turn = 0;
        }
        break;
    case 2:
        pos.vy = 0;
        func_800653d0(arg0, &pos, 0, 0);
        turn = func_80032e74(arg0, arg0->f260, arg0->f262, 2);
        if (--arg0->f1F4 == 0) {
            arg0->f7 = 1;
        }
        break;
    }
    arg0->f206--;
    arg0->f66 += (s2->f4 == 0) ? turn : -turn;
    func_80032b5c(arg0, 0);
    if (arg0->f2B4.f4 == 0) {
        if (!(D_800c76b0.f19A78 & 0x10)) {
            if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100) == 0 && arg0->f28C < 1800) {
                if ((0x27E4 >> (func_80033604() & 0xF)) & 1) {
                    D_800c76b0.f19A78 |= 0x10;
                    s2->f4 = 90;
                    *(u16 *)&arg0->f6 = 0x100;
                }
            }
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x80);
}
