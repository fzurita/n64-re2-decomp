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
    u32 f0;
    u32 f4;
    s32 f8;
    u8 padC[3];
    s8 fF;
} Item53d7c;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    u8 arr1[360];
    u8 arr2[360];
    u8 pad2D4;
    u8 f2D5;
    u8 pad2D6;
    u8 f2D7;
    u8 pad2D8[0x48];
    s16 f320;
    s16 f322;
    u8 pad324[6];
    s16 f32A;
    u8 pad32C[3];
    s8 f32F;
    u8 pad330[0xF];
    s8 f33F;
    Item53d7c items[360];
} Obj53d7c;

extern void func_80043620(void);
extern s32 func_800844e4(u32);
extern Obj53d7c *D_8010d940;

void func_80053d7c(s32 arg0) {
    Obj53d7c *s;
    Item53d7c *cur;
    Item53d7c *it;
    Item53d7c *end;
    u8 *p1;
    u8 *p2;
    u32 x;

    func_80043620();
    s = D_8010d940;
    p1 = s->arr1;
    p2 = s->arr2;
    it = s->items;
    end = &s->items[360];
    cur = s->items;
    do {
        u32 ch, r, t;
        it++;
        x = *p1++ - 0x20;
        ch = (u16)x;
        cur->f4 = 0x8000A;
        r = ch >> 5;
        t = r * 5;
        do { t <<= 9; } while (0);
        x = t | ((ch & 0x1F) * 8);
        cur->f8 = func_800844e4(x & 0xFEF8) + ((*p2++) << 5);
        cur->fF = arg0;
        cur++;
    } while (it < end);
    x = s->f0 * 8 + 16; s->f320 = x;
    s->f322 = s->f1 * 10 + 21;
    s->f2D5 = (s->f2D5 + 1) & 0x1F;
    s->f32A = s->f2D7;
    if (arg0 != 0) {
        s->f32F = s->f2D5 & 0x10;
    } else {
        s->f32F = 0;
    }
    s->f33F = arg0;
}
