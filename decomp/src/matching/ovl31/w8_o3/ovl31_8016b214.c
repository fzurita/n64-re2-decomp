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

typedef struct {
    s16 f0;
    s16 f2;
} Elem4;

void ovl31_8016b214(void *arg0, void *arg1) {
    s32 pad[2];

    switch (*(u8 *)((u8 *)arg0 + 0x2C5)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 0x2C5) = 1;
        *(s16 *)((u8 *)arg0 + 0x2C6) = 8;
    case 1:
        (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 -= *(s16 *)((u8 *)arg0 + 0x2C6);
        (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 -= *(s16 *)((u8 *)arg0 + 0x2C6);
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 < 0) {
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 = 0;
        }
        *(s16 *)((u8 *)arg0 + 0x2C6) *= 2;
        *(s16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) >>= 1;
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 < -0x338) {
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 = -0x338;
        }
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 == -0x338 &&
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 == 0) {
            *(u8 *)((u8 *)arg0 + 0x2C5) = 2;
            *(s16 *)((u8 *)arg0 + 0x2C6) = 0;
        }
        break;
    case 2:
        (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 += *(s16 *)((u8 *)arg0 + 0x2C6);
        *(s16 *)((u8 *)arg0 + 0x2C6) += 1;
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 > 0) {
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 = 0;
            *(u8 *)((u8 *)arg0 + 0x2C5) = 3;
        }
        break;
    case 3:
        *(s8 *)((u8 *)arg0 + 0x2C4) = 0;
        *(u8 *)((u8 *)arg0 + 0x2C5) = 0;
        break;
    }
}
