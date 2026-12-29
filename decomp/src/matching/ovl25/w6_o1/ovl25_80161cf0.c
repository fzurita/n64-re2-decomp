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
    u8 pad0[0x19A60];
    s32 f19A60;
    u8 pad1[0x14];
    u16 f19A78;
} GlobalC76B0;

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[0x19F];
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0x6C];
    s32 f218;
} Obj_ovl25_80161cf0;

extern void func_8004db5c(void *);
extern void func_800653d0(void *, void *, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1158;
extern void (*ovl25_D_80163030[])(Obj_ovl25_80161cf0 *, s32, s32);
extern u8 ovl25_D_80163130;

void ovl25_80161cf0(Obj_ovl25_80161cf0 *arg0) {
    s32 pad[2];

    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        if (D_800c76b0.f19A78 != 0 && (arg0->f1AA & 0x10)) {
            D_800c76b0.f19A78--;
        }
        if (ovl25_D_80163130 != 0 && (arg0->f1AA & 0x10)) {
            ovl25_D_80163130--;
        }
        ovl25_D_80163030[arg0->f4](arg0, arg0->f1A4, arg0->f218);
        func_8004db5c(arg0);
    }
}
