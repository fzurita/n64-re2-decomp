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
} S_de20;

typedef struct {
    u8 f0;
    u8 pad[7];
} S_df58;

extern S_de20 ovl05_D_8017de20[];
extern S_df58 ovl05_D_8017df58[];
extern u8 ovl05_D_8017e5dc[];

void ovl05_8017dc48(s32 arg0, u32 arg1, s32 arg2) {
    u32 tens;

    if (arg1 != 0) {
        if (arg1 >= 100) {
            ovl05_D_8017e5dc[arg0] = 23;
            ovl05_D_8017e5dc[arg0 + 1] = 23;
            ovl05_D_8017e5dc[arg0 + 2] = 24;
        } else {
            tens = arg1 / 10;
            if (tens != 0) {
                ovl05_D_8017e5dc[arg0 + 1] = tens + 23;
            } else {
                ovl05_D_8017e5dc[arg0 + 1] = 55;
            }
            ovl05_D_8017e5dc[arg0] = arg1 % 10 + 23;
            ovl05_D_8017e5dc[arg0 + 2] = 55;
        }
        if (arg0 != 0) {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 6].f0 = 0;
        } else {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 5].f0 = 0;
        }
    } else {
        ovl05_D_8017e5dc[arg0] = 0xFF;
        ovl05_D_8017e5dc[arg0 + 1] = 0xFF;
        ovl05_D_8017e5dc[arg0 + 2] = 0xFF;
        if (arg0 != 0) {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 6].f0 = 1;
        } else {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 5].f0 = 1;
        }
    }
}
