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
    u8 pad[0x21270];
    s16 f21270;
} Unk2607c;
extern s32 D_800c4ec8;
extern s32 D_800c4f18;
extern s32 D_800c56e8;
extern Unk2607c D_800c76b0;
extern s32 D_8010b6f8;
extern s32 D_801137d8;
void func_8002607c(s32 arg0) {
    D_800c56e8 = arg0;
    D_800c4ec8 = arg0 - D_800c76b0.f21270 * (D_801137d8 << 1);
    D_800c4f18 = D_8010b6f8;
}
