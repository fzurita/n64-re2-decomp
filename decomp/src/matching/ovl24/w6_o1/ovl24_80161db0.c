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

extern s32 func_80089d54(void *, s32, s32, s32);

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[0x1E2];
    s32 f1E8;
    u8 pad1EC[0x84];
    s16 f270;
} Obj_ovl24_80161db0;

void ovl24_80161db0(Obj_ovl24_80161db0 *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f5) {
    case 0:
        if (arg0->f270 == 0) {
            break;
        }
        arg0->f5 = 1;
        arg0->f1E8 = 0;
    case 1:
        arg0->f5 += func_80089d54(arg0, arg1, arg2, 0x1000);
        break;
    case 2:
        break;
    }
}
