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
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x1B8];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    u8 f206;
    s8 f207;
    u8 pad208[0xB5];
    u8 f2BD;
} Work;

typedef struct {
    u8 pad00[0x19A85];
    s8 f19A85;
    s8 f19A86;
    u8 pad19A87[0x21];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_800331b8(void);
extern u32 func_80033604(void);
extern void func_80033648(Work *);
extern s32 func_80059e00(s32, s32);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl35_8016622c(s32);
extern void ovl35_80166270(Work *, s32, s32);
extern GState D_800c76b0;
extern u8 ovl35_D_80166700[];

void ovl35_80162a04(Work *arg0, s32 arg1, s32 arg2) {
    if (arg0->f04.b.b3 == 0) {
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b3 = 1;
            arg0->f1F4 = 0x14;
            arg0->f207 = 0x14;
            arg0->f206 = 0;
            arg0->f1E8 = 0x0A000000;
            func_80089d54(arg0, arg1, arg2, 0x100);
            D_800c76b0.f19A86 = 1;
        }
        func_80032b5c(arg0, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x18);
        if (!(arg0->f2BD & 1)) {
            arg0->f2C -= 0x37;
        }
        return;
    }
    arg0->f1F4 -= func_800331b8();
    if (arg0->f1F4 <= 0 || arg0->f207 <= 0) {
        arg0->f04.h.h2 = 0x200;
        D_800c76b0.f19A85 = 3;
        return;
    }
    if (!(func_80033604() & 7)) {
        ovl35_80166270(arg0, ovl35_D_80166700[func_80033604() & 3], 2);
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
    arg0->f2C += (arg0->f206++ & 2) ? 0x20 : -0x20;
    if (!(arg0->f206 & 3)) {
        arg0->f207 -= 3;
        if (func_80059e00(3, 0) == 2) {
            ovl35_8016622c(0);
            arg0->f04.h.h2 = 0x200;
        }
    }
}
