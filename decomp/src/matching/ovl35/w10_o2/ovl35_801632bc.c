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
    u8 pad0[0x19D3C];
    void *unk_19D3C;
} GlobalC76B0;

extern s32 func_80032d14();
extern s32 func_80089d54();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;
extern u16 ovl35_D_801666e4[];

void ovl35_801632bc(void *arg0, s32 arg1, s32 arg2) {
    void *a3;
    s32 v0;
    s32 diff;
    s8 step;
    u8 idx;

    if (*(u8 *)((s8 *)arg0 + 0x2B4) != 0) {
        a3 = D_800c76b0.unk_19D3C;
    } else {
        a3 = &D_800e1130;
    }
    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u16 *)((s8 *)arg0 + 0x66) &= 0xFFF;
        v0 = func_80032d14(
            *(s16 *)((s8 *)arg0 + 0x2A),
            *(s16 *)((s8 *)arg0 + 0x32),
            *(s16 *)((s8 *)a3 + 0x2A),
            *(s16 *)((s8 *)a3 + 0x32)) + 0x800;
        *(s16 *)((s8 *)arg0 + 0x1F4) = (v0 & 0xC00) + ((v0 & 0x200) * 2);
        diff = *(s16 *)((s8 *)arg0 + 0x66) - *(s16 *)((s8 *)arg0 + 0x1F4);
        if (diff < 0) {
            diff = -diff;
        }
        *(s16 *)((s8 *)arg0 + 0x1F6) = diff;
        step = -0x30;
        if (*(s16 *)((s8 *)arg0 + 0x66) < *(s16 *)((s8 *)arg0 + 0x1F4)) {
            step = 0x30;
        }
        *(s8 *)((s8 *)arg0 + 0x206) = step;
        if (*(u16 *)((s8 *)arg0 + 0x1F6) & 0x800) {
            *(s16 *)((s8 *)arg0 + 0x1F6) = 0xFFF - *(u16 *)((s8 *)arg0 + 0x1F6);
            *(s8 *)((s8 *)arg0 + 0x206) = -*(s8 *)((s8 *)arg0 + 0x206);
        }
        *(u8 *)((s8 *)arg0 + 0x207) = 0;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x03000F00;
    }
    *(u16 *)((s8 *)arg0 + 0x66) += *(s8 *)((s8 *)arg0 + 0x206);
    idx = (*(u8 *)((s8 *)arg0 + 0x207))++;
    *(u16 *)((s8 *)arg0 + 0x64) = ovl35_D_801666e4[idx & 7];
    if ((*(s16 *)((s8 *)arg0 + 0x1F6) -= 0x30) <= 0) {
        *(s8 *)((s8 *)arg0 + 0x2C4) = 1;
        *(s8 *)((s8 *)arg0 + 5) = 0xB;
        *(s16 *)((s8 *)arg0 + 6) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BE) = 1;
        *(s16 *)((s8 *)arg0 + 0x66) = *(s16 *)((s8 *)arg0 + 0x1F4);
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
}
