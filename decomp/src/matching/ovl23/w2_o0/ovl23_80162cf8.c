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
    u8 pad[4];
    s32 unk4;
    u8 pad2[0x248];
    s32 unk250;
} Global1130;

extern s32 func_80033144();
extern Global1130 D_800e1130;
void ovl23_80162cf8(s32 arg0) {
    Global1130 *p = &D_800e1130;
    p->unk250 = arg0;
    p->unk4 = 0x02000000;
    ((u8 *)p)[5] += func_80033144(arg0, p);
}
