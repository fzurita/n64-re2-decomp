/* Merged Pure-C TU: ovl01/game/ovl01_mod_002 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u64 *f8;
    u32 fC;
    u64 *f10;
    u32 f14;
    u64 *f18;
    u32 f1C;
    u64 *f20;
    u32 f24;
    u64 *f28;
    u64 *f2C;
    u64 *f30;
    u32 f34;
    u64 *f38;
    u32 f3C;
} Task;
typedef struct {
    s32 f00;
    s32 f04;
    void *f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    void *f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    void *f30;
    s32 f34;
    s32 f38;
    s32 f3c;
} S254f4;

extern u8 D_80018a80[];
extern u8 D_80018b50[];
extern Task *D_800c56ec;
extern u64 D_800c56f8[];
extern S254f4 *D_800c56f0;
extern s32 D_800c6058;
extern u64 D_8001b740[];
extern u64 D_800bb680[];
extern u64 D_800c6378[];
extern Task *D_800c7648;

void func_80025474(Task *arg0) {
    extern u64 *D_800c4ea0;
    extern u64 D_800c52e0[];
    extern u64 *D_800c56e4;

    D_800c56ec = arg0;
    arg0->f0 = 1;
    arg0->f8 = (u64 *)D_80018a80;
    arg0->fC = (u32)(D_80018b50 - D_80018a80);
    arg0->f14 = 0x1000;
    arg0->f1C = 0x800;
    arg0->f20 = D_800c52e0;
    arg0->f24 = 0x400;
    arg0->f28 = D_800c4ea0;
    arg0->f2C = D_800c56e4;
    arg0->f30 = D_800c56f8;
    arg0->f38 = NULL;
    arg0->f3C = 0;
}

void func_800254f4(S254f4 *arg0) {
    extern s32 D_800c4ea0;
    extern s32 D_800c52e0;
    extern s32 D_800c56e4;

    u8 *p = D_80018a80;
    D_800c56f0 = arg0;
    arg0->f00 = 1;
    arg0->f0c = D_80018b50 - p;
    arg0->f14 = 0x1000;
    arg0->f1c = 0x800;
    arg0->f20 = &D_800c52e0;
    arg0->f08 = p;
    arg0->f24 = 0x400;
    arg0->f28 = D_800c4ea0;
    arg0->f2c = D_800c56e4;
    arg0->f30 = &D_800c6058;
    arg0->f38 = 0;
    arg0->f3c = 0;
}

void func_80025574(Task *arg0) {
    extern u64 *D_800c4ea0;
    extern u64 *D_800c56e4;

    D_800c7648 = arg0;
    arg0->f0 = 1;
    arg0->f8 = (u64 *)D_80018a80;
    arg0->fC = (u32)(D_80018b50 - D_80018a80);
    arg0->f14 = 0x1000;
    arg0->f1C = 0x800;
    arg0->f10 = D_8001b740;
    arg0->f18 = D_800bb680;
    arg0->f20 = NULL;
    arg0->f24 = 0;
    arg0->f28 = D_800c4ea0;
    arg0->f2C = D_800c56e4;
    arg0->f30 = D_800c6378;
    arg0->f38 = NULL;
    arg0->f3C = 0;
}
