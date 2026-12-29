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
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
} Ent8522c;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    u32 bits[4];
    Ent8522c ents[16];
} S80124858;

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern S80124858 D_80124858;

s32 func_8008522c(s32 arg0, s32 arg1) {
    s32 mask = os_disable_interrupts();
    s32 idx = D_80124858.f04;

    if (idx >= 0) {
        D_80124858.f04 = D_80124858.ents[idx].f04;
    }
    os_enable_interrupts(mask);
    D_80124858.bits[idx >> 5] |= 1 << (idx & 0x1F);
    D_80124858.ents[idx].f04 = arg0;
    D_80124858.ents[idx].f0c = arg1;
    D_80124858.ents[idx].f08 = 0;
    D_80124858.ents[idx].f00 = idx | (D_80124858.f00++ << 8);
    D_80124858.f10++;
    return D_80124858.ents[idx].f00;
}
