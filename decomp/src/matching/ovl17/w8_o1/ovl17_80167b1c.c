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

extern s32 D_800e1130;

void ovl17_80167b1c(void *arg0) {
    void *p = &D_800e1130;
    s32 diff;

    *(s32 *)arg0 &= 0xE3FFFFFF;
    switch (*(u8 *)((s8 *)arg0 + 0x2BE)) {
    case 0:
        *(s32 *)arg0 |= 0x0C000000;
        break;
    case 1:
        *(s32 *)arg0 |= 0x10000000;
        break;
    case 2:
    case 3:
        diff = *(s32 *)((s8 *)p + 0x2C) - *(s32 *)((s8 *)arg0 + 0x2C);
        if (diff > 0x1068) {
            *(s32 *)arg0 |= 0x10000000;
        } else {
            *(s32 *)arg0 |= 0x18000000;
            if (diff < 0x834) {
                *(s32 *)arg0 |= 0x04000000;
            }
        }
        break;
    }
}
