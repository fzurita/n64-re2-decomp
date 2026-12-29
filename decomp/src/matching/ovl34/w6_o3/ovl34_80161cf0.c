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
    u8 pad[0x19A60];
    s32 f19A60;
} S_800c76b0;

extern void func_8004db5c();
extern void func_8004dcb8();
extern void func_800653d0();
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1158;
extern void (*ovl34_D_801625f0[])(void *, s32, s32);
void ovl34_80161cf0(void *arg0) {
    s32 pad[2];
    u8 temp_v1;

    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (!(D_800c76b0.f19A60 & 0x20000000)) {
        temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x26F)));
        if (temp_v1 & 0x7F) {
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) (temp_v1 - 1);
        }
        ovl34_D_801625f0[(*(u8 *)((s8 *)(arg0) + (4)))](arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))));
        func_8004db5c(arg0);
        func_8004dcb8(arg0, 0x400);
    }
}
