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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S_slot4;

typedef struct {
    u8 pad0[0x21818];
    S_slot4 f21818[11];
    S_slot4 f21844[64];
} S_800c76b0;

typedef struct {
    u8 f0;
    s8 f1;
    u8 pad2[0xA];
    u8 fC;
    u8 padD[0x17];
    u8 f24;
    s8 f25;
} S_8012bf98;

extern void func_800274f8(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_80043620(void);
extern void func_8004cd88(s32);
extern void func_8006c070(s32);
extern void func_8008c25c(s32, s32, s32, u8);
extern void func_8008ca0c(s32, s32, u32, u32);
extern void func_8008d2e4(u32);
extern void func_80093be0(void);
extern void func_80093ddc(void);
extern void func_80095c34(void);
extern void func_800962fc(u8);
extern void func_80096d90(void);
extern void func_800978a4(void);
extern void func_80097c4c(void);
extern u32 D_800c52dc;
extern S_800c76b0 D_800c76b0;
extern S_8012bf98 D_8012bf98;
extern s16 D_8012fb70;
extern u16 D_8012fb72;

#define MAX_BUF() (((D_800c52dc + 0x3BB64U) >= (D_800c52dc + 0x3C004U)) ? (D_800c52dc + 0x3BB64U) : (D_800c52dc + 0x3C004U))

void func_800926a0(void) {
    S_8012bf98 *m = &D_8012bf98;
    S_800c76b0 *g = &D_800c76b0;
    u32 buf;
    s32 id1;
    s32 id2;
    s32 i;

    func_8008d2e4(MAX_BUF() + 0xA64);
    m->f0 = 1;
    m->f1 = 3;
    m->f25 = 0;
    m->f24 = 0;
    func_80093be0();
    id1 = g->f21844[m->f24].f0;
    buf = MAX_BUF();
    {
        u32 off = id1 * 0x4B0 + 0xA64;
        func_8008ca0c(7, id1, buf + off, buf);
    }
    D_8012fb70 = 1;
    D_8012fb72 = 0;
    i = 5;
    do {
        u32 off;
        i--;
        id2 = g->f21844[(m->f24 + i) & 0x3F].f0;
        buf = MAX_BUF();
        off = id2 * 0x4B0 + 0xA64;
        func_8008ca0c(i * 3 + 10, id2, buf + off, buf);
    } while (i != 0);
    func_800274f8(0x200, -0x1800, 7, 1);
    do {
        func_8004cd88(1);
        func_80043620();
        func_80096d90();
        func_800978a4();
        func_80097c4c();
        func_8008c25c(0x10, 0xAF, 2, g->f21818[m->fC].f0);
        func_80093ddc();
        func_80095c34();
        func_800962fc(g->f21818[m->fC].f2);
    } while (func_8002767c(0) == 0);
    func_8006c070(1);
}
