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

extern void ovl22_80162568();
extern void ovl22_801626f0();
extern void ovl22_80162910();
extern void ovl22_801629bc();

void ovl22_801623c8(void *arg0) {
    s32 v0;

    v0 = *(u8 *)((s8 *)arg0 + 0x2C5);
    *(s8 *)((s8 *)arg0 + 0x2C4) = 0;
    switch (v0) {
    case 1:
        break;
    case 2:
    case 3:
    case 4:
        ovl22_80162568(arg0, 1, 0, 6, 0x1000, 3);
        break;
    case 5:
    case 6:
        ovl22_80162568(arg0, 1, 0, 6, 0x1600, 3);
        break;
    case 7:
        ovl22_80162568(arg0, 4, 0, 6, 0x1500, 3);
        ovl22_80162568(arg0, 2, 0, 6, 0x1400, 2);
        break;
    case 8:
        ovl22_80162568(arg0, 4, 0, 6, 0x1500, 3);
        ovl22_80162568(arg0, 4, 0, 6, 0x1400, 2);
        break;
    case 9:
        ovl22_80162568(arg0, 5, 5, 4, 0x1000, 3);
        break;
    case 10:
        ovl22_80162910(arg0);
        break;
    case 11:
        ovl22_80162568(arg0, 5, 4, 9, 0x1500, 3);
        break;
    case 12:
        break;
    case 13:
        ovl22_80162568(arg0, 1, 0, 6, 0x1000, 3);
        break;
    case 14:
        ovl22_801629bc(arg0);
        break;
    case 16:
        ovl22_80162568(arg0, 5, 5, 4, 0x1600, 3);
        break;
    case 15:
    case 18:
        ovl22_801626f0(arg0);
        break;
    case 17:
    case 19:
        break;
    }
}
