#include "common.h"

typedef struct {
    u8 pad0[0x18000];
    u8 pad1[0x1A88];
    u8 f1A88;
} GState;

extern void func_800752dc(s32, s32, s32);
extern void func_80004cfc(s32, s32, s32, void *);
extern GState D_800c76b0;
extern s32 D_800c52dc;
extern void *D_8011a298;
extern u8 D_80115dd8;
extern u8 D_80115ddc;
extern u8 D_80115de0;
extern u8 D_80115de4;
extern u8 D_80115de8;
extern u8 D_80115dec;
extern u8 ovl10_D_8017e370;

void ovl10_8017e20c(void) {
    s32 id;

    switch (D_800c76b0.f1A88) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
        func_800752dc(0x19D, 8, 1);
        D_8011a298 = &D_80115ddc;
        id = 0x658;
        break;
    case 14:
        func_800752dc(0x19E, 8, 1);
        D_8011a298 = &D_80115de8;
        id = 0x65B;
        break;
    case 15:
        func_800752dc(0x19F, 8, 1);
        D_8011a298 = &D_80115dec;
        id = 0x65C;
        break;
    case 12:
        func_800752dc(0x1A0, 8, 1);
        D_8011a298 = &D_80115de0;
        id = 0x659;
        break;
    case 13:
        func_800752dc(0x1A1, 8, 1);
        D_8011a298 = &D_80115de4;
        id = 0x65A;
        break;
    case 0:
    default:
        func_800752dc(0x19C, 8, 1);
        D_8011a298 = &D_80115dd8;
        id = 0x657;
        break;
    }
    func_80004cfc(id, D_800c52dc + 0x3100, 1, &ovl10_D_8017e370);
}
