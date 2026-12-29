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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x1656];
    s16 f1656;
    u8 pad1658[2];
    s16 f165A;
    u8 pad165C[2];
    s16 f165E;
} Sub234;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x102];
    u16 f136;
    u8 pad138[0xBC];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Sub234 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x58];
    s16 f2B8;
    s16 f2BA;
    u8 pad2BC[0xA];
    s8 f2C6;
} Work;

extern void func_80032dbc(void *, s32, s32, s32);
extern s32 func_80036c68(void *, s32, s32, s32);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, void *);
extern s32 ovl22_80161f0c(void *, s32, s32, s32, s32, s32);
extern void ovl22_80162114(s32);
extern void ovl22_8016227c(void *, SVECTOR *, s32);
extern Work D_800e1130;
extern s32 D_800e9028;

void ovl22_80163e6c(Work *arg0) {
    SVECTOR sv1;
    SVECTOR sv2;
    Sub234 *s1 = arg0->f234;
    Work *p = &D_800e1130;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 0;
        (*((u8 *)arg0 + 6))++;
    case 1:
        if (func_80036c68(arg0, 7, 3, 0) != 0) {
            arg0->f2C6 = 35;
            arg0->f4 = 0x01010000;
        }
        func_80032dbc(arg0, p->f28, p->f30, 8);
        sv1.vx = arg0->f2B8;
        sv1.vz = arg0->f2BA;
        if (ovl22_80161f0c(arg0, 15, 5, 14, 600, p->f136 * 2) != 0) {
            func_80077d18(2, arg0);
            func_80052bd0(3, 0);
            func_80052c6c(5, 220, 0);
            func_80052d10(4, 220, 40, 5);
            ovl22_8016227c(arg0, &sv1, 15);
            sv2.vx = s1->f1656;
            sv2.vy = s1->f165A;
            sv2.vz = s1->f165E;
            if (sv2.vy < arg0->f25E - 3000) {
                sv2.vy = arg0->f25E - 3000;
            }
            func_80037780(0x2400, 0, &D_800e9028, &sv2);
            ovl22_80162114(20);
        }
        break;
    }
}
