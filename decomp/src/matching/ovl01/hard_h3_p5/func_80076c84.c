typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
} Global76c84;

typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
} Ch76c84;

typedef struct {
    u16 v[7];
} Entry76c84;

typedef struct {
    u16 f0;
    u16 f1;
    u16 f2;
    u16 f3;
    u16 f4;
    u16 f5;
    u16 f6;
    u16 f7;
    u16 f8;
} Arg75140;

extern s8 func_80075140(Arg75140, u32);
extern u16 func_800752dc(u16, u16, u16);
extern void func_80075608(s32, s32);
extern s16 func_80078ab8(s32);
extern void func_80078b5c(s8);
extern void func_80078c48(s8, s32, s32, s16);
extern void func_800790a4(s8);
extern void func_80079344(s8, s16, s16);
extern s16 func_80079418(s8, s32);

extern u32 D_800c52dc;
extern Global76c84 D_800c76b0;
extern u16 D_80119794[][7];
extern s32 D_80119d84;
extern s32 D_80119e78;
extern u8 *D_80119ea0;
extern s8 D_80119ea8[];
extern Ch76c84 D_80119ee4[];

s32 func_80076c84(void) {
    Arg75140 arg;
    u32 idx;
    u16 *src;
    s8 ch;

    if (!(D_800c76b0.f19A3C & 0x2000)) {
        D_80119e78 = 0;
        if (D_80119ee4[0].f2 >= 0) {
            if (D_80119ee4[0].f0 != 0) {
                if (func_80079418(D_80119ee4[0].f2, 0) != 0) {
                    func_800790a4(D_80119ee4[0].f2);
                }
                D_80119ee4[0].f0 = 0;
            }
            func_80078b5c(D_80119ee4[0].f2);
            D_80119ee4[0].f2 = -1;
        }
        if (D_80119ea8[5] >= 0) {
            func_80075608(1, 1);
            D_80119ea8[5] = -1;
        }
        if (*D_80119ea0 == 0xFF) {
            return -1;
        }
        if (D_80119ee4[1].f2 >= 0) {
            if (D_80119ee4[1].f0 != 0) {
                if (func_80079418(D_80119ee4[1].f2, 0) != 0) {
                    func_800790a4(D_80119ee4[1].f2);
                }
                D_80119ee4[1].f0 = 0;
            }
            func_80078b5c(D_80119ee4[1].f2);
            D_80119ee4[1].f2 = -1;
        }
        if (D_80119ee4[2].f2 >= 0) {
            if (D_80119ee4[2].f0 != 0) {
                if (func_80079418(D_80119ee4[2].f2, 0) != 0) {
                    func_800790a4(D_80119ee4[2].f2);
                }
                D_80119ee4[2].f0 = 0;
            }
            func_80078b5c(D_80119ee4[2].f2);
            D_80119ee4[2].f2 = -1;
        }
        if (D_80119ea8[6] >= 0) {
            func_80075608(2, 1);
            D_80119ea8[6] = -1;
        }
        if (D_80119ea8[7] >= 0) {
            func_80075608(3, 1);
            D_80119ea8[7] = -1;
        }
        idx = *D_80119ea0 & 0x3F;
        src = D_80119794[idx];
        arg.f0 = *src++;
        arg.f1 = *src++;
        arg.f2 = *src++;
        arg.f3 = *src++;
        arg.f4 = 0xFFFF;
        arg.f5 = *src++;
        arg.f6 = *src++;
        arg.f7 = *src++;
        arg.f8 = 0xFFFF;
        D_80119ea8[5] = func_800752dc(arg.f0, 1, 1);
        ch = func_80075140(arg, D_800c52dc + 0x3400);
        D_80119ee4[0].f2 = ch;
        if (ch >= 0) {
            if (D_80119d84 != 0) {
                func_80078c48(D_80119ee4[0].f2, 0, 1, func_80078ab8(idx));
            }
            func_80079344(D_80119ee4[0].f2, D_80119ee4[0].f4, D_80119ee4[0].f4);
        }
        D_80119ee4[0].f0 = 0;
        return 0;
    }
    return 0;
}
