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
    u8 pad0[0x19A7A];
    u16 f19A7A;
} S_800c76b0;

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[0x22];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    u16 f1E0;
    u8 pad1E2[0x32];
    u32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
    u8 pad264[0xC];
    s16 f270;
} Obj81de8;

extern void func_80032b5c(Obj81de8 *, s32);
extern void func_80032dbc(Obj81de8 *, s32, s32, s32);
extern s32 func_80040bb4(s32);
extern void func_80077f30(s32, s32, Obj81de8 *);
extern void func_80089d54(Obj81de8 *, s32, s32, s32);
extern S_800c76b0 D_800c76b0;

s32 func_80081de8(Obj81de8 *arg0, s32 arg1, s32 arg2) {
    u32 flags;
    s32 dx;
    s32 dz;

    func_80032dbc(arg0, arg0->f260, arg0->f262, (s16)((1 - ((arg0->f1E0 >> 15) * 2)) * arg0->f270));
    func_80032b5c(arg0, 0);
    flags = *arg0->f214;
    if (flags & 0x4000) {
        if (arg0->f5 == 5) {
            func_80077f30(1, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 4;
        } else {
            func_80077f30(0, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 2;
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x200);
    dx = arg0->f28 - arg0->f260;
    dz = arg0->f30 - arg0->f262;
    return func_80040bb4(dx * dx + dz * dz) < 100;
}
