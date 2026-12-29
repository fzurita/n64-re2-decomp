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
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[4];
    void *f1B0;
    u8 pad1B4[0x35];
    s8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x68];
    s16 f260;
    s16 f262;
    u8 pad264[0x28];
    u32 f28C;
} Obj_ovl22_80163778;

extern void func_80032dbc(void *, s32, s32, s32);
extern s32 func_80032f64(void *, s32, s32);
extern void func_80036c68(void *, s32, s32, s32);
extern u16 func_8006a42c(void *, void *);
extern void ovl22_801621c4(void *);
extern s32 ovl22_80162b88(void *);
extern void ovl22_801633bc(void *);

void ovl22_80163778(Obj_ovl22_80163778 *arg0) {
    s32 ok;

    ovl22_801633bc(arg0);
    if ((arg0->f1AA & 0x300) == 0x100) {
        ok = arg0->f28C < 0x1965U;
    } else {
        ok = arg0->f28C < 0x157DU;
    }
    if (!ok) {
        arg0->f4 = 0x01020000;
        return;
    }
    ovl22_801621c4(arg0);
    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f1E9 = 0;
        (*((u8 *)arg0 + 6))++;
    case 1:
        func_80036c68(arg0, 1, 0xF, 0);
        if (arg0->f1B0 != NULL) {
            u16 dir = func_8006a42c(&arg0->f28, arg0->f1B0);
            if (func_80032f64(arg0, (s16)((dir * 0x400) + 0x800), 0x50) == 0) {
                arg0->f1F4++;
            } else if (arg0->f1F4 < 0x10) {
                arg0->f1F4 = 0;
            }
        }
        func_80032dbc(arg0, arg0->f260, arg0->f262, 0x30);
        if (arg0->f1B0 != NULL && arg0->f1F4 >= 0x3D) {
            arg0->f66 += ovl22_80162b88(arg0) << 5;
            if (arg0->f1F4 >= 0x5D) {
                arg0->f1F4 = 0;
            }
        }
        break;
    }
}
