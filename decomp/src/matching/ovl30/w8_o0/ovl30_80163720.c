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

extern s32 func_80089d54();
extern s32 ovl30_801631d4();
extern s32 ovl30_80167374();
extern Entry30 ovl30_D_80167d6c[];
void ovl30_80163720(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;
    s16 temp_s0;
    void *temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        temp_a1 = (*(s16 *)((s8 *)(temp_s2) + (2)));
        if (temp_a1 == 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x072E0F00;
        } else {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08260F00;
        }
        temp_s0 = ovl30_D_80167d6c[temp_a1].s[0];
        ovl30_80167374(arg0, (temp_s0 + 1) & 0xFF, 6);
        ovl30_80167374(arg0, (temp_s0 + 2) & 0xFF, 6);
        ovl30_80167374(arg0, (temp_s0 + 3) & 0xFF, 6);
    }
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(((unsigned char *)(temp_s2) + (*(s16 *)((s8 *)(temp_s2) + (2))))) + (4))) = 0x1E;
        ovl30_801631d4(arg0);
        (*(s8 *)((s8 *)(temp_s2) + (0xC))) = 0;
    }
}
