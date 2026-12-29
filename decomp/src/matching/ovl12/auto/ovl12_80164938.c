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

extern s32 func_80089d54();
extern s32 ovl12_80163060();
void ovl12_80164938(void *arg0, s32 arg1, s32 arg2) {
    (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 1;
    if (ovl12_80163060() < 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x15000F00;
        func_80089d54(arg0, arg1, arg2, 0x100);
    }
    if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x16000F00;
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 1;
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) -((s32) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) << 0x10) >> 0x11);
    }
}
