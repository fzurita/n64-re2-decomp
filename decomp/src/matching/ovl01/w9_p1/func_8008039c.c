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
    u32 flags;
    union {
        s32 w;
        u8 b[4];
    } f4;
    u8 pad8[0x1D8];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    union {
        s32 w;
        u8 b[4];
    } f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} WorkObj;

extern void func_80032b5c(WorkObj *, s32);
extern void func_80077d18(u8, WorkObj *);
extern s32 func_80089d54(WorkObj *, s32, s32, s32);

void func_8008039c(WorkObj *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f4.b[2]) {
    case 0:
        arg0->f4.b[2] = 1;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f1E8.w = (((arg0->f4.b[1] & 1) + 3) << 24) + 0x300;
        arg0->f1E0 = ((arg0->f4.b[1] & 1) * 400) - 200;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        func_80077d18(arg0->f4.b[2] - 1, arg0);
        arg0->flags &= ~4;
    case 1:
        if (arg0->f1E8.b[2] != 0) {
            func_80032b5c(arg0, 0);
        }
        arg0->f4.b[2] += func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        arg0->f4.w = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= ~0x12;
        break;
    }
}
