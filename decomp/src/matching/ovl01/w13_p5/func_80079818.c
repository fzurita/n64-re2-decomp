typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
} Sys79818;

typedef struct {
    u8 pad0[0x130];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
} Sub79818;

typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0;
            s8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 f08;
    u8 pad09[0x123];
    u16 f12C;
    u16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    u16 f136;
    u16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[8];
    u8 f208[0x2C];
    u8 *f234;
    u8 pad238[0x18];
    void *f250;
    void *f254;
    u8 pad258[4];
    u8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E;
    s8 f26F;
    u8 pad270[8];
    s16 f278;
    u16 f27A;
    u8 pad27C[8];
    s32 f284;
} Enemy79818;

typedef struct {
    u16 v[28];
} Arr28;

typedef struct {
    u16 v[2][28];
} Arr2x28u;

typedef struct {
    s16 v[2][28];
} Arr2x28s;

extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80089d54(Enemy79818 *, s32, s32, s32);

extern const Arr28 D_800b9a9c;
extern const Arr2x28u D_800b9ad4;
extern const Arr2x28s D_800b9b44;
extern Sys79818 D_800c76b0;
extern void (*D_8011a904[])(Enemy79818 *);

void func_80079818(Enemy79818 *e, s32 arg1, s32 arg2) {
    Arr28 t1 = D_800b9a9c;
    Arr2x28u t2 = D_800b9ad4;
    Arr2x28s t3 = D_800b9b44;
    u16 hp;

    e->f04.w = 0x01000000;
    hp = t1.v[e->f08 - 0x40];
    e->f26C = 0;
    e->f268 = 0;
    e->f278 = 0;
    e->f264 = 0;
    e->f26F = 0;
    e->f250 = e;
    e->f254 = e;
    e->f1E8 = 0;
    e->f27A = hp;
    func_80089d54(e, arg1, arg2, 0x100);
    if (e->f08 != 0x4B) {
        Sub79818 *sub;
        e->f25D = 8;
        e->f25C = 0;
        sub = (Sub79818 *)(e->f234 + 0xBC0);
        sub->f134 = 0x60;
        sub->f136 = 0x60;
        sub->f138 = 0x200;
        sub->f130 = 0;
        sub->f132 = 0;
        sub->f13A = 0x138;
        e->f25C |= 0x92;
    }
    e->f284 = 1;
    e->f130 = 0;
    {
        s32 w = t2.v[0][e->f08 - 0x40];
        e->f132 = 0;
        e->f134 = -w * 0x12;
    }
    e->f136 = t2.v[1][e->f08 - 0x40];
    e->f13A = t2.v[0][e->f08 - 0x40] * 0x12;
    e->f138 = t2.v[1][e->f08 - 0x40];
    e->f12C = t2.v[1][e->f08 - 0x40];
    e->f12E = t2.v[1][e->f08 - 0x40];
    func_800339dc(e->f208, 0, t3.v[0][e->f08 - 0x40] | (t3.v[1][e->f08 - 0x40] << 16), 0, e->f234 + 0x4C);
    e->f1AA |= 0x1000;
    if (e->f1AA & 0x400) {
        D_800c76b0.f19A5C |= 0x10000000;
        e->f1AA &= ~0x1000;
    } else {
        e->f1AA |= 0x4000;
        e->f1F2 = -1;
        e->f1FE = -1;
        if (e->f08 == 0x41 || e->f08 == 0x43 || e->f08 == 0x45 || e->f08 == 0x4F) {
            D_800c76b0.f19A5C &= ~0x10000000;
        }
    }
    if (e->f1AA & 0x4000) {
        e->f04.b.b0 = 4;
        e->f04.b.b1 = 6;
    }
    D_8011a904[e->f08 - 0x40](e);
}
