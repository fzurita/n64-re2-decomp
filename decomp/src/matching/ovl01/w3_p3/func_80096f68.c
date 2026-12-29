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
    u8 pad[0x200];
    s32 unk200;
} S_800df6b0;

typedef struct {
    u8 pad[0x4C];
    s16 unk4C;
    s16 unk4E;
} S_8012bf98;

typedef struct {
    u16 x;
    u16 y;
} Pos16;

extern s32 func_80043620(void);
extern s32 func_80043988(s32, s32, s32, s32);
extern void func_800478b8(s32, u32, u32);
extern s32 D_800c52dc;
extern S_800df6b0 D_800df6b0;
extern S_8012bf98 D_8012bf98;
extern Pos16 D_801312e0[];
void func_80096f68(s32 arg0) {
    s32 temp_s5;
    s32 temp_s4;
    Pos16 *var_s0;
    s32 var_s1;
    s32 var_s2;
    S_800df6b0 *p;
    Pos16 *base;

    func_80043620();
    var_s1 = D_800c52dc + 0x3BBF4;
    temp_s5 = D_8012bf98.unk4C;
    temp_s4 = D_8012bf98.unk4E;
    var_s2 = 6;
    if (arg0 != 0) {
        var_s2 = 0x11;
        D_801312e0[3].y = 0x91;
        D_801312e0[2].y = 0x91;
    } else {
        D_801312e0[3].y = 0x55;
        D_801312e0[2].y = 0x55;
    }
    p = &D_800df6b0;
    base = D_801312e0;
    var_s0 = &base[var_s2];
    do {
        var_s0 -= 1;
        var_s2 -= 1;
        func_800478b8(var_s1, (var_s0->x + temp_s5) & 0xFFFF, (var_s0->y + temp_s4) & 0xFFFF);
        p->unk200 = func_80043988(p->unk200, var_s1, 0, 0);
        var_s1 += 0x14;
    } while (var_s2 != 0);
}
