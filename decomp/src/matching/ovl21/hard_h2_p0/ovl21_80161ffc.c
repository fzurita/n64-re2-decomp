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

typedef struct {
    u8 pad00[0x182FC];
    void (*f182FC)(void);
} GState;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    s16 f0C;
    u8 f0E;
    u8 f0F;
    u8 f10;
} Sub2B4;

typedef struct {
    u8 pad00[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x174];
    s32 f468;
} Parts;

typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    s16 f66;
    s16 f68;
    u8 pad6A[0xC2];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0xC];
    Chunk32 f1B8;
    s16 f1D8;
    s16 f1DA;
    s16 f1DC;
    u8 pad1DE[0xA];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Parts *f234;
    u8 pad238[0x25];
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[0x16];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    Sub2B4 f2B4;
} Work;

extern u32 func_80033604(void);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80036e70(Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl21_80163338(void);
extern void ovl21_801634c8(Work *);
extern GState D_800c76b0;
extern Chunk32 D_800e9028;
extern s32 ovl21_D_80163b00;
extern s32 ovl21_D_80163b04;
extern s32 ovl21_D_80163b08;
extern s32 ovl21_D_80163b0c;

void ovl21_80161ffc(Work *arg0, s32 arg1, s32 arg2) {
    Parts *parts = arg0->f234;
    Sub2B4 *sub;

    D_800c76b0.f182FC = ovl21_80163338;
    *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
    arg0->f1F2 = 0xA;
    arg0->f25D = 0;
    ovl21_D_80163b00 = 0;
    ovl21_D_80163b04 = 0;
    ovl21_D_80163b0c = 0;
    ovl21_D_80163b08 = 0;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f2B4.f00 = 0;
    arg0->f2B4.f02 = 0;
    arg0->f2B4.f04 = 0;
    arg0->f2B4.f06 = 0;
    arg0->f2B4.f0E = 0;
    arg0->f1AA |= 0x2000;
    arg0->f00 |= 0x800000;
    sub = &arg0->f2B4;
    sub->f0C = 0;
    sub->f0A = 0;
    arg0->f2B4.f08 = 0;
    arg0->f2B4.f0F = 0;
    arg0->f2B4.f10 = 0;
    arg0->f1E8 = 0x01000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    parts->f2F0 = 0;
    parts->f468 = 0;
    arg0->f1DA = 0xC00;
    arg0->f1D8 = 0;
    arg0->f1DC = 0;
    arg0->f00 |= 0x02000000;
    arg0->f1B8 = D_800e9028;
    arg0->f284 = 1;
    arg0->f13A = 0x64;
    arg0->f130 = 0;
    arg0->f134 = 0;
    arg0->f132 = 0;
    arg0->f12C = 1;
    arg0->f136 = 1;
    arg0->f12E = 1;
    arg0->f138 = 1;
    arg0->f28A = 0x320;
    func_80036e70(arg0);
    arg0->f66 = (func_80033604() & 0xFF) * 0x10;
    arg0->f68 = 0;
    ovl21_801634c8(arg0);
    arg0->f00 |= 0x1C000002;
    func_800339dc(arg0->f208, 0, 0, 0, &arg0->f28);
}
