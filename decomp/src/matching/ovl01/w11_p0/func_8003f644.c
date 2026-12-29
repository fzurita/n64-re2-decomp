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
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

typedef struct {
    s8 f00;
    s8 f01;
    u8 pad02[2];
    u16 f04;
    u16 f06;
    u8 pad08[0x10];
    s16 f18;
    u8 pad1A[1];
    s8 f1B;
    u8 pad1C[0x18];
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[2];
    s16 f3C;
    s16 f3E;
    s16 f40;
} Struct7C;

typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0xB];
    u8 f14[0x16];
    s16 f2A;
    u8 pad2C[2];
    s16 f2E;
    u8 pad30[2];
    s16 f32;
} HitObj;

extern void func_80038a20(u32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern HitObj *func_80060f78(VECTOR *, s32, s32);
extern void func_80077adc(u32, VECTOR *);
extern Struct7C *D_800ebb94;

void func_8003f644(void) {
    VECTOR vec;
    SVECTOR sv;
    HitObj *hit;

    if (D_800ebb94->f1B == 3) {
        D_800ebb94->f04 = (D_800ebb94->f04 * 93) / 100;
        D_800ebb94->f06 = (D_800ebb94->f06 * 98) / 100;
        return;
    }
    D_800ebb94->f04 = (D_800ebb94->f04 * 103) / 100;
    vec.vx = D_800ebb94->f3C;
    vec.vy = D_800ebb94->f3E;
    vec.vz = D_800ebb94->f40;
    hit = func_80060f78(&vec, 600, 5);
    if (hit != NULL) {
        if (D_800ebb94->f1B == 0) {
            D_800ebb94->f1B |= 0x80;
            vec.vx = D_800ebb94->f34;
            vec.vy = D_800ebb94->f36;
            vec.vz = D_800ebb94->f38;
            func_80077adc(0x031D0001, &vec);
            sv.vx = (s16)vec.vx - hit->f2A;
            sv.vy = (s16)vec.vy - hit->f2E;
            sv.vz = (s16)vec.vz - hit->f32;
            func_80038a20(0x030F1000, 0, hit->f14, &sv);
        }
        {
            Struct7C *p = D_800ebb94;
            p->f01 = 0;
            p->f00 = 0;
            p->f18 = 0;
        }
        if (hit->f08 < 16) {
            func_80052bd0(8, 0);
            func_80052d10(14, 180, 60, 0);
        }
    }
}
