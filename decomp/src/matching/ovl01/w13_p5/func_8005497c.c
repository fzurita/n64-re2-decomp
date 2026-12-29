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
    u8 pad0[0x1825E];
    u16 f1825E;
    u8 pad18260[4];
    s32 f18264;
    u8 pad18268[0x1C];
    u8 *f18284;
    u8 pad18288[0x17B8];
    u8 f19A40;
    u8 pad19A41[0x1B];
    s32 f19A5C;
    u8 pad19A60[0x74F9];
    u8 f20F59;
    s8 f20F5A;
} Sys5497C;

typedef struct {
    u8 pad0[0x2D9];
    u8 f2D9;
    u8 pad2DA[0xA];
    u8 f2E4;
} Work5497C;

extern s32 func_80052ffc(s32, s32);
extern s32 func_8005360c(void);
extern void func_800539a0(s32, void *, s32 *);
extern void func_80053d38(void);
extern void func_80053d7c(s32);
extern void func_80053eb8(s32);
extern void func_80054f98(s32, s32);
extern void func_800550ec(s32);
extern s32 func_80082308(void *, void *);
extern void func_80083758(void *, s32);

extern s32 D_800b8d70;
extern s32 D_800b8d8c;
extern s32 D_800b8dc4;
extern s32 D_800b8df0;
extern s32 D_800b8e18;
extern s32 D_800b8e30;
extern s32 D_800b8e38;
extern s32 D_800b8e6c;
extern s32 D_800b8e88;
extern s32 D_800b8eb0;
extern s32 D_800b8ecc;
extern Sys5497C D_800c76b0;
extern s32 D_800e8ce0;
extern Work5497C *D_8010d940;
extern s32 D_8010da20;
extern s32 D_8010da24;
extern u8 D_8010da28;
extern u8 D_80139bee;
extern u8 D_80139bef;

void func_8005497c(void) {
    Work5497C *w;
    s32 state;

    w = D_8010d940;
    if (func_8005360c() == 0) {
        switch (D_8010da28) {
        case 0:
            if (D_8010da24 != 0 && (D_800c76b0.f18264 & 0x1000)) {
                D_8010da20 = 1;
            }
            break;
        case 1:
            if (D_8010da24 != 0) {
                if (D_800c76b0.f1825E & 0xF0) {
                    D_8010da20 = 1;
                }
                if (D_800c76b0.f1825E & 0xF) {
                    D_8010da20 = 1;
                }
            }
            break;
        }
        if (D_8010da20 != 0) {
            D_80139bef = 0;
            D_80139bee = 0;
        }
        state = D_800c76b0.f20F59;
        switch (state) {
        case 0:
            D_8010d940 = (Work5497C *)D_800c76b0.f18284;
            w = D_8010d940;
            D_800c76b0.f18284 = (u8 *)w + 0x5320;
            if (D_800c76b0.f19A5C & 0x200) {
                func_80054f98(D_800c76b0.f19A40 >> 4, 0);
                func_800539a0(0, &D_800b8d70, &D_8010da24);
            } else {
                func_80054f98(D_800c76b0.f19A40 >> 4, 1);
            }
            D_8010da24 = 0;
            D_8010da20 = 0;
            if (D_800c76b0.f19A5C & 0x200) {
                D_800c76b0.f20F59 = 8;
                break;
            }
            D_800c76b0.f20F59 = 1;
            /* fallthrough */
        case 1:
            func_800539a0(1, &D_800b8d8c, &D_8010da24);
            if (D_8010da24 != 0) {
                D_800c76b0.f20F59 = 2;
            }
            break;
        case 2:
            D_80139bef = 0xC;
            func_800539a0(1, &D_800b8dc4, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 3;
            }
            break;
        case 3:
            D_80139bef = 2;
            func_800539a0(1, &D_800b8df0, &D_8010da24);
            if (D_8010da24 != 0) {
                D_800c76b0.f20F59 = 4;
            }
            break;
        case 4:
            D_80139bef = 3;
            func_800539a0(1, &D_800b8e18, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 5;
                D_800c76b0.f20F5A = 1;
            }
            break;
        case 5:
            if (func_80052ffc(8, 0) != 0) {
                D_800c76b0.f20F5A = 2;
                if (func_80082308(&w->f2E4, &D_800b8e30) == 0) {
                    D_800c76b0.f20F59 = 7;
                    func_80053d38();
                } else {
                    D_800c76b0.f20F59 = 6;
                }
            }
            break;
        case 6:
            D_80139bef = 4;
            func_800539a0(1, &D_800b8e38, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 4;
            }
            break;
        case 7:
            D_80139bef = 6;
            func_800539a0(1, &D_800b8e6c, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f19A5C |= 0x200;
                func_80083758(&D_800e8ce0, 0x5B);
                D_800c76b0.f20F59 = 0xC;
            }
            break;
        case 8:
            D_80139bef = 8;
            func_800539a0(1, &D_800b8e88, &D_8010da24);
            if (D_8010da24 != 0) {
                D_800c76b0.f20F59 = 9;
            }
            break;
        case 9:
            D_80139bef = 9;
            func_800539a0(1, &D_800b8eb0, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 0xA;
            }
            break;
        case 10:
            D_80139bee = 0xA;
            D_80139bef = 0xB;
            func_800539a0(1, &D_800b8ecc, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f19A5C &= ~0x200;
                func_800550ec(1);
                return;
            }
            break;
        case 11:
            func_800550ec(1);
            return;
        case 12:
            func_800550ec(0);
            return;
        }
        if (w->f2D9 == 1) {
            w->f2D9 = 0;
            D_800c76b0.f20F59 = 0xB;
        }
    }
    if ((D_8010da20 & D_8010da24) || (state != D_800c76b0.f20F59)) {
        D_80139bef = 0;
        D_8010da24 = 0;
        D_8010da20 = 0;
        D_80139bee = 0;
    }
    func_80053d7c(1);
    func_80053eb8(0x16C);
}
