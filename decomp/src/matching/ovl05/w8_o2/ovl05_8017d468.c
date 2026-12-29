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
    u8 pad00[0x18539];
    u8 f18539;
    u8 pad1853A[0x8F54];
    u8 f2148E;
} GState;

typedef struct {
    s8 f0;
    u8 pad[7];
} Item8;

typedef struct {
    u8 pad00[2];
    u8 f02;
} Ovl05Sub;

extern void ovl05_8017d9a0(Ovl05Sub *);
extern GState D_800c76b0;
extern u8 ovl05_D_8017de22;
extern u32 ovl05_D_8017de2c[];
extern Item8 ovl05_D_8017df58[];
extern u8 ovl05_D_8017e5bd;
extern Ovl05Sub ovl05_D_8017e5c4;
extern u8 ovl05_D_8017e5cc;

void ovl05_8017d468(void) {
    s32 i;
    s32 base;
    s32 idx;
    Ovl05Sub *p;

    switch (ovl05_D_8017e5cc) {
    case 0:
        ovl05_D_8017df58[5].f0 = 0x40;
        ovl05_D_8017df58[6].f0 = 0x40;
        ovl05_D_8017df58[7].f0 = 0x40;
        ovl05_D_8017df58[8].f0 = 0x40;
        ovl05_D_8017df58[D_800c76b0.f2148E + 5].f0 = 0x41;
        ovl05_D_8017df58[9].f0 = 0x40;
        ovl05_D_8017df58[10].f0 = 0x40;
        ovl05_D_8017df58[D_800c76b0.f18539 + 9].f0 = 0x41;
        break;
    case 1:
        i = 18;
        base = ovl05_D_8017de22 + 8;
        do {
            i--;
            idx = base + i;
            ovl05_D_8017df58[idx].f0 = 0;
            ovl05_D_8017df58[idx].f0 = (ovl05_D_8017de2c[ovl05_D_8017e5bd] >> i) & 1;
        } while (i != 0);
        break;
    case 2:
        p = &ovl05_D_8017e5c4;
        if (p->f02 == 0) {
            if (D_800c76b0.f18539 != 0) {
                p->f02 = 4;
            } else {
                p->f02 = 0;
            }
        }
        ovl05_8017d9a0(p);
        break;
    }
}
