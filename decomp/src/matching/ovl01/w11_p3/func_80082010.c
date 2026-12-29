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
    u8 pad0[0x19A7A];
    u16 f19A7A;
} S_800c76b0;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    u16 f66;
    u8 pad68[0x182];
    s8 f1EA;
    u8 pad1EB[0x29];
    u32 *f214;
    u8 pad218[0x50];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f268;
    u8 pad26A[6];
    u16 f270;
    u16 f272;
} S_arg0;

extern void func_80032bd8(S_arg0 *, s32, s32);
extern void func_800334c8(S_arg0 *, s32, s32, s32);
extern void func_80077f30(s32, s32, S_arg0 *);
extern s32 func_80089d54(S_arg0 *, s32, s32, s32);
extern S_800c76b0 D_800c76b0;

void func_80082010(S_arg0 *arg0, s32 arg1, s32 arg2) {
    u32 flags;
    u32 f;
    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f1EA = 7;
        if (arg0->f268.h & 0x40) {
            arg0->f1EA = 0;
        }
        f = arg0->f268.h;
        if (f & 0x100) {
            u32 x = f & 0x80;
            func_800334c8(arg0, arg1, arg2, x != 0);
        }
    case 1:
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(0, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 2;
        }
        func_800334c8(arg0, arg1, arg2, arg0->f268.b.lo >> 7);
        if (func_80089d54(arg0, arg1, arg2, ((arg0->f268.b.lo >> 7) << 16) | 0x200) != 0) {
            arg0->f6 = 2;
            if (arg0->f268.h & 4) {
                arg0->f6 = 1;
            }
            arg0->f66 += arg0->f272;
            func_80032bd8(arg0, 0, 0);
            return;
        }
        func_80032bd8(arg0, 0, 0);
        f = arg0->f268.h;
        if (f & 8) {
            u32 x = f & 0x80;
            u32 b = (x != 0);
            if (func_80089d54(arg0, arg1, arg2, (b << 16) | 0x200) != 0) {
                arg0->f6 = 2;
                if (arg0->f268.h & 4) {
                    arg0->f6 = 1;
                }
                arg0->f66 += arg0->f272;
            }
            func_80032bd8(arg0, 0, 0);
        }
        arg0->f66 += arg0->f270;
        break;
    case 2:
        break;
    }
}
