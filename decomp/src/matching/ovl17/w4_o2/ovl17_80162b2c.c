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

extern s32 func_80033648();
extern s32 func_80089d54();
extern s32 ovl17_80162c2c();
extern s32 ovl17_801671ec();
extern s32 ovl17_80167938();
void ovl17_80162b2c(void *arg0, s32 arg1, s32 arg2) {
    u8 pad[4];
    u8 temp_v1;
    (void)pad;
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0B000300;
        ovl17_801671ec(arg0, (*(u8 *)((s8 *)(arg0) + (0x2BE))) + 8, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x2B6)))));
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + func_80089d54(arg0, arg1, arg2, 0x400));
        break;
    case 3:
        if (ovl17_80162c2c(arg0, arg1, arg2) != 0) {
block_10:
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(s16 *)((s8 *)(arg0) + (0x2B4))) = 0xF;
        }
        break;
    case 2:
        goto block_10;
    }
    ovl17_80167938(arg0);
    func_80033648(arg0);
}
