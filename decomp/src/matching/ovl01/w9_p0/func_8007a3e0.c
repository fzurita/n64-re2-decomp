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
    u8 f0;
    u8 f1;
} Pair2;

typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x58];
    s32 f60;
    u8 pad64[0x44];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    u16 fC4;
    u16 fC6;
    s32 fC8;
    s32 fCC;
    u8 padD0[0x4C];
    s16 f11C;
    u8 pad11E[0x5A];
} Part7a3e0;

typedef struct {
    u8 pad0[0xE];
    s8 f0E;
} Sub208;

typedef struct {
    u8 pad0[0x1A8];
    u16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x5C];
    Sub208 *f208;
    u8 pad20C[0x28];
    Part7a3e0 *f234;
} Arg7a3e0;

extern void func_8004a5b4(void *, s32);
extern Pair2 D_8011a860[];
extern s32 D_80124838;

void func_8007a3e0(Arg7a3e0 *arg0) {
    s32 i;
    Part7a3e0 *p;

    D_80124838 = 0xFF;
    arg0->f208->f0E = 0;
    if (arg0->f1AA & 0x800) {
        Part7a3e0 *base = arg0->f234;
        Part7a3e0 *src = &base[15];
        p = &base[11];
        p->fA8 = src->fA8;
        p->fAC = src->fAC;
        p->fB0 = src->fB0;
        p->fB4 = src->fB4;
        p->fC4 = src->fC4;
        p->fC6 = src->fC6;
        p->fCC = src->fCC;
        p->fC8 = src->fC8;
        src->f00 = 0;
        p->f00 = 1;
    }
    i = 7;
    if ((*(s32 *)&arg0->f1A8) & 0x300) {
        D_80124838 = 0;
        arg0->f1AA &= 0xFCFF;
        return;
    }
    do {
        p = &arg0->f234[D_8011a860[i - 1].f0];
        func_8004a5b4(&p->f04, 1);
        p->f11C = 0;
        p->f60 = 0;
        p->f04 |= 2;
        i--;
    } while (i != 0);
}
