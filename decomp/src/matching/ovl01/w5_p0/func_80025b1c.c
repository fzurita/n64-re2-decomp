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
    s32 v[10];
} Elem25b1c;

extern void func_8006cdf0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 D_800c4f70;
extern s32 D_800c4f74;
extern Elem25b1c D_800c4f80[];

void func_80025b1c(s32 arg0) {
    func_8006cdf0(
        D_800c4f80[arg0].v[0],
        D_800c4f80[arg0].v[1],
        D_800c4f80[arg0].v[2],
        D_800c4f80[arg0].v[3],
        D_800c4f80[arg0].v[4],
        D_800c4f80[arg0].v[5],
        D_800c4f80[arg0].v[6],
        D_800c4f80[arg0].v[7],
        D_800c4f80[arg0].v[8],
        D_800c4f80[arg0].v[9],
        D_800c4f70,
        D_800c4f74
    );
}
