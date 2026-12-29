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
extern f32 func_80077d18();
extern s32 func_800837ac();
extern s32 func_80089d54();
extern s32 D_800e8d00;
void ovl36_80162540(void *arg0, s32 arg1, s32 arg2) {
    s16 temp_v1;

    if (func_800837ac(&D_800e8d00, 0x1F) == 0) {
        if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
            (*(s16 *)((s8 *)(arg0) + (0x68))) = 0x200;
            (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1E2))) < 0x258) {
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
        }
        func_80032bd8(arg0, 0, -(*(s16 *)((s8 *)(arg0) + (0x68))));
        temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x25E)));
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= temp_v1) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) temp_v1;
            (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
            (*(s8 *)((s8 *)(arg0) + (5))) = 0;
            (*(u16 *)((s8 *)(arg0) + (6))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            func_80077d18(1, arg0);
        }
        func_80089d54(arg0, arg1, arg2, 0x80);
    }
}
