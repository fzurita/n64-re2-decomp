typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef int s32;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} S_8011a294;

extern void func_80004cfc(u16, s32, s32, void *);
extern void func_8004cd88(s32);
extern s8 func_800752dc(u16, s32, s32);
extern void func_80075608(s32, s32);
extern s32 D_800b9a2c;
extern s32 D_800c52dc;
extern u16 D_80115f60[];
extern s32 D_80115f88[];
extern u16 D_80115fd8[];
extern s8 D_80119ea8[];
extern s32 D_80119edc;
extern S_8011a294 D_8011a294;

void func_8007608c(u8 arg0) {
    s32 buf;

    func_8004cd88(1);
    if (D_80119ea8[4] >= 0) {
        func_80075608(4, 1);
        D_80119ea8[4] = -1;
    }
    buf = (D_800c52dc + 0x3210) & ~0xF;
    D_80119edc = buf;
    do {
        func_80004cfc(D_80115fd8[arg0], buf, 1, &D_800b9a2c);
        D_80119ea8[4] = func_800752dc(D_80115f60[arg0], 4, 1);
        D_8011a294.f10 = D_80115f88[arg0];
        func_8004cd88(1);
    } while (D_80119ea8[4] == -1);
}
