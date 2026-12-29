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
    u8 pad[0x28];
    u64 *f28;
    u64 *f2C;
} Task;

extern u32 D_800c4ea0;
extern u32 D_800c4ea4;
extern u32 D_800c56e4;
extern Task *D_800c56ec;
extern Task *D_800c56f0;
extern Task *D_800c763c;
extern Task *D_800c7648;

void func_80025e90(void) {
    D_800c56e4 = D_800c4ea0 + D_800c4ea4;
    D_800c56ec->f28 = (u64 *)D_800c4ea0;
    D_800c56ec->f2C = (u64 *)D_800c56e4;
    D_800c56f0->f28 = (u64 *)D_800c4ea0;
    D_800c56f0->f2C = (u64 *)D_800c56e4;
    D_800c7648->f28 = (u64 *)D_800c4ea0;
    D_800c7648->f2C = (u64 *)D_800c56e4;
    D_800c763c->f28 = (u64 *)D_800c4ea0;
    D_800c763c->f2C = (u64 *)D_800c56e4;
}
