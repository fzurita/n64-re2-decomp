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
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x25C];
        u16 f25C;
        u8 pad25E[0xA];
        u32 f268;
        u8 pad26C[0x2CD];
        s8 f539;
        u8 pad53A[0x1502];
        s32 f1A3C;
    } s18000;
} GameState;

typedef struct {
    u8 pad00[2];
    s8 f02;
    u8 pad03[1];
    s16 f04;
    s16 f06;
} SndEntry;

typedef struct {
    s8 f00;
    u8 pad01[7];
} MenuItem;

extern void func_800750b0(s32);
extern void func_8007604c(s32);
extern void func_80077adc(s32, s32);
extern void func_80079344(s32, s32, s32);
extern void ovl05_8017dc48(s32, u8, u8);

extern GameState D_800c76b0;
extern u8 D_80119e73;
extern u8 D_80119e74;
extern SndEntry D_80119ee4[];
extern u8 ovl05_D_8017de20[][2];
extern MenuItem ovl05_D_8017df58[];
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5c1;
extern u8 ovl05_D_8017e5c3;
extern u8 ovl05_D_8017e5c4[];
extern s8 ovl05_D_8017e5c9;
extern s8 ovl05_D_8017e5ca;
extern u8 ovl05_D_8017e5cc;
extern s8 ovl05_D_8017e5cd;
extern s32 ovl05_D_8017e5d0;

void ovl05_8017c480(void) {
    ovl05_8017dc48(0, D_80119e74, ovl05_D_8017e5cc);
    ovl05_8017dc48(3, D_80119e73, ovl05_D_8017e5cc);

    if ((D_800c76b0.s18000.f268 & 0x2000) ||
        ((D_800c76b0.s18000.f268 & 0x1000) && ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 3)) {
        ovl05_D_8017e5c9 = 2;
        ovl05_D_8017e5ca = 0;
        ovl05_D_8017e5d0 = 0x2C808080;
        ovl05_D_8017e5cd = 0;
        ovl05_D_8017e5bf |= 8;
        func_80077adc(0x04050000, 0);
        return;
    }

    if (D_800c76b0.s18000.f268 & 0x1000) {
        return;
    }

    if (D_800c76b0.s18000.f25C & 0xA000) {
        if (ovl05_D_8017e5c3 >= 10) {
            ovl05_D_8017e5c3--;
            ovl05_D_8017e5c1 = 10;
        }
    } else {
        ovl05_D_8017e5c1 = 1;
        ovl05_D_8017e5c3 = 0;
    }

    if (D_800c76b0.s18000.f1A3C < 0) {
        if (D_800c76b0.s18000.f25C & 0x1000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f00 = 5;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] < 4) {
                ovl05_D_8017e5c4[ovl05_D_8017e5cc]--;
                if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 0xFF) {
                    ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
                } else {
                    func_80077adc(0x04040000, 0);
                }
            }
        }
        if (D_800c76b0.s18000.f25C & 0x4000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 0 || ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 4) {
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f00 = 1;
            } else {
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f00 = 5;
            }
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] < 4) {
                ovl05_D_8017e5c4[ovl05_D_8017e5cc]++;
                if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 4) {
                    ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 3;
                } else {
                    func_80077adc(0x04040000, 0);
                }
            } else {
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 1;
                func_80077adc(0x04040000, 0);
            }
        }
        if (D_800c76b0.s18000.f25C & 0x8000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            switch (ovl05_D_8017e5c4[ovl05_D_8017e5cc]) {
            case 0:
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0]].f00 = 5;
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 4;
                D_800c76b0.s18000.f539 = 1;
                func_8007604c(1);
                func_80077adc(0x04040000, 0);
                break;
            case 1:
                ovl05_D_8017e5c3++;
                D_80119e74 -= ovl05_D_8017e5c1;
                if (D_80119e74 >= 101) {
                    D_80119e74 = 0;
                } else {
                    func_80077adc(0x04040000, 0);
                }
                ovl05_8017dc48(0, D_80119e74, ovl05_D_8017e5cc);
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 7].f00 = 1;
                func_80079344(D_80119ee4[0].f02, D_80119ee4[0].f04, D_80119ee4[0].f06);
                func_80079344(D_80119ee4[1].f02, D_80119ee4[1].f04, D_80119ee4[1].f06);
                func_80079344(D_80119ee4[2].f02, D_80119ee4[2].f04, D_80119ee4[2].f06);
                func_800750b0(1);
                break;
            case 2:
                ovl05_D_8017e5c3++;
                D_80119e73 -= ovl05_D_8017e5c1;
                if (D_80119e73 >= 101) {
                    D_80119e73 = 0;
                } else {
                    func_80077adc(0x04040000, 0);
                }
                ovl05_8017dc48(3, D_80119e73, ovl05_D_8017e5cc);
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 11].f00 = 1;
                func_800750b0(1);
                break;
            case 4:
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 4].f00 = 5;
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
                D_800c76b0.s18000.f539 = 0;
                func_8007604c(0);
                func_80077adc(0x04040000, 0);
                break;
            }
        }
        if (D_800c76b0.s18000.f25C & 0x2000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            switch (ovl05_D_8017e5c4[ovl05_D_8017e5cc]) {
            case 0:
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0]].f00 = 5;
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 4;
                D_800c76b0.s18000.f539 = 1;
                func_8007604c(1);
                func_80077adc(0x04040000, 0);
                break;
            case 1:
                ovl05_D_8017e5c3++;
                D_80119e74 += ovl05_D_8017e5c1;
                if (D_80119e74 >= 101) {
                    D_80119e74 = 100;
                } else {
                    func_80077adc(0x04040000, 0);
                }
                ovl05_8017dc48(0, D_80119e74, ovl05_D_8017e5cc);
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 9].f00 = 1;
                func_80079344(D_80119ee4[0].f02, D_80119ee4[0].f04, D_80119ee4[0].f06);
                func_80079344(D_80119ee4[1].f02, D_80119ee4[1].f04, D_80119ee4[1].f06);
                func_80079344(D_80119ee4[2].f02, D_80119ee4[2].f04, D_80119ee4[2].f06);
                func_800750b0(1);
                break;
            case 2:
                ovl05_D_8017e5c3++;
                D_80119e73 += ovl05_D_8017e5c1;
                if (D_80119e73 >= 101) {
                    D_80119e73 = 100;
                } else {
                    func_80077adc(0x04040000, 0);
                }
                ovl05_8017dc48(3, D_80119e73, ovl05_D_8017e5cc);
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 13].f00 = 1;
                func_800750b0(1);
                break;
            case 4:
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 4].f00 = 5;
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
                D_800c76b0.s18000.f539 = 0;
                func_8007604c(0);
                func_80077adc(0x04040000, 0);
                break;
            }
        }
    }

    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 7].f00 = 0;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 8].f00 = 1;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 9].f00 = 0;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 10].f00 = 1;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 11].f00 = 0;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 12].f00 = 1;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 13].f00 = 0;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 14].f00 = 1;

    if (D_800c76b0.s18000.f25C & 0x8000) {
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 1) {
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 7].f00 = 1;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 8].f00 = 0;
        }
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 2) {
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 11].f00 = 1;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 12].f00 = 0;
        }
    }
    if (D_800c76b0.s18000.f25C & 0x2000) {
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 1) {
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 9].f00 = 1;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 10].f00 = 0;
        }
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 2) {
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 13].f00 = 1;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 14].f00 = 0;
        }
    }
}
