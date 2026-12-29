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
    s16 s[2];
    u8 b[4];
} Entry30;

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80033648();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl30_80163620();
extern s32 ovl30_80167374();
extern s32 ovl30_801677b0();
extern Entry30 ovl30_D_80167d6c[];
void ovl30_80163ab4(void *arg0, s32 arg1, s32 arg2) {
    s32 var_a0;
    s32 temp_s0_2;
    s32 var_a1;
    s8 temp_a0;
    u32 temp_s0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 4;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 4;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    temp_s0 = *(*(u16 **)((s8 *)(arg0) + (0x214))) & 7;
    if ((temp_s0 != 0) && ((*(s8 *)((s8 *)(arg0) + (0x206))) != temp_s0) && (ovl30_801677b0(arg0, temp_s0 - 1) != 0)) {
        var_a0 = 0xD;
        if (temp_s0 < 3U) {
            var_a0 = 3;
        }
        func_80077d18(var_a0, arg0);
        (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) temp_s0;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 4;
    }
    if ((*(s8 *)((s8 *)(arg0) + (0x207))) != 0) {
        temp_a0 = (*(s8 *)((s8 *)(arg0) + (0x206)));
        temp_s0_2 = ovl30_D_80167d6c[temp_a0 - 1].s[0];
        if (temp_a0 < 3) {
            ovl30_80167374(arg0, (temp_s0_2 + 1) & 0xFF, 1);
            ovl30_80167374(arg0, (temp_s0_2 + 3) & 0xFF, 1);
        } else {
            ovl30_80167374(arg0, temp_s0_2 & 0xFF, 1);
        }
        (*(s8 *)((s8 *)(arg0) + (0x207))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x207))) - 1);
    }
    ovl30_80163620(arg0, (ovl30_D_80167d6c[(*(s8 *)((s8 *)(arg0) + (0x206)))].b[1] + 1) & 0xFF);
}
