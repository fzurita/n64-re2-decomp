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
    u32 f00;
    u8 pad04[0x174];
} Part;

typedef struct {
    u8 pad00[8];
    u8 f08;
    u8 pad09[0x22B];
    Part *f234;
} Player;

typedef struct {
    u8 pad00[7];
    u8 f07;
    u8 pad08[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x28];
    u32 *f214;
    u8 pad218[0xA0];
    s8 f2B8;
    u8 pad2B9[1];
    s16 f2BA;
} Work;

extern u32 func_80033604(void);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl26_80166b98(void *, u32, s32);
extern Player D_800e1130;

void ovl26_80163dd8(Work *arg0, s32 arg1, s32 arg2) {
    Player *pl = &D_800e1130;
    u32 flags;
    u32 i;

    switch (arg0->f07) {
    case 0:
        arg0->f07 = 1;
        arg0->f1E8 = 0x0A003F00;
        func_80052c6c(0x14, 0x78, 0);
        func_80052d10(0x1E, 0x78, 0x28, 0x14);
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            arg0->f07 = 2;
            arg0->f1E8 = 0x3F00;
        }
        flags = *arg0->f214;
        if (flags & 0x10000) {
            func_80052bd0(0x1E, 0);
            func_80052c6c(3, 0xC8, 5);
            func_80052c6c(3, 0xC8, 0xF);
            func_80052c6c(8, 0xC8, 0x19);
            func_80052d10(0x3C, 0xC8, 0, 0x21);
            pl->f234[8].f00 &= ~1;
            if (pl->f08 & 1) {
                for (i = 0xF; i < 0x13; i++) {
                    s32 off = i * sizeof(Part);
                    *(u32 *)((u8 *)pl->f234 + off) &= ~1;
                }
            }
            func_80077d18(7, arg0);
            ovl26_80166b98(pl, 8, 8);
        }
        if (flags & 0x20000) {
            ovl26_80166b98(arg0, (u8)((func_80033604() & 0xFF) % 3 + 0xB), 4);
            if (!(func_80033604() & 3)) {
                ovl26_80166b98(arg0, (u8)((func_80033604() & 0xFF) % 3 + 0xB), 5);
            }
        }
        if (flags & 0x40000) {
            ovl26_80166b98(pl, 8, 8);
        }
        break;
    case 2:
        arg0->f2B8 = 1;
        arg0->f2BA = 0x100;
        if (!(func_80033604() & 0xF)) {
            ovl26_80166b98(arg0, (u8)((func_80033604() & 0xFF) % 3 + 0xB), 4);
        }
        func_80089d54(arg0, arg1, arg2, 0x40);
        break;
    }
}
