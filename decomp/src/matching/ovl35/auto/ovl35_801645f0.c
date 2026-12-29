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
extern s32 ovl35_D_801667a8;
void ovl35_801645f0(void *arg0, s32 arg1, s32 arg2) {
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    ((s32 (*)()) (&ovl35_D_801667a8)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 0) {
        func_80089d54(arg0, arg1, arg2, 0x100);
    }
    (*(u16 *)((s8 *)(temp_s1) + (0x1C))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(temp_s1) + (0x1E))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(temp_s1) + (0x20))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
}
