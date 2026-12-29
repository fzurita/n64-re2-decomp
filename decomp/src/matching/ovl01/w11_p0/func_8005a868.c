typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 f00;
    u8 pad04[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    u8 f38[0x2C];
    void *f64;
    u8 pad68[0xC4];
    void *f12C;
    u8 f130;
    u8 pad131[0x47];
    s32 f178;
    u8 pad17C[0x18];
    s32 f194;
    s32 f198;
    s32 f19C;
    u8 pad1A0[0x3C];
    void *f1DC;
    u8 pad1E0[0xC4];
    void *f2A4;
    u8 pad2A8[0x48];
} Elem2F0;

typedef struct {
    u8 pad0[0x1028];
    u8 f1028[0x38];
    u8 f1060[0xD00];
    Elem2F0 elems[6];
} Base5a868;

typedef struct {
    u8 pad0[0x234];
    Base5a868 *f234;
} Arg5a868;

void func_8005a868(Arg5a868 *arg0) {
    Base5a868 *b = arg0->f234;
    Elem2F0 *e;
    void *p1060 = b->f1060;
    void *p1028 = b->f1028;

    e = &b->elems[0];
    e->f00 = 0;
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = 0;
    e->f130 = 0xFF;
    e->f178 = 0;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;

    e = &b->elems[1];
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = -200;
    e->f130 = 0xFF;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;

    e = &b->elems[2];
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = 200;
    e->f130 = 0xFF;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;

    e = &b->elems[3];
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = 0;
    e->f130 = 0xFF;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;

    e = &b->elems[4];
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = -200;
    e->f130 = 0xFF;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;

    e = &b->elems[5];
    e->f64 = p1060;
    e->f12C = p1028;
    e->f1C = 200;
    e->f20 = 912;
    e->f24 = 200;
    e->f130 = 0xFF;
    e->f1DC = e->f38;
    e->f2A4 = e;
    e->f194 = 0;
    e->f198 = 443;
    e->f19C = 0;
}
