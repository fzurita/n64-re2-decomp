typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct { s32 f0, f4, f8, fc, f10, f14; } S_a060;
typedef struct { s32 f0; S_a060 *f4; } S_a040;
extern void func_800879a0(S_a040 *);
extern u8 D_8012a034[];
extern S_a040 D_8012a040[];
extern S_a060 D_8012a060[];
void func_80088254(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (D_8012a034[arg0] == 2) {
        D_8012a060[arg0].f0 = arg0;
        D_8012a060[arg0].f14 = 0;
        D_8012a060[arg0].f4 = arg1;
        D_8012a060[arg0].f8 = arg2;
        D_8012a060[arg0].fc = arg3;
        D_8012a060[arg0].f10 = arg4;
        D_8012a040[arg0].f0 = 3;
        D_8012a040[arg0].f4 = &D_8012a060[arg0];
        func_800879a0(&D_8012a040[arg0]);
    }
}
