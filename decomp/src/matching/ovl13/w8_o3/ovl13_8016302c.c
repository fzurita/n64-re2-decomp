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
    u8 pad0[0x19C72];
    s16 f_19C72;
    u8 pad1[0x19CDE - 0x19C74];
    s16 f_19CDE;
} GlobalC76B0;

extern void ovl13_80165c68();
extern s32 ovl13_80165c74();
extern s32 ovl13_80165da8();
extern s32 ovl13_80165f80();
extern s32 ovl13_80165ff0();
extern GlobalC76B0 D_800c76b0;

void ovl13_8016302c(void *arg0) {
    if (D_800c76b0.f_19CDE - 0x708 < *(s32 *)((u8 *)arg0 + 0x2C)) {
        ovl13_80165c68(arg0, 4);
    }
    if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == -1) {
        ovl13_80165c68(arg0, 4);
    }
    ovl13_80165c74(arg0);
    if (D_800c76b0.f_19C72 < 0 && *(s8 *)((u8 *)arg0 + 0x2BD) <= 0) {
        ovl13_80165ff0(arg0);
    } else {
        ovl13_80165da8(arg0);
        ovl13_80165f80(arg0);
    }
}
