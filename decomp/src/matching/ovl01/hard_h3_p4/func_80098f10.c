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
    u8 raw[0xAA0];
} S_AA0;

typedef struct {
    u8 pad0[0x11];
    s8 f11;
    s8 f12;
    u8 pad13[0x1B];
    s16 f2E;
    u8 pad30[0x1E];
    u16 f4E;
    u8 pad50[0x18];
    S_AA0 arr[4];
} S_bf98;

typedef struct {
    u8 pad0[0xB4];
    s32 fB4;
    u8 padB8[0x58];
} S_c110;

typedef struct {
    u8 pad0[0xA8];
    s16 fA8;
    s16 fAA;
} S_1550;

typedef struct {
    s32 f0;
    s32 f4;
} S_1498;

typedef struct {
    u8 pad0[0x21944];
    u8 f21944[32];
    u8 pad21964[7];
    u8 f2196b;
} S_c76b0;

extern void func_800428e0(s32);
extern void func_80042ad8(void);
extern void func_80042af4(s32);
extern void func_800828ac(S_1498 *, void *);
extern void func_800990d4(void *, s32, s32);

extern S_c76b0 D_800c76b0;
extern S_bf98 D_8012bf98;
extern S_c110 D_8012c110[];
extern s32 D_8012f930;
extern s32 D_8012f934;
extern S_1498 D_80131498;
extern s32 D_801314a4;
extern S_1550 D_80131550;

void func_80098f10(void) {
    s32 i = 4;
    u32 j;

    D_80131550.fA8 = 0x1C8;
    D_80131550.fAA = (D_8012bf98.f4E + 0x46) * 4;
    func_800428e0(0xCF);
    func_800828ac(&D_80131498, &D_801314a4);
    D_80131498.f4 = 0x21C - D_8012bf98.f2E;

    do {
        i--;
        func_80042af4((((u32)&D_8012bf98.f2E << 1) & 1U));
        func_800990d4(&D_8012bf98.arr[i], 0, i);
        j = 16; if (i != 3) { j = 8; }
        do {
            S_c110 *item;
            j--;
            item = &D_8012c110[i * 10 + j];
            if (i == D_8012bf98.f11 && (s32)j == D_8012bf98.f12) {
                item->fB4 = D_8012f930;
            } else {
                item->fB4 = D_8012f934;
            }
            if (i != 3) {
                if (D_800c76b0.f21944[i * 8 + j] != 0xFF) {
                    func_800990d4(item, 1, j);
                }
            } else {
                if (D_800c76b0.f2196b != 0xFF && j < D_800c76b0.f2196b) {
                    func_800990d4(item, 2, j);
                }
            }
        } while (j != 0);
        func_80042ad8();
    } while (i != 0);
}
