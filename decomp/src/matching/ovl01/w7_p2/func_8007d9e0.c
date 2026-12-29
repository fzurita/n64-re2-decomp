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
    s16 a[3];
} S7d9e0Tbl;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad1[0x1E0 - 7];
    s32 f1e0;
    s16 f1e4;
    u8 pad2[2];
    s32 f1e8;
    u8 pad3[1];
    s8 f1ed;
    u8 pad4[0x214 - 0x1EE];
    s32 *f214;
    u8 pad5[4];
    s32 f21c;
    s32 f220;
} S7d9e0Obj;

extern void func_80077f30(s32, s32, S7d9e0Obj *);
extern void func_80089d54(S7d9e0Obj *, s32, s32, s32);
extern S7d9e0Tbl D_800b9c18;

void func_8007d9e0(S7d9e0Obj *arg0) {
    S7d9e0Tbl tbl = D_800b9c18;
    s32 flags;
    s32 v;

    switch (arg0->f06) {
    case 0:
        v = tbl.a[arg0->f1ed];
        arg0->f06 = 1;
        arg0->f1e0 = 0;
        arg0->f1e4 = 0;
        arg0->f1e8 = (v << 24) + 0x700;
    case 1:
        func_80089d54(arg0, arg0->f21c, arg0->f220, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        break;
    }
}
