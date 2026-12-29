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
typedef struct { s16 x, y, z, pad; } SVECTOR;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x88];
    u8 *f234;
    u8 pad238[0x18];
    void *f250;
} Obj_ovl31_8016b8d4;
extern void func_800349d0(void *, s32, u16 *);
extern void func_80040e58(SVECTOR *, void *);
extern s32 D_800e1130;
extern s32 ovl31_D_8016c57c[];

void ovl31_8016b8d4(Obj_ovl31_8016b8d4 *arg0) {
    SVECTOR vec;
    u16 ang;
    s32 v;
    s32 i;
    s32 sum;
    u8 *base;

    arg0->f250 = &D_800e1130;
    func_800349d0(arg0, arg0->f66, &ang);
    v = ang & 0xFFF;
    ang = v;
    if (v >= 0x801) {
        ang = v - 0xFFF;
    }
    i = 0;
    sum = 0;
    if (arg0->f1AA & 1) {
        s32 *p1 = ovl31_D_8016c57c;
        u8 *p0 = *(u8 **)(arg0->f234 + 0xFD0);
        do {
            sum += ((*p1 << 4) * *(s16 *)(p0 + 0xC)) >> 16;
            p1++;
            i++;
            p0 += 4;
        } while (i < 4);
        if (sum < -0x2C8) {
            sum = -0x2C8;
        }
        if (sum > 0) {
            sum = 0;
        }
    }
    base = arg0->f234;
    i = (s32)(base + 0x2630);
    vec.x = *(u16 *)(i + 0x58);
    vec.y = *(u16 *)(i + 0x5A) + ang;
    vec.z = *(u16 *)(i + 0x5C) + sum;
    func_80040e58(&vec, base + 0x2638);
}
