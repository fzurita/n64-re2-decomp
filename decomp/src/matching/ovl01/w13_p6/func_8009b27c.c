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
    s32 f00;
    s32 f04[3];
    s32 f10[4];
} InitVecs;

typedef struct {
    u8 pad0[0xC];
    u8 f0C;
    u8 f0D;
} DoorInfo;

typedef struct {
    u8 pad0[0x184A8];
    DoorInfo *f184A8;
    u8 pad184AC[0x1590];
    u32 f19A3C;
    u8 pad19A40[0x7BA0];
    s16 f215E0;
    s16 f215E2;
    s16 f215E4;
    s16 f215E6;
} GlobalC76B0;

typedef struct {
    u8 pad0[8];
    s32 f008;
    s32 f00C;
    s32 f010;
    u8 pad014[0x216];
    s16 f22A;
    u8 pad22C[0x18];
    s16 f244;
    u8 pad246[2];
    s32 f248;
    u8 pad24C[0x3C];
    s32 f288;
    s32 f28C;
    u8 pad290[4];
    u8 *f294;
    u8 pad298[0x14];
    s32 f2AC;
} MovieCtx;

typedef struct {
    u8 pad0[1];
    s8 f01;
    s8 f02;
    s8 f03;
    s8 f04;
    u8 pad5[3];
    s8 f08;
    u8 pad9[0x16B];
} Struct113AD0Elem;

typedef struct {
    Struct113AD0Elem arr[14];
    u8 pad1458[4];
    u8 *f145C;
} Global113AD0;

extern s32 func_80004cfc(u16, void *, s32, void *);
extern void func_80026980(s32);
extern void func_800274e4(s32, s32);
extern void func_800428e0(s32);
extern void func_8004cd88(s32);
extern void func_8006d5dc(void *, s32);
extern void func_800824b8(void *);
extern void func_800828ac(void *, void *);
extern u8 *func_800874d4(void *, void *, void *, u16, void *);
extern void func_80087868(void *, u16);

extern InitVecs D_800ba3ec;
extern s32 D_800ba40c;
extern s32 D_800ba418;
extern u8 *D_800c52dc;
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e90f8;
extern Global113AD0 D_80113ad0;
extern u8 *D_80114f2c;
extern s32 D_80131fa4;
extern u16 D_80131fa8[];
extern u16 D_80132018[];
extern u16 D_80132088[];
extern u8 *D_801320fc;
extern u8 *D_80132100;
extern u8 *D_80132104;
extern u8 *D_80132118[10];
extern MovieCtx *D_8013a430;

void func_8009b27c(void) {
    s32 i = 0;
    InitVecs vecs = D_800ba3ec;
    s16 *p;
    u16 id;

    D_801320fc = (u8 *)(((u32)D_800c52dc + 0x40807) & ~7);
    D_800c76b0.f19A3C |= 0x02000000;
    D_8013a430 = (MovieCtx *)D_801320fc;
    D_801320fc += 0x2F0;

    for (; i < 10; i++) {
        D_80132118[i] = D_801320fc;
        D_801320fc += 0x1E8;
    }

    for (p = (s16 *)D_80132118[0]; (u32)p <= (u32)(D_80132118[9] + 0x1E2); p++) {
        *p = 0;
    }

    D_8013a430->f294 = D_801320fc;
    D_801320fc += func_80004cfc(
        D_80132018[D_80131fa4 != -1 ? D_80131fa4 : D_800c76b0.f184A8->f0C],
        D_8013a430->f294, 0, &D_800ba40c);
    func_800824b8(D_8013a430->f294);

    id = D_80132088[D_80131fa4 != -1 ? D_80131fa4 : D_800c76b0.f184A8->f0C];
    func_80087868(&D_8013a430->f248, id);

    D_80132100 = D_801320fc;
    D_80132104 = func_800874d4(D_801320fc, &D_8013a430->f288, &D_8013a430->f28C, id, &D_8013a430->f248);
    D_801320fc = D_80132104;

    D_8013a430->f008 = 3;
    D_8013a430->f00C = 0x140;
    D_8013a430->f010 = 0xF0;
    D_8013a430->f22A = 0;

    for (i = 10; i < 14; i++) {
        D_80113ad0.arr[i].f03 = i;
        D_80113ad0.arr[i].f01 = 0;
        D_80113ad0.arr[i].f02 = 0;
        D_80113ad0.arr[i].f04 = -1;
        D_80113ad0.arr[i].f08 = -1;
    }

    D_80114f2c = D_800c52dc + 0x3B800;
    func_80004cfc(
        D_80131fa8[D_80131fa4 != -1 ? D_80131fa4 : D_800c76b0.f184A8->f0C],
        D_80113ad0.f145C, 0, &D_800ba418);
    func_8006d5dc(&D_80113ad0.arr[10], 0);
    func_800428e0(0x122);
    func_800828ac(vecs.f04, vecs.f10);
    D_8013a430->f2AC = -1;
    func_800274e4(4, 1);
    func_80026980(0xC);
    D_800e90f8 = 1;
    func_8004cd88(1);

    {
        u16 d = D_800c76b0.f184A8->f0D;
        D_800c76b0.f215E2 = 0;
        D_800c76b0.f215E0 = d & 0xFF7F;
    }
    D_800c76b0.f215E4 = D_800c76b0.f184A8->f0D & 0x80;
    D_800c76b0.f215E6 = (D_80131fa4 == -1) ? D_800c76b0.f184A8->f0C : *(u16 *)((u8 *)&D_80131fa4 + 2);
    D_8013a430->f244 = 0;
}
