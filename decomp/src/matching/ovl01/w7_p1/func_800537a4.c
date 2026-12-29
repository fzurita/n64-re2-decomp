typedef unsigned char u8;
typedef short s16;
typedef int s32;

typedef struct {
    u8 pad0[0x18538];
    u8 f18538;
} S_800c76b0;

typedef struct {
    s32 f0;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 fC;
} Line537a4;

typedef struct {
    u8 pad0[0x52A0];
    Line537a4 lines[2][4];
} Work537a4;

extern S_800c76b0 D_800c76b0;
extern Work537a4 *D_8010d940;

void func_800537a4(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    Line537a4 *p = D_8010d940->lines[D_800c76b0.f18538];
    s32 val = -0x100;
    s32 i;

    for (i = 3; i >= 0; i--) {
        p[i].f0 = val;
    }
    p[0].x0 = arg0;
    p[0].x1 = arg2;
    p[1].x0 = arg0;
    p[1].x1 = arg2;
    p[2].x0 = arg0;
    p[2].x1 = arg0;
    p[3].x0 = arg2;
    p[3].x1 = arg2;
    p[0].y0 = arg1;
    p[0].y1 = arg1;
    p[1].y0 = arg3;
    p[1].y1 = arg3;
    p[2].y0 = arg1;
    p[2].y1 = arg3;
    p[3].y0 = arg1;
    p[3].y1 = arg3;
    for (i = 3; i >= 0; i--) {
    }
}
