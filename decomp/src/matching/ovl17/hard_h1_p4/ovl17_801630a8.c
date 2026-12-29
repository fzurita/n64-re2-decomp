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
    u8 pad0[0x19A78];
    u16 unk_19A78;
} GlobalC76B0;

extern s32 func_80040bb4();
extern s32 func_800667d4();
extern s32 ovl17_80162454();
extern s32 ovl17_80166b94();
extern s32 ovl17_80166d58();
extern s32 ovl17_80166e18();
extern GlobalC76B0 D_800c76b0;

void ovl17_801630a8(void *arg0) {
    void *s1;
    s32 s2;
    s32 dx;
    s32 dz;
    s32 ok;

    ovl17_80162454(arg0);
    s1 = *(void **)((s8 *)arg0 + 0x2DC);
    s2 = 0x270F;
    if (s1 != NULL && *(u8 *)((s8 *)s1 + 4) != 7) {
        dx = *(s32 *)((s8 *)arg0 + 0x28) - *(s32 *)((s8 *)s1 + 0x28);
        dz = *(s32 *)((s8 *)arg0 + 0x30) - *(s32 *)((s8 *)s1 + 0x30);
        s2 = func_80040bb4(dx * dx + dz * dz);
        if (*(u8 *)((s8 *)s1 + 0x2BE) < 2U) {
            s2 = 0x270F;
        }
    }
    if (func_800667d4((s8 *)arg0 + 0x28, 0x320, 1 << *(u8 *)((s8 *)arg0 + 0x1A2), 0x200) == 0 &&
        func_800667d4((s8 *)arg0 + 0x28, 0x320, 1 << *(u8 *)((s8 *)arg0 + 0x1A2), 0x400) != 0) {
        if (s2 < 0x9C4) {
            *(s8 *)((s8 *)arg0 + 5) = (s1 != NULL) ? 0xB : 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
        } else if (*(u8 *)((s8 *)arg0 + 0x2CE) == 0 && !(D_800c76b0.unk_19A78 & 0x20)) {
            *(u8 *)((s8 *)arg0 + 0x2CC) = ovl17_80166b94(arg0);
            if (*(u8 *)((s8 *)arg0 + 0x2CC) != 0) {
                { u32 z = (u32)arg0; if ((z << 1) & 1U) { *(u8 *)((s8 *)arg0 + 0x2CC) = 0; } }
                ok = 0;
                *(u8 *)((s8 *)arg0 + 0x2CC) -= 1;
                if (ovl17_80166d58(arg0, 0x400) == 0) {
                    ok = ovl17_80166d58(arg0, -0x400) == 0;
                }
                if (ok != 0 && ovl17_80166e18(arg0, *(s32 *)((s8 *)arg0 + 0x2C4), *(u8 *)((s8 *)arg0 + 0x2CC)) != 0) {
                    *(s8 *)((s8 *)arg0 + 5) = 0xA;
                    *(s16 *)((s8 *)arg0 + 6) = 0;
                    *(s8 *)((s8 *)arg0 + 0x2D2) = 1;
                    D_800c76b0.unk_19A78 |= 0x20;
                }
            }
        } else {
            *(s8 *)((s8 *)arg0 + 5) = 4;
            *(s16 *)((s8 *)arg0 + 6) = 0;
        }
    }
}
