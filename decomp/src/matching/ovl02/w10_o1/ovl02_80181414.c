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
    u8 pad0[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u8 padA[0x108];
} S_80134510;

extern volatile s32 D_801344b0;
extern S_80134510 D_80134510[];

void ovl02_80181414(u32 *arg0) {
    u32 x, y;
    s32 w = (D_80134510[D_801344b0].f8 - D_80134510[D_801344b0].f4) >> 1;

    y = 0;
    while (1) {
        if (y >= D_80134510[D_801344b0].f6) {
            break;
        }
        for (x = 0; x < (u32)w; x++) {
            arg0[x] = 0;
            arg0[x + w + D_80134510[D_801344b0].f4] = 0;
        }
        y++;
        arg0 += D_80134510[D_801344b0].f8;
    }
}
