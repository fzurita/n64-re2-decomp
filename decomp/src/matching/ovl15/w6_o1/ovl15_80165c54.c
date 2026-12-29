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
    u8 pad[0x21962];
    u8 f21962;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x66];
    u16 f66;
} Obj_ovl15_80165c54;

typedef struct {
    s32 f0;
    u8 pad4[0x5C];
    s32 f60;
    u8 pad64[0xCC];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    u16 f138;
    s16 pad13A;
    s16 f13C;
} Elem178;

extern GlobalC76B0 D_800c76b0;

void ovl15_80165c54(Obj_ovl15_80165c54 *arg0, Elem178 *arg1) {
    s32 flags = arg1->f0;
    u16 rot;

    if (D_800c76b0.f21962 & 8) {
        flags |= 0x4A;
    }
    arg1->f0 = flags;
    rot = arg0->f66;
    arg1->f138 = 0x8000;
    arg1->f134 = 0;
    arg1->f132 = -10;
    arg1->f136 = 0;
    arg1->f13C = 0;
    arg1->f60 = 0x202038;
    arg1->f130 = rot + 0x800;
}
