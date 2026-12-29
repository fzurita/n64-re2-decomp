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

extern s32 func_80033604(void);
extern s32 ovl12_80164d5c();
extern s32 ovl12_80164d90();
extern s32 ovl12_80166980();
void ovl12_801658ec(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl12_80164d90();
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 8;
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
        (*(u8 *)((s8 *)(arg0) + (0x207))) = 0U;
    }
    ovl12_80164d5c(arg0, arg1, arg2);
    (*(s8 *)((s8 *)(arg0) + (0x207))) += 1;
    if ((s8)((*(s8 *)((s8 *)(arg0) + (0x207))) % 3) == 0) {
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
    }
}
