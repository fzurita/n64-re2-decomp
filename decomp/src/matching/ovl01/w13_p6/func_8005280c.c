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

typedef union {
    u32 l;
    struct {
        u16 h;
        u16 l;
    } w;
} U32Split;

typedef struct {
    u8 pad0[0x1820E];
    u8 f1820E;
    u8 f1820F;
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x20];
    u8 f18232;
    u8 f18233;
    u8 pad18234[0x20];
    U32Split f18254;
    U32Split f18258;
    u16 f1825C;
    u16 f1825E;
    u16 f18260;
    u16 f18262;
    u32 f18264;
    u32 f18268;
    u32 f1826C;
    u8 pad18270[0x17CC];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x74F2];
    u16 f20F56;
} GlobalC76B0;

typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
    u8 fD00D;
    u8 fD00E;
    u8 fD00F;
} GlobalFE288;

typedef struct {
    u8 pad0[0x7C];
    u16 f7C;
    u8 pad7E[8];
    u16 f86[1];
} Struct131780;

typedef struct {
    u8 pad0[8];
    u32 f8;
    u8 fC;
    u8 fD;
    u8 padE[0xC1];
    u8 fCF;
} StructE9174;

extern void func_80051140(void);
extern u8 func_80052e58(void *);

extern GlobalC76B0 D_800c76b0;
extern StructE9174 D_800e9174;
extern GlobalFE288 D_800fe288;
extern u16 D_8010bfac[];
extern u32 D_8010bfd0;
extern u8 D_8010bfd4;
extern s32 D_8010bfd8;
extern s32 D_8010c124;
extern u8 D_80112974[2];
extern Struct131780 D_80131780;

void func_8005280c(void) {
    u8 i;
    u32 raw;
    u32 trg;

    if (!(D_800c76b0.f19A3C & 0x2000) && !(D_800c76b0.f19A5C & 0x8000)) {
        D_80112974[0] = func_80052e58(&D_8010bfd8);
        D_80112974[1] = func_80052e58(&D_8010c124);
    } else {
        D_80112974[1] = 0;
        D_80112974[0] = 0;
    }

    D_800c76b0.f18258.l = D_800c76b0.f18254.l;
    func_80051140();

    if (!(D_800c76b0.f19A3C & 0x2000)) {
        D_800c76b0.f18254.l = ~((D_800c76b0.f18232 << 24) + (D_800c76b0.f18233 << 16) + (D_800c76b0.f1820E << 8) | D_800c76b0.f1820F);
    } else {
        raw = ~((D_800c76b0.f18232 << 24) + (D_800c76b0.f18233 << 16) + (D_800c76b0.f1820E << 8) | D_800c76b0.f1820F);
        D_800c76b0.f18254.l = raw;
        if ((((D_800c76b0.f18258.l ^ raw) & raw) & 0x20) || D_800c76b0.f20F56 >= D_80131780.f7C) {
            if (D_800c76b0.f19A3C & 0x40000000) {
                if (D_800c76b0.f20F56 < D_80131780.f7C) {
                    D_800e9174.fCF = 1;
                }
                D_800c76b0.f18254.l = 0;
                D_800c76b0.f20F56 = D_80131780.f7C + 1;
            } else {
                D_800c76b0.f19A3C |= 0x1000;
            }
            D_800fe288.fD00C = 0;
            D_800fe288.fD00D = 0;
            D_800fe288.fD00E = 0;
            D_800fe288.fD00F = 0;
        } else if (D_800c76b0.f19A3C & 0x40000000) {
            D_800c76b0.f18210 = 0;
            D_800c76b0.f18211 = 0;
            D_800c76b0.f18254.l = D_80131780.f86[D_800c76b0.f20F56++];
        }
    }

    D_800c76b0.f1826C = D_800c76b0.f18264;
    D_800c76b0.f18264 = 0;
    i = 16;
    do {
        i--;
        if (D_800c76b0.f18254.l & D_8010bfac[i]) {
            D_800c76b0.f18264 |= (1 << i);
        }
    } while (i != 0);

    if (D_800c76b0.f19A60 & 0x01000000) {
        D_8010bfd0 = D_800c76b0.f19A60;
        D_800c76b0.f18210 = 0;
        D_800c76b0.f18211 = 0;
        D_800c76b0.f18264 &= 0x3C00;
    } else if (D_8010bfd0 & 0x01000000) {
        D_8010bfd0 = 0;
        D_800c76b0.f18210 = 0;
        D_800c76b0.f18211 = 0;
        D_800c76b0.f1826C = D_800c76b0.f18264;
    }

    D_800c76b0.f18258.l = (D_800c76b0.f18258.l ^ D_800c76b0.f18254.l) & D_800c76b0.f18254.l;
    D_800c76b0.f18268 = (D_800c76b0.f1826C ^ D_800c76b0.f18264) & D_800c76b0.f18264;
    D_800c76b0.f1825C = D_800c76b0.f18254.w.l;
    D_800c76b0.f18260 = D_800c76b0.f18254.l >> 16;
    D_800c76b0.f18262 = D_800c76b0.f18258.l >> 16;
    D_800c76b0.f1825E = D_800c76b0.f18258.w.l;

    if (D_800c76b0.f18258.l & D_800e9174.f8) {
        D_8010bfd4 = D_800e9174.fC;
    } else {
        if (D_8010bfd4 != 0) {
            if (D_800c76b0.f18254.l & D_800e9174.f8) {
                D_8010bfd4--;
            }
            D_800c76b0.f19A3C &= 0x7FFFFFFF;
            return;
        }
        D_8010bfd4 = D_800e9174.fD;
    }
    D_800c76b0.f19A3C |= 0x80000000;
}
