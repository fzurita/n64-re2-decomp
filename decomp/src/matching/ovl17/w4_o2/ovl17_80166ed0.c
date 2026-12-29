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

extern s32 func_800667d4();
extern u8 *D_800e1068[];
s32 ovl17_80166ed0(void *arg0, s16 arg1) {
    u8 **p;
    if (func_800667d4((u8 *)arg0 + 0x28, arg1, 1 << (*(u8 *)((u8 *)arg0 + 0x1A2)), 0x400) != 0) {
        for (p = D_800e1068; *p != NULL; p++) {
            if (*p != *(u8 **)((u8 *)arg0 + 0x2C4)) {
                if (*(u32 *)(*p + 0xC) >= (u32)(-(*(s32 *)((u8 *)arg0 + 0x2C)) / 1800)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
