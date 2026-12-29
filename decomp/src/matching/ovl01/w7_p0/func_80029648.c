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
    void (*err)(void *);
    u8 pad4[0x10];
    s32 f14;
    s32 f18;
} Err_29648;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x1C];
    s32 f30;
    u8 pad34[0x18];
    s32 f4C;
} Item_29648;
typedef struct {
    Err_29648 *err;
    u8 pad4[0x1C];
    s32 count;
    u8 pad24[0x8C];
    Item_29648 *items;
} Obj_29648;
void func_80029648(Obj_29648 *arg0) {
    s32 i;
    Item_29648 *p = arg0->items;
    for (i = 0; i < arg0->count; i++, p++) {
        if (p->f30 != 0 && p->f4C == 0) {
            arg0->err->f14 = 0x2C;
            arg0->err->f18 = p->f10;
            arg0->err->err(arg0);
        }
    }
}
