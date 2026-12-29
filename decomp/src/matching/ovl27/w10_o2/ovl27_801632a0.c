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
extern s32 func_80089d54();
extern s32 ovl27_8016375c();
extern s32 ovl27_80163bb8();

void ovl27_801632a0(void *arg0, s32 arg1, s32 arg2) {
    u32 i;
    u8 *p;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x212) = 0x1000;
        *(s32 *)arg0 |= 0x800;
        for (i = 0; i < 3U; i++) {
            p = *(u8 **)((s8 *)arg0 + 0x234) + i * 0x178;
            *(s32 *)(p + 0x60) = 0x3F2F5F;
        }
        ovl27_80163bb8(arg0, 0, 2);
        if (*(u8 *)((s8 *)arg0 + 0x2C7) == 0) {
            *(s32 *)((s8 *)arg0 + 0x1E8) = ((func_80033604() & 7) << 0x10) + 0x05000700;
        }
    case 1:
        *(s16 *)((s8 *)arg0 + 0x212) -= 0x20;
        if (*(s16 *)((s8 *)arg0 + 0x212) < 0xA00) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s16 *)((s8 *)arg0 + 0x212) = 0xA00;
            for (i = 0; i < 3U; i++) {
                p = *(u8 **)((s8 *)arg0 + 0x234) + i * 0x178;
                *(s16 *)(p + 0x130) = 0;
                *(s16 *)(p + 0x132) = 0;
                *(s16 *)(p + 0x136) = 0x1E;
                *(s8 *)(p + 0x134) = 0x14;
                *(s8 *)(p + 0x135) = 0x14;
                *(s32 *)p |= 0x10;
            }
        }
        if (*(u8 *)((s8 *)arg0 + 0x2C7) == 0) {
            func_80089d54(arg0, arg1, arg2, 0x100);
        }
        break;
    case 2:
        break;
    }
    ovl27_8016375c(arg0, 0);
}
