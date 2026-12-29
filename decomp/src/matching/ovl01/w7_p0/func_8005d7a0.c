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

extern void func_80033680(void *, s32, s32);
typedef struct {
    u8 pad0[0x18264];
    s32 f18264;
    u8 pad1[0x17F4];
    u32 f19A5C;
} S_800c76b0;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7;
    u8 f8;
    u8 pad9[0x1A1];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[8];
    u8 f1EA;
    u8 pad1EB[0x31];
    s32 f21C;
    s32 f220;
} Obj_5d7a0;
extern S_800c76b0 D_800c76b0;
extern u8 D_80110e24[][3];
extern void (*D_80110fd8[])(Obj_5d7a0 *, s32, s32, s32);
void func_8005d7a0(Obj_5d7a0 *arg0) {
    D_800c76b0.f19A5C |= 0xC0;
    D_80110fd8[(arg0->f1AA & 0xFFF) - 1](arg0, arg0->f21C, arg0->f220, D_800c76b0.f18264);
    if (arg0->f1E0 == 0 && (arg0->f6 != 0 || arg0->f1EA == 0)) {
        func_80033680(arg0, 0, D_80110e24[(arg0->f1AA & 0xFFF) - 1][arg0->f8 & 1] >> 7);
    }
}
