typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct { u8 pad[0x21962]; u8 f21962; } S_c76b0;
extern S_c76b0 D_800c76b0;
extern void ovl17_8016703c(void *, u8, u8);
typedef struct {
    u8 pad0[0x60];
    s32 f60;
    u8 pad64[0xCC];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 pad13A;
    s16 f13C;
    u8 pad13E[0x3A];
} Part178;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x1CC];
    Part178 *f234;
    u8 pad238[0x24];
    u8 f25C;
} Work17;
void ovl17_80166248(Work17 *arg0) {
    Part178 *p;
    u32 flags;
    u32 i;
    arg0->f25C |= 1;
    p = &arg0->f234[0x13];
    flags = *(u32 *)p;
    if (D_800c76b0.f21962 & 8) {
        flags |= 0x4A;
    }
    *(u32 *)p = flags;
    p->f130 = arg0->f66 + 0x800;
    p->f132 = -0xF0;
    p->f138 = 0;
    p->f134 = 0;
    p->f136 = 0xF;
    p->f13C = 0;
    p->f60 = 0x2F2F2F;
    ovl17_8016703c(arg0, 0x13, 1);
    for (i = 0; i < 4U; i++) {
        ovl17_8016703c(arg0, 0x13, 2);
    }
}