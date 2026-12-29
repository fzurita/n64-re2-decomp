typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct { s32 f0; void *f4; s32 f8; } S_a0c0;
typedef struct { s32 f0; S_a0c0 *f4; } S_a040;
extern void func_800879a0(S_a040 *);
extern s32 D_8012a03c;
extern S_a040 D_8012a040[];
extern S_a0c0 D_8012a0c0[];
void func_800882d4(s32 arg0) {
    D_8012a0c0[arg0].f4 = &D_8012a03c;
    D_8012a0c0[arg0].f0 = arg0;
    D_8012a0c0[arg0].f8 = 0;
    D_8012a040[arg0].f0 = 2;
    D_8012a040[arg0].f4 = &D_8012a0c0[arg0];
    func_800879a0(&D_8012a040[arg0]);
}
