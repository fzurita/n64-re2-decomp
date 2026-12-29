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
    s16 x;
    s16 z;
} Pair2;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x21];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x77];
    u8 f26F;
    u8 pad270[0x48];
    u16 f2B8;
} Work;

extern u32 func_80033604(void);
extern void func_80089d54(void *, s32, s32, s32);
extern Pair2 ovl29_D_80169894[];

void ovl29_80164e94(Work *arg0, s32 arg1, s32 arg2) {
    s32 idx;

    arg0->f26F |= 0x80;
    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = 0x10000000;
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f1F6 = 5;
        arg0->f6 = 1;
        arg0->f2B8 |= 1;
        arg0->f1AA &= ~0x4000;
    case 1:
        if (--arg0->f1F6 == -1) {
            idx = ((u8)func_80033604() % 3) & 0xFF;
            arg0->f28 = ovl29_D_80169894[idx].x;
            arg0->f30 = ovl29_D_80169894[idx].z;
            arg0->f1F6 = (func_80033604() & 0xF) + 0xF;
            arg0->f66 = (func_80033604() & 0xFF) << 4;
        }
        break;
    case 2:
        arg0->f1F2 = -1;
        arg0->f1AA |= 0x4000;
        break;
    case 3:
        arg0->f1F4 = 10;
        break;
    }
}
