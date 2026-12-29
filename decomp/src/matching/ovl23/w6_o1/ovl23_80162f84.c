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
    u8 pad13E[0x3A];
} Elem178;

typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x1CC];
    Elem178 *f234;
} Obj_ovl23_80162f84;

void ovl23_80162f84(Obj_ovl23_80162f84 *arg0, s32 arg1) {
    Elem178 *p = &arg0->f234[arg1];
    u16 rot;

    p->f0 |= 0x4A;
    rot = arg0->f66;
    p->f138 = 0x8000;
    p->f134 = 0;
    p->f132 = -10;
    p->f136 = 0;
    p->f13C = 0;
    p->f60 = 0x202038;
    p->f130 = rot + 0x800;
}
