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
typedef struct { u8 pad0[0x19A5C]; s32 f19A5C; u8 pad1[0x2DC]; void *f19D3C; } GlobalC76B0;
typedef struct { u8 pad0[0x28C]; s32 f28C; s32 f290; u8 pad1[0x20]; s8 f2B4; } Obj;
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;
void *ovl26_80166644(Obj *arg0) {
    void *ret = &D_800e1130;
    s32 masked;
    s32 v28C = arg0->f28C;
    s32 v290 = arg0->f290;
    arg0->f2B4 = 0;
    masked = v290 & 0x3FFFFFFF;
    if ((D_800c76b0.f19A5C & 0x10000000) && (v28C >= 0x1771 || masked >= 0x1771) &&
        ((v290 & 0xC0000000) == 0x40000000) && (masked < v28C)) {
        ret = D_800c76b0.f19D3C;
        arg0->f2B4 = 1;
    }
    return ret;
}