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
} S96e74Quad;

typedef struct {
    u8 pad0[0xA];
    s16 f0a;
    void *f0c;
    u8 pad1[4];
} S96e74Item;

typedef struct {
    u8 pad[0x4C];
    s16 f4c;
    s16 f4e;
} S96e74Bf98;

extern void func_8004786c(S96e74Item *, s32, s32, s32);
extern void func_800478ac(S96e74Item *, u32, u32);
extern void func_800479bc(S96e74Item *, u32, u32);
extern void func_80047b04(S96e74Item *, s32);
extern u32 D_800c52dc;
extern S96e74Bf98 D_8012bf98;
extern s32 D_8012f530;
extern S96e74Quad D_8013129c[];

void func_80096e74(s32 arg0) {
    S96e74Item *item = (S96e74Item *)(D_800c52dc + 0x3BBF4);
    S96e74Bf98 *bf = &D_8012bf98;
    s32 count = 6;

    if (arg0 != 0) {
        count = 17;
    }
    do {
        count--;
        func_80047b04(item, 0);
        func_8004786c(item, 0x80, 0x80, 0x80);
        func_800478ac(item, D_8013129c[count].a, D_8013129c[count].b);
        func_800479bc(item, D_8013129c[count].c, D_8013129c[count].d);
        item->f0c = &D_8012f530;
        item->f0a = 0;
        item++;
    } while (count != 0);
    bf->f4c = 7;
    bf->f4e = 0x4E;
}
