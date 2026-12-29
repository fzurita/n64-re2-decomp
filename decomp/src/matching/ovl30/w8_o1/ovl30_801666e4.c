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

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80033648();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl30_80167374();
extern s32 ovl30_80167c1c();
extern s16 ovl30_D_80167d6c;
void ovl30_801666e4(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s1;
    s32 a1;
    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        *(s8 *)((s8 *)arg0 + 0x207) = 0;
        return;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        *(s8 *)((s8 *)arg0 + 5) = 3;
        *(s16 *)((s8 *)arg0 + 6) = 0;
    }
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    if ((**(s32 **)((s8 *)arg0 + 0x214) & 0x10000) && (*(u8 *)((s8 *)arg0 + 7) == 0)) {
        *(u8 *)((s8 *)arg0 + 7) = 1;
        func_80077d18(3, arg0);
        *(s8 *)((s8 *)arg0 + 0x207) = 0xF;
    }
    temp_s1 = ovl30_D_80167d6c;
    a1 = temp_s1 + 1;
    if (*(s8 *)((s8 *)arg0 + 0x207) != 0) {
        ovl30_80167374(arg0, a1 & 0xFF, 1);
        ovl30_80167374(arg0, (temp_s1 + 3) & 0xFF, 1);
        *(s8 *)((s8 *)arg0 + 0x207) -= 1;
    }
    ovl30_80167c1c(arg0);
}
