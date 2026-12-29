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

extern s32 ovl22_80162144();
extern s32 ovl22_D_8016690c;
extern s32 ovl22_D_80166910;
void ovl22_8016592c(void *arg0) {
    s8 val;

    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x4E20) {
        val = 3;
    } else if (ovl22_80162144(4, &ovl22_D_8016690c, &ovl22_D_80166910) == 0) {
        val = 4;
    } else if ((*(u16 *)((s8 *)(arg0) + (0x26C))) & 0x20) {
        val = 1;
    } else {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = val;
}
