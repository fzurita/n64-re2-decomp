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
    u32 f0;
    u32 f4;
    u64 *f8;
    u32 fC;
    u64 *f10;
    u32 f14;
    u64 *f18;
    u32 f1C;
    u64 *f20;
    u32 f24;
    u64 *f28;
    u64 *f2C;
    u64 *f30;
    u32 f34;
    u64 *f38;
    u32 f3C;
} Task;

extern u8 D_80018a80[];
extern u8 D_80018b50[];
extern u64 D_8001b740[];
extern u64 D_800bb680[];
extern u64 *D_800c4ea0;
extern u64 *D_800c56e4;
extern u64 D_800c6378[];
extern Task *D_800c7648;

void func_80025574(Task *arg0) {
    D_800c7648 = arg0;
    arg0->f0 = 1;
    arg0->f8 = (u64 *)D_80018a80;
    arg0->fC = (u32)(D_80018b50 - D_80018a80);
    arg0->f14 = 0x1000;
    arg0->f1C = 0x800;
    arg0->f10 = D_8001b740;
    arg0->f18 = D_800bb680;
    arg0->f20 = NULL;
    arg0->f24 = 0;
    arg0->f28 = D_800c4ea0;
    arg0->f2C = D_800c56e4;
    arg0->f30 = D_800c6378;
    arg0->f38 = NULL;
    arg0->f3C = 0;
}
