typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Entry07;

typedef struct {
    u32 w[8];
} Chunk32;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x200];
        s32 f200;
    } s18000;
} GameState;

extern void func_800274e4(s32, s32);
extern s32 func_800241e0(s32);
extern void func_8004cd88(s32);
extern u32 ovl07_801713b0(u32);
extern void ovl07_801712bc(u16 **, void *);
extern void ovl07_80171320(u16 **, void *);
extern void ovl07_8017138c(u16 **);
extern void ovl07_801714e0(u32);

extern GameState D_800c76b0;
extern u8 D_800c56f4;
extern u16 *D_8010b6e0;
extern u16 *D_8010b6e4;
extern s32 D_801137d8;
extern s32 D_801137dc;
extern Entry07 ovl07_D_80171ce4[];
extern s32 ovl07_D_80172378;
extern u8 ovl07_D_8017237c[];

void ovl07_80171540(void) {
    u32 total;
    u32 i;
    u16 *src;
    u16 *dst;
    u64 *s;
    u64 *d;
    u32 j;
    u16 *line_ptr;

    ovl07_D_80172378 = -1;
    total = 0;
    func_800274e4(1, 0);
    for (i = 0; i < 9; i++) {
        total += ovl07_D_80171ce4[i].f4;
    }
    i = 0;
    while (1) {
        if (i < total) {
        if (D_800c56f4 == 0) {
            src = D_8010b6e0;
        } else {
            src = D_8010b6e4;
        }
        if (D_800c56f4 == 0) {
            dst = D_8010b6e4;
        } else {
            dst = D_8010b6e0;
        }
        s = (u64 *)(src + D_801137d8);
        d = (u64 *)dst;
        for (j = 0; j < ((u32)(D_801137d8 * (D_801137dc - 1)) >> 2); j += 4) {
            d[j + 0] = s[j + 0];
            d[j + 1] = s[j + 1];
            d[j + 2] = s[j + 2];
            d[j + 3] = s[j + 3];
        }
        line_ptr = dst + (D_801137d8 * D_801137dc - D_801137d8);
        switch (ovl07_801713b0(i)) {
        case 0:
            ovl07_801712bc(&line_ptr, ovl07_D_8017237c);
            break;
        case 1:
            ovl07_80171320(&line_ptr, ovl07_D_8017237c);
            break;
        case 2:
            ovl07_8017138c(&line_ptr);
            break;
        }
        func_8004cd88(1);
        ovl07_801714e0(i);
        i++;
        } else {
            break;
        }
    }
    D_800c76b0.s18000.f200 = func_800241e0(D_800c76b0.s18000.f200);
    func_8004cd88(1);
}
