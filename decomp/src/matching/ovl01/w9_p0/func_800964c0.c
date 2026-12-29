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
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} S964c0Quad;

typedef struct {
    u8 pad0[0xA];
    s16 f0a;
    void *f0c;
    u8 pad1[4];
} S964c0Item;

typedef struct {
    u8 pad0[0xE];
    u8 fE;
    u8 fF;
    u8 pad10[0x10];
    s8 f20;
    s8 f21;
    s8 f22;
    s8 f23;
    u8 pad24[6];
    s8 f2A;
    s8 f2B;
} S964c0Bf98;

extern void func_8004786c(S964c0Item *, s32, s32, s32);
extern void func_800478ac(S964c0Item *, u32, u32);
extern void func_800479bc(S964c0Item *, u32, u32);
extern void func_80047b04(S964c0Item *, s32);
extern u32 D_800c52dc;
extern S964c0Bf98 D_8012bf98;
extern s32 D_8012f584;
extern S964c0Quad D_8013112c[];

void func_800964c0(void) {
    u32 alt = D_800c52dc + 0x3C004;
    u32 base = D_800c52dc + 0x3BB64;
    S964c0Item *item;
    S964c0Bf98 *bf;
    s32 count;

    if (base < alt) {
        base = alt;
    }
    item = (S964c0Item *)(base + 0xA3C);
    bf = &D_8012bf98;
    count = 2;
    do {
        count--;
        func_80047b04(item, 0);
        func_8004786c(item, 0x80, 0x80, 0x80);
        func_800478ac(item, D_8013112c[count].a, D_8013112c[count].b);
        func_800479bc(item, D_8013112c[count].c, D_8013112c[count].d);
        item->f0c = &D_8012f584;
        item->f0a = 0x20;
        item++;
    } while (count != 0);
    bf->f2B = 0;
    bf->f2A = 0x50;
    bf->f21 = 0;
    bf->f20 = 0;
    bf->f23 = 0;
    bf->f22 = 0;
    bf->fF = bf->fE;
}
