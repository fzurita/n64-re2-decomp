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
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1E1];
    u8 f1E8;
    s8 f1E9;
    u8 pad1EA[0x86];
    s16 f270;
    u8 pad272[0x56];
    u16 f2C8;
} Obj_ovl14_80166810;

extern void func_80036be4(void *, s32, s32, s32);
extern void func_80036d14(void *, s32, s32, s32);

void ovl14_80166810(Obj_ovl14_80166810 *arg0) {
    switch (arg0->f6) {
    case 0:
        arg0->f1E9 = 0;
        arg0->f2C8 |= 4;
        func_80036be4(arg0, 0, 0, 0);
        if (arg0->f270 != 0) {
            arg0->f270 = 0;
            arg0->f1E8 = 0xFF;
            arg0->f6++;
        }
        break;
    case 1:
        func_80036d14(arg0, 0, 0, 0);
        if (arg0->f270 != 0) {
            arg0->f6++;
        }
        break;
    case 2:
        break;
    }
}
