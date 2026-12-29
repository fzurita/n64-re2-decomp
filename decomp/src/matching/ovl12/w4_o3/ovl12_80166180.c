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
extern s32 ovl12_80165b38();
extern s32 ovl12_80166980();
void ovl12_80166180(void *arg0) {
    u32 i;

    ovl12_80165b38(arg0);
    if ((u8) (*(u8 *)((s8 *)(arg0) + (0x26E))) < 3U) {
        for (i = 0; i < 0x11U; i++) {
            u8 *p = (*(u8 **)((s8 *)(arg0) + (0x234))) + i * 0x178;
            (*(s32 *)(p + 0x60)) = 0x3F2F;
        }
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 2;
        ovl12_80166980(arg0, func_80033604() & 7, 9);
        ovl12_80166980(arg0, (func_80033604() & 7) | 8, 0xA);
    }
}
