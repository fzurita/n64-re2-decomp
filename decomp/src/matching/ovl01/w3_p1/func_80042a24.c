/* @rodata_f32 0x3f800000=D_800b8874 0xc3960000=D_800b8878 */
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
    u8 pad0[0xF0];
    s32 f0f0;
    u8 padf4[0xD0];
    s32 f1c4;
    s32 f1c8;
    s32 f1cc;
    f32 f1d0;
    s32 f1d4;
    s32 f1d8;
    f32 f1dc;
    s32 f1e0;
    s32 f1e4;
    u8 pad1e8[0x40];
    s32 f228;
} S42a24;

extern f32 func_80009170();
extern s32 func_80042a90();
extern S42a24 D_80131550;

static __inline__ s32 *get_f0f0(S42a24 *p) {
    return &p->f0f0;
}

void func_80042a24(void) {
    S42a24 *p = &D_80131550;
    func_80042a90();
    func_80009170(get_f0f0(p));
    p->f1c4 = 0;
    p->f1c8 = 0;
    p->f1cc = 0;
    p->f1d4 = 0;
    p->f1d8 = 0;
    p->f228 = 0;
    p->f1e4 = 0;
    p->f1e0 = 1;
    p->f1d0 = 1.0f;
    p->f1dc = -300.0f;
}
