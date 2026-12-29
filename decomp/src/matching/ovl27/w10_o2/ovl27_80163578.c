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

extern s32 func_80033604(void);
extern s32 func_80035b84();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern s32 ovl27_80163b50();
extern s32 ovl27_80163bb8();
extern GlobalC76B0 D_800c76b0;

void ovl27_80163578(void *arg0, s32 arg1, s32 arg2) {
    s32 s0;
    u32 i;

    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x212) = 0x1000;
        *(s32 *)arg0 |= 0x800;
        s0 = func_80033604();
        *(s32 *)((s8 *)arg0 + 0x1E8) = (((s0 & 1) + 5) << 0x18) + ((func_80033604() & 7) << 0x10) + 0x700;
        *(s16 *)((s8 *)arg0 + 0x1F4) = 1;
        *(s16 *)((s8 *)arg0 + 0x66) = 0x800;
        func_80035b84(arg0);
        if (!(D_800c76b0.unk_19A78 & 0x10)) {
            func_80077d18(8, arg0);
        }
        D_800c76b0.unk_19A78 |= 0x10;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    if (--(*(s16 *)((s8 *)arg0 + 0x1F4)) == 0) {
        *(s32 *)arg0 &= ~0x800;
        for (i = 0; i < 3U; i++) {
            ovl27_80163bb8(arg0, i & 0xFF, (*(s16 *)((s8 *)arg0 + 0x212) >= 0x801) ? 4 : 5);
        }
        *(s16 *)((s8 *)arg0 + 0x1F4) = 0xC;
        *(s32 *)arg0 |= 0x800;
    }
    ovl27_80163b50(arg0);
    if ((*(s16 *)((s8 *)arg0 + 0x212) -= 0x20) < 0) {
        *(s16 *)((s8 *)arg0 + 0x212) = 0;
        *(s32 *)((s8 *)arg0 + 4) = 0x07000000;
        *(u16 *)((s8 *)arg0 + 0x1AA) |= 0x4000;
    }
}
