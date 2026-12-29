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
    u8 pad4[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x3C];
    void *f64;
    u8 pad68[0xB6];
    s16 f11E;
    u8 pad120[0xC];
    void *f12C;
    u8 pad130[0x48];
} Elem5a804;

typedef struct {
    u8 pad0[0x1028];
    u8 f1028[0x38];
    u8 f1060[0xD00];
    Elem5a804 elems[2];
} Sub5a804;

typedef struct {
    u8 pad[0x234];
    Sub5a804 *f234;
} Arg5a804;

void func_8005a804(Arg5a804 *arg0) {
    Sub5a804 *sub = arg0->f234;
    Elem5a804 *e = &sub->elems[0];

    e->f0 = 1;
    e->f64 = sub->f1060;
    e->f12C = sub->f1028;
    e->f24 = 0;
    e->f1C = 0x40;
    e->f20 = 0x3C0;
    e->f11E = 0xFF;

    e = &sub->elems[1];
    e->f0 = 0;
    e->f1C = 0x87;
    e->f64 = sub->f1060;
    e->f12C = sub->f1028;
    e->f20 = 0x1C3;
    e->f24 = 0;
}
