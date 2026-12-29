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
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
} Work;

typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
} GState;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern s32 func_80033604(void);
extern void func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl29_80164490(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x01001F00;
        if (arg0->f1AA & 1) {
            arg0->f1E8.w = 0x02001F00;
        }
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 0x28;
    case 1:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        func_800334c8(arg0, arg1, arg2, 1);
        if (arg0->f1E8.b.b2 >= 0x15) {
            arg0->f1E0 >>= 1;
        }
        func_80089d54(arg0, arg1, arg2, 0x10080);
        func_80032b5c(arg0, 0);
        if (--arg0->f1F4 == -1) {
            arg0->f04.w = 0x01010000;
            if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400) == 0 && arg0->f28C < 0xBB8U) {
                arg0->f04.w = 0x01020000;
                if ((func_80033604() & 1) || D_800c76b0.f19C72 <= 0) {
                    arg0->f04.w = 0x01040000;
                }
            }
        }
        break;
    }
}
