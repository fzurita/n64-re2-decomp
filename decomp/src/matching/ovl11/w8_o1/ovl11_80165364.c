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
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad1;
    s32 f19AB0;
    u8 pad2[0x19C22 - 0x19AB4];
    u8 f19C22;
    u8 pad3[0x19CEF - 0x19C23];
    u8 f19CEF;
} S_c76b0;

extern s32 func_80032e74();
extern S_c76b0 D_800c76b0;

void ovl11_80165364(void *arg0) {
    u32 temp_s2;

    temp_s2 = *(u32 *)((s8 *)arg0 + 0x28C);
    func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400);
    if (((s16)func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x200) == 0)
        && (temp_s2 < 0x514U)
        && !(D_800c76b0.f19CEF & 0x80)
        && (*(u16 *)((s8 *)arg0 + 0x1F0) & 0x800)
        && (*(u8 *)((s8 *)arg0 + 0x1A2) == D_800c76b0.f19C22)) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        D_800c76b0.f19CEF |= 0x80;
    }
}
