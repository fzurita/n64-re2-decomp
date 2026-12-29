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

extern s32 func_80033604();
extern s32 ovl12_80166980();
extern s32 ovl12_D_80166f68;
void ovl12_80166210(void *arg0) {
    u8 temp_v0;

    ((s32 (*)()) (&ovl12_D_80166f68)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x207))) + 1;
    (*(u8 *)((s8 *)(arg0) + (0x207))) = temp_v0;
    if (temp_v0 & 1) {
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
    }
}
