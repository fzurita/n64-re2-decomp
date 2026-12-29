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
    s8 f0;
    u8 pad[0x7B];
} Unk390b8;
extern Unk390b8 D_800ebda8[];
s32 func_800390b8(u16 arg0, s8 arg1) {
    D_800ebda8[arg0].f0 = arg1;
    return 0;
}
