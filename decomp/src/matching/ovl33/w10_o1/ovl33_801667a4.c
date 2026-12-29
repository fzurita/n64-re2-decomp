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
    u8 pad0[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;

typedef union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } h;
} PosWord;

typedef struct {
    u8 pad0[0xD];
    u8 fD;
    u8 padE[0x112];
    PosWord f120;
    PosWord f124;
    PosWord f128;
    u8 pad12C[0x14];
    PosWord f140;
    PosWord f144;
    PosWord f148;
    u8 pad14C[0x14];
    s32 f160;
    s32 f164;
    s32 f168;
    u8 pad16C[0x14];
    s32 f180;
    s32 f184;
    s32 f188;
    u8 pad18C[0xA8];
    Part *f234;
    u8 pad238[0x84];
    u16 f2BC;
} Work;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;

extern s32 func_8004d3a0(void *, void *);
extern s32 D_800e1130;

void ovl33_801667a4(Work *arg0) {
    SVec d;
    Part *p0 = arg0->f234;
    Part *p1 = &p0[1];

    arg0->f120.l = p1->f4C;
    arg0->f124.l = p1->f50;
    arg0->f128.l = p1->f54;
    arg0->f140.l = p0->f4C;
    arg0->f144.l = p0->f50;
    arg0->f148.l = p0->f54;
    d.x = arg0->f140.h.lo - arg0->f120.h.lo;
    d.y = arg0->f144.h.lo - arg0->f124.h.lo;
    d.z = arg0->f148.h.lo - arg0->f128.h.lo;
    arg0->f160 = arg0->f120.l + (d.x >> 2);
    arg0->f164 = arg0->f124.l + (d.y >> 2);
    arg0->f168 = arg0->f128.l + (d.z >> 2);
    arg0->f180 = arg0->f120.l + (d.x >> 1);
    arg0->f184 = arg0->f124.l + (d.y >> 1);
    arg0->f188 = arg0->f128.l + (d.z >> 1);
    arg0->fD = 0xFF;
    arg0->f2BC &= 0xFFF9;
    arg0->f2BC |= func_8004d3a0(&D_800e1130, arg0) << 1;
}
