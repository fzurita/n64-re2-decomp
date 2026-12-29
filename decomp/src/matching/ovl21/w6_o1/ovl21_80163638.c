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
    u8 pad[0x2C4];
    s8 f2C4;
} Obj_ovl21_80163638;

extern void ovl21_801636e4(Obj_ovl21_80163638 *, s32, s32, s32);

void ovl21_80163638(Obj_ovl21_80163638 *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        ovl21_801636e4(arg0, 0, 0x10, 0x1000);
        break;
    case 11:
        ovl21_801636e4(arg0, 4, 9, 0x800);
        break;
    case 13:
        ovl21_801636e4(arg0, 0, 0x10, 0x1000);
        break;
    case 14:
        arg0->f2C4 = 7;
        break;
    case 15:
        ovl21_801636e4(arg0, 0, 0x10, 0x1000);
        break;
    case 18:
        ovl21_801636e4(arg0, 0, 0x10, 0x1000);
        break;
    case 9:
    case 10:
    case 16:
    case 17:
    case 19:
        ovl21_801636e4(arg0, 5, 4, 0x1300);
        break;
    }
}
