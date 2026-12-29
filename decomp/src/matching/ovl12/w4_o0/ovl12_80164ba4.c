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
    s32 f0;
    u8 pad4[2];
    s16 f6;
    u8 pad8[0x1D8];
    s16 f1E0;
    u8 pad1E2[0x12];
    u16 f1F4;
    u8 pad1F6[0x66];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x45];
    s8 f2B5;
    u8 pad2B6[0x14];
    s8 f2CA;
} Arg0;

extern s32 func_80032b5c();
extern f32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl12_80162f54();
void ovl12_80164ba4(Arg0 *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;

    if (!((*(u8 *)((s8 *)(arg0) + (7))) & 0xF)) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        ovl12_80162f54(arg0, 0x41, -0x140);
        arg0->f2CA = 0;
        arg0->f26F |= 0x80;
        arg0->f25C &= 0xFD;
        arg0->f0 |= 8;
    }
    func_80032b5c(arg0, 0);
    func_80089d54(arg0, arg1, arg2, 0x200);
    temp_v0 = arg0->f1F4 - 1;
    arg0->f1F4 = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        arg0->f6 = 0x100;
        arg0->f1E0 = 0x118;
        arg0->f2B5 = 1;
        func_80077d18(3, arg0);
    }
}
