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
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[0x17E];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    u8 pad1F6[0x6A];
    s16 f260;
    s16 f262;
} Work;

typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
} GlobalC76B0;

extern void func_80032b5c(void *, s32);
extern void func_80032dbc(void *, s32, s32, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80077d18(s32, void *);
extern s32 func_80083d2c(void *, s32);
extern s32 func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;

void ovl29_80162b50(Work *arg0, s32 arg1, s32 arg2) {
    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x01001F00;
        if (arg0->f1AA & 1) {
            arg0->f1E8 = 0x02001F00;
        }
        *((u8 *)arg0 + 6) = 1;
        arg0->f1F4 = 0;
    case 1:
        if (!(arg0->f1AA & 1)) {
            func_80032dbc(arg0, arg0->f260, arg0->f262, 0x20);
            if (func_80032e74(arg0, arg0->f260, arg0->f262, 0x338) != 0) {
                func_80032dbc(arg0, arg0->f260, arg0->f262, 0x30);
            }
        } else {
            func_80032dbc(arg0, arg0->f260, arg0->f262, 8);
            if (func_80032e74(arg0, arg0->f260, arg0->f262, 0x338) != 0) {
                func_80032dbc(arg0, arg0->f260, arg0->f262, 0x10);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (*((u8 *)arg0 + 0x1EA) >= 0x10) {
            arg0->f1E0 >>= 1;
        }
        if (func_80083d2c(&arg0->f28, D_800c76b0.f18290) == 0) {
            arg0->f1E0 += 0x14;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            arg0->f1F4++;
            if (arg0->f1AA & 1) {
                if (func_80033604() & 1) {
                    func_80077d18(9, arg0);
                }
            }
            if (!(arg0->f1AA & 1) && !(arg0->f1F4 & 1)) {
                func_80077d18(0xD, arg0);
            }
        }
        func_80032b5c(arg0, 0);
        break;
    }
}
