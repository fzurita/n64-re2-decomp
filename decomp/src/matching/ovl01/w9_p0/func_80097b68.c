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
} S97b68Quad;

typedef struct {
    u8 pad0[0xA];
    s16 f0a;
    void *f0c;
    u8 pad1[4];
} S97b68Item;

extern void func_8004786c(S97b68Item *, s32, s32, s32);
extern void func_800478ac(S97b68Item *, u32, u32);
extern void func_800479bc(S97b68Item *, u32, u32);
extern void func_80047b04(S97b68Item *, s32);
extern u32 D_800c52dc;
extern s32 D_8012f530;
extern S97b68Quad D_801313e4[];

void func_80097b68(void) {
    u32 alt = D_800c52dc + 0x3C004;
    u32 base = D_800c52dc + 0x3BB64;
    S97b68Item *item;
    s32 count;

    if (base < alt) {
        base = alt;
    }
    item = (S97b68Item *)(base + 0x640);
    count = 7;
    do {
        count--;
        func_80047b04(item, 0);
        func_8004786c(item, 0x80, 0x80, 0x80);
        func_800478ac(item, D_801313e4[count].a, D_801313e4[count].b);
        func_800479bc(item, D_801313e4[count].c, D_801313e4[count].d);
        item->f0c = &D_8012f530;
        item->f0a = 0;
        item++;
    } while (count != 0);
}
