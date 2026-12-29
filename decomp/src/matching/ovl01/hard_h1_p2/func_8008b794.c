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

typedef void (*Fn8b794)(void);

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot8b794;

typedef struct {
    u8 pad0[0x2C];
    void *f2C;
} Room8b794;

typedef struct {
    u8 pad0[0x1827C];
    Room8b794 *f1827C;
    u8 pad18280[0x17DC];
    s32 f19A5C;
    u8 pad19A60[0x7A28];
    u8 f21488;
    u8 pad21489[0x173];
    union {
        u16 f215FC;
        struct {
            u8 f215FC_b;
            u8 f215FD;
        } b;
    } u215FC;
    u8 pad215FE[0x21A];
    Slot8b794 slots[10];
    u8 f21840;
} S_c76b0;

typedef struct {
    u8 pad0[0x215FD];
    u8 f215FD;
} S_c76b0_b;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 fB;
    u8 fC;
    u8 fD;
    u8 padE[2];
    u8 f10;
    u8 pad11[5];
    u8 f16;
    u8 pad17[4];
    u8 f1B;
    u8 pad1C[0x24];
    u16 f40;
    u16 f42;
    u8 pad44[0x3547];
    u8 f358B;
    u8 f358C;
    u8 f358D;
} S_bf98;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[5];
} Flag8b794;

extern s32 func_80025b0c(void);
extern void func_80026980(s32);
extern void func_800274e4(s32, s32);
extern void func_800428e0(s32);
extern void func_80043620(void);
extern void func_8004cd88(s32);
extern void func_8004ce90(s32);
extern void func_80052bbc(u32, s32);
extern s32 func_800837ac(void *, u32);
extern void func_8008b130(void);
extern void func_8008c568(void);
extern void func_8008c970(u32, void *);
extern void func_8008ccbc(s32);
extern void func_8008d2e4(void *);
extern void func_80095b90(void);
extern void func_800961dc(void);
extern void func_800964c0(void);
extern void func_80096794(void);
extern void func_80096c8c(void);
extern void func_80097068(void);
extern void func_80097764(void);
extern void func_80097b68(void);
extern void func_80097f14(void);
extern void func_80098088(void);

extern u32 D_800c52dc;
extern S_c76b0 D_800c76b0;
extern s32 D_800e8b58;
extern s32 D_800e8cc0;
extern s32 D_800e8d48;
extern u8 D_800e9182;
extern u32 D_8010bfa8;
extern Fn8b794 D_8012be14[][3];
extern s32 D_8012be50;
extern S_bf98 D_8012bf98;
typedef struct {
    u8 f0;
} S_12f528;

extern u8 D_8012f528;
extern void *D_8012f52c;
extern Flag8b794 D_8012ffa8[];
extern s32 D_80130724;
extern s32 D_801307d4;
extern void *D_80130ce4;
extern s32 D_8013a370;

void func_8008b794(void) {
    S_bf98 *bf = &D_8012bf98;
    S_c76b0 *g = &D_800c76b0;
    u32 i;

    func_8004ce90(0);
    D_8010bfa8 = (D_8010bfa8 << 1) | 1;
    D_8013a370 = func_80025b0c();
    func_80026980(0);
    func_800274e4(4, 13);
    func_80052bbc(0xF01C, 2566);
    func_800428e0(208);
    D_800e9182 = 0;
    func_8008b130();
    if (g->f19A5C >= 0) {
        D_80130ce4 = &D_80130724;
    } else {
        D_80130ce4 = &D_801307d4;
    }
    if (bf->f1B != 0) {
        func_8008d2e4((void *)(D_800c52dc + 0x3B800));
        i = 10;
        do {
            i--;
            if (g->slots[i].f2 == 2) {
                func_8008c970((i >> 1) + i, (void *)(D_800c52dc + 0x3B800 + (g->slots[i].f0 + 86) * 1200));
            } else {
                func_8008c970((i >> 1) + i, (void *)(D_800c52dc + 0x3B800 + g->slots[i].f0 * 1200));
            }
        } while (i != 0);
        bf->f1B = 0;
    }
    if (func_800837ac(&D_800e8d48, 63) != 0) {
        D_800c76b0.f21488 = 10;
    }
    if (D_800c76b0.f19A5C >= 0 && func_800837ac(&D_800e8cc0, 162) != 0) {
        D_800c76b0.f21840 = 47;
    }
    for (i = 1; i < 20U; i++) {
        if (func_800837ac(&D_800e8b58, i) != 0) {
            D_8012ffa8[i].f2 |= 0x10;
        } else {
            D_8012ffa8[i].f2 &= ~0x10;
        }
    }
    D_8012f528 = D_800c76b0.u215FC.b.f215FD;
    D_8012f52c = D_800c76b0.f1827C->f2C;
    D_800c76b0.u215FC.f215FC = 0;
    D_800c76b0.f1827C->f2C = &D_8012be50;
    func_80097764();
    func_80095b90();
    func_80097b68();
    func_80098088();
    func_80096794();
    func_800961dc();
    func_800964c0();
    func_80097068();
    func_80097f14();
    func_80096c8c();
    bf->f0 = 0;
    bf->f1 = 0;
    bf->f2 = 0;
    bf->f3 = 0;
    bf->f4 = 0;
    bf->f5 = 0;
    bf->f6 = 0;
    bf->f7 = 0;
    bf->fC = 0;
    bf->fD = 0;
    if (bf->f358B != 0) {
        bf->f9 = 0x80;
        bf->fB = 0;
        bf->f358B = 0;
        bf->f8 = bf->f358C;
        bf->fA = bf->f358D;
    } else {
        bf->f9 = bf->f8;
        bf->fB = bf->fA;
    }
    bf->f16 = 1;
    bf->f40 = 0;
    bf->f42 = 0;
    func_8008ccbc(0);
    func_8008c568();
    while (1) {
        func_80043620();
        D_8012be14[bf->f10][bf->f0]();
        func_8004cd88(1);
    }
}
