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
    u8 pad7[0x25];
    s32 f2C;
    u8 pad30[0x1B2];
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[0x72];
    s16 f25E;
    u8 pad260[0x5C];
    s16 f2BC;
    u8 pad2BE[2];
    u16 f2C0;
    s16 f2C2;
} Work;

extern u32 func_80033604(void);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl27_80163bb8(void *, s32, s32);

void ovl27_80162cf4(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f2BC = arg0->f2C0 + 0x400;
        arg0->f2C2 = (func_80033604() & 1) ? 0x400 : -0x400;
        arg0->f1E2 = 40;
        arg0->f1E8 = ((func_80033604() & 7) << 16) + 0x05000700;
        ovl27_80163bb8(arg0, 0, 1);
    case 1:
        arg0->f2C += arg0->f1E2;
        arg0->f1E2 += 40;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f6 = 2;
            arg0->f2C = arg0->f25E;
            arg0->f1E8 = ((func_80033604() & 0x1F) << 16) + 0x02000700;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
}
