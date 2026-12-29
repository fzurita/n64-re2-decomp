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

extern void func_80036c68(void *, s32, s32, s32);
extern void func_80089d54(void *, s32, s32, s32);

typedef struct {
    s32 f0;
    u8 pad4[2];
    u8 f6;
    u8 pad7[0x1E1];
    union {
        s32 w;
        u8 b;
    } f1E8;
    u8 pad1EC[0x40];
    s32 f22C;
    s32 f230;
    u8 pad234[0x28];
    u8 f25C;
    u8 pad25D[0x13];
    u16 f270;
} Obj_ovl22_80164780;

void ovl22_80164780(Obj_ovl22_80164780 *arg0) {
    switch (arg0->f6) {
    case 0:
        arg0->f270 = 0;
        arg0->f25C |= 4;
        arg0->f6++;
        arg0->f0 |= 8;
    case 1:
        if (!(arg0->f270 & 1)) {
            break;
        }
        arg0->f6++;
    case 2:
        func_80036c68(arg0, 1, 0, 0);
        if (arg0->f270 & 2) {
            arg0->f1E8.w = 0x1F00;
            arg0->f6++;
        }
        break;
    case 3:
        arg0->f1E8.b = 0;
        func_80089d54(arg0, arg0->f22C, arg0->f230, 0x80);
        if (arg0->f270 & 4) {
            arg0->f6++;
        }
        break;
    case 4:
        func_80036c68(arg0, 1, 0x1F, 0);
        break;
    }
}
