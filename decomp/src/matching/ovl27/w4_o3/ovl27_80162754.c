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
void ovl27_80162754(void *arg0, s32 arg1, s32 arg2) {
    (*(s8 *)((s8 *)(arg0) + (0x2C6))) = 1;
    func_80089d54(arg0, arg1, arg2, 0x200);
    (*(u8 *)((s8 *)(arg0) + (0x2BF))) &= 0x7F;
    if ((*(u8 *)((s8 *)(arg0) + (0x2C7))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    } else {
        (*(s8 *)((s8 *)(arg0) + (5))) = 8;
    }
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
}
