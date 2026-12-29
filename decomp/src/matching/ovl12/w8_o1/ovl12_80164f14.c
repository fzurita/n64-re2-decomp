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

extern s32 func_80032bd8();
extern s32 func_80033604(void);
extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl12_80165a5c();

void ovl12_80164f14(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_a2;
    s16 var_v0;
    s8 *temp_s1;

    temp_s1 = (s8 *)arg0 + 0x2B4;
    func_80032bd8(arg0, *(s16 *)((s8 *)arg0 + 0x1F4), 0);
    *(u16 *)((s8 *)arg0 + 0x1E2) += 0x28;
    temp_a2 = *(s16 *)((s8 *)arg0 + 0x25E);
    if (*(s32 *)((s8 *)arg0 + 0x2C) >= temp_a2) {
        *(s16 *)((s8 *)arg0 + 0x1F6) = 0x200;
        *(s32 *)((s8 *)arg0 + 0x2C) = temp_a2;
        *(s8 *)(temp_s1 + 1) = 0;
        *(s8 *)(temp_s1 + 8) = 1;
        ovl12_80165a5c(arg0, 0);
        if (((0x404 >> (func_80033604() & 0xF)) & 1)
            && !(*(u8 *)(temp_s1 + 0xB) & 0x80)
            && (*(s16 *)((s8 *)arg0 + 0x1F2) >= 0)
            && (*(u8 *)(temp_s1 + 0x15) == 0)) {
            func_80077d18(0xA, arg0);
            var_v0 = 0x300;
        } else {
            func_80077d18(0xB, arg0);
            var_v0 = 0x200;
        }
        *(s16 *)((s8 *)arg0 + 6) = var_v0;
    }
    if (*(u8 *)((s8 *)arg0 + 0x1E9) != 3) {
        func_80089d54(arg0, arg1, arg2, 0x200);
    }
}
