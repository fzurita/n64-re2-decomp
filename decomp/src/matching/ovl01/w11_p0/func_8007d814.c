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
    u8 a[3];
} Byte3;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[6];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    u8 f206;
    u8 pad207[0xD];
    s32 *f214;
} Arg7d814;

typedef struct {
    u8 pad0[0x1EA];
    u8 f1EA;
} Arg7d814_1EA;

extern void func_80032b5c(void *, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern void func_80077f30(s32, s32, void *);
extern void func_80089d54(void *, s32, s32, s32);
extern Byte3 D_800b9c24;
extern s32 D_800e1130;

void func_8007d814(Arg7d814 *arg0, s32 arg1, s32 arg2) {
    Byte3 tbl;
    s32 v;
    s32 flags;

    tbl = D_800b9c24;
    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = ((u32)tbl.a[arg0->f1ED] << 24) + 0x700;
        arg0->f06 = 1;
        arg0->f206 = 0;
        v = func_80032e74(&D_800e1130, arg0->f28, arg0->f30, 1);
        arg0->f1F6 = (s16)(v << 7);
        if (arg0->f1F6 == 0) {
            arg0->f1F6 = 0x80;
        }
        arg0->f1F4 = 0x3C;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        arg0->f206++;
        break;
    }
    if (((Arg7d814_1EA *)arg0)->f1EA != 0) {
        arg0->f1E0 >>= 1;
    }
    func_80032b5c(arg0, 0);
}
