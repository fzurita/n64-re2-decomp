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
    u8 pad0[0x50];
    s32 f50;
    s32 f54;
} SubCB4;

typedef struct {
    u8 pad[0x19CB4];
    SubCB4 *f19CB4;
} S_800c76b0;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1E1];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
} Work;

extern u32 func_80033604(void);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl33_80166704(void *, s32, s32, s32);
extern S_800c76b0 D_800c76b0;

void ovl33_801632d4(Work *arg0, s32 arg1, s32 arg2) {
    u32 r0, r1;

    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = (((func_80033604() & 3) + 9) << 24) + ((((func_80033604() & 0xFF) % 90) & 0xFF) << 16) + 0x3F00;
        arg0->f6 = 1;
        arg0->f1F6 = (func_80033604() & 0xF) + 60;
        arg0->f206 = 3;
    case 1:
        ovl33_80166704(arg0, D_800c76b0.f19CB4->f50, D_800c76b0.f19CB4->f54, 8);
        func_80089d54(arg0, arg1, arg2, 0x40);
        if (--arg0->f1F6 == -1) {
            arg0->f1E8 = (((((func_80033604() & 0xFF) % 3) & 0xFF) + 9) << 24) + ((((func_80033604() & 0xFF) % 90) & 0xFF) << 16) + 0x3F00;
            arg0->f1F4 = (func_80033604() & 0xF) + 60;
        }
        break;
    }
}
