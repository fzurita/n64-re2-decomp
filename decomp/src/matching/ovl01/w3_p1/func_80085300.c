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
    u32 f4;
    s32 f8;
    s32 fc;
} S85300Item;

typedef struct {
    s32 f00;
    u32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    u32 f14[4];
    S85300Item items[128];
} S85300;

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern S85300 D_80124858;

static __inline__ S85300Item *get_item(S85300 *base, u32 idx) {
    return &base->items[idx];
}

void func_80085300(s32 arg0) {
    u32 idx;
    S85300 *base;
    S85300Item *item;
    s32 sr;

    idx = arg0 & 0x7F;
    base = &D_80124858;
    item = get_item(base, idx);
    if (item->f0 == arg0) {
        base->f14[idx >> 5] &= ~(1 << (item->f0 & 0x1F));
        sr = os_disable_interrupts();
        item->f4 = base->f04;
        base->f04 = idx;
        base->f10 -= 1;
        os_enable_interrupts(sr);
    }
}
