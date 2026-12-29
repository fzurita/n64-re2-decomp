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
    s16 x, y, w, h;
} S924bcRect;

typedef struct {
    u8 f00;
    s8 f01;
    u8 pad0[0x1A - 2];
    u8 f1a;
    u8 pad1[0x28 - 0x1B];
    s8 f28;
    s8 f29;
    u8 pad2[0x58 - 0x2A];
    s16 f58;
    s16 f5a;
    u8 pad3[0x358A - 0x5C];
    u8 f358a;
} S924bcBf98;

typedef struct {
    u8 pad[6];
    u16 f06;
} S924bcEntry;

extern void func_800274f8(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_800479c8(s32, void *, u32, s32);
extern void func_8004cd88(s32);
extern void func_8006c070(s32);
extern void func_80077adc(s32, s32);
extern void func_80090e10(void);
extern void func_8009202c(void);
extern void func_80097fd0(void);
extern s32 D_800c52dc;
extern S924bcBf98 D_8012bf98;
extern s32 D_8012f5a0;
extern u16 D_8012f8ec[];
extern S924bcEntry D_80130cb4[];

void func_800924bc(void) {
    S924bcBf98 *p = &D_8012bf98;
    S924bcRect rect;
    u32 idx;

    p->f00 = 1;
    p->f29 = 1;
    p->f01 = 2;
    p->f58 = 0;
    p->f5a = 0;
    p->f28 = 10;
    switch (p->f358a) {
    case 0:
        p->f1a = 5;
        break;
    case 2:
        p->f1a = 5;
        break;
    case 3:
        p->f1a = 16;
        break;
    case 1:
    case 4:
        p->f1a = 3;
        break;
    }
    idx = D_8012f8ec[D_80130cb4[p->f1a].f06];
    func_800479c8((D_800c52dc + 0x44807) & ~7, &D_8012f5a0, idx, 1);
    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    func_80090e10();
    func_800274f8(0x200, -0x1800, 7, 1);
    do {
        func_8004cd88(1);
        func_80097fd0();
        func_8009202c();
    } while (func_8002767c(0) == 0);
    func_80077adc(0x04090000, 0);
    func_8006c070(1);
}
