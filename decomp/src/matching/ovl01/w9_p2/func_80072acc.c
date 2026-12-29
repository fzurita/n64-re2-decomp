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

extern void func_800341dc(void *, u32);

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} Sub_208;

typedef struct {
    u8 pad0[0x208];
    Sub_208 *f208;
} Obj_72acc;

typedef struct {
    u32 f0;
    u8 pad4[0x19D34];
    Obj_72acc *f19D38[16];
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u16 f6;
    u16 f8;
    u16 fA;
    u16 fC;
} Cmd_14;

typedef struct {
    u8 pad0[0x1C];
    Cmd_14 *f1C;
} Arg_72acc;

extern S_800c76b0 D_800c76b0;

s32 func_80072acc(Arg_72acc *arg0) {
    Sub_208 *s0;
    u32 a1, a3, a2;

    switch (arg0->f1C->f1) {
    case 1:
        s0 = D_800c76b0.f19D38[0]->f208;
        break;
    case 2:
        s0 = D_800c76b0.f19D38[1]->f208;
        break;
    case 3:
        s0 = D_800c76b0.f19D38[arg0->f1C->f2 + 2]->f208;
        break;
    }
    a3 = arg0->f1C->f4;
    a1 = arg0->f1C->f3;
    a2 = arg0->f1C->f5;
    if ((a1 | (a3 << 8) | (a2 << 16)) == 0xBFBF10) {
        func_800341dc(s0, D_800c76b0.f0);
    } else {
        func_800341dc(s0, (a1 << 24) | (a3 << 16) | (a2 << 8));
    }
    s0->f4 = arg0->f1C->f6;
    s0->f6 = arg0->f1C->f8;
    s0->f0 = arg0->f1C->fA;
    s0->f2 = arg0->f1C->fC;
    arg0->f1C = (Cmd_14 *)((u8 *)arg0->f1C + 14);
    return 1;
}
