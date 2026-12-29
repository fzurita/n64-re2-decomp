typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 x;
    s16 z;
} Point2S;

typedef struct {
    s16 a, b, c, d;
} Box4S;

typedef struct {
    u8 pad0[0x215FA];
    s16 f215FA;
} GlobalC76B0;

extern s32 func_80032b10();
extern void func_80032b5c();
extern void func_80032dbc();
extern void func_80032ef4();
extern s32 func_80032f64();
extern void func_800334c8();
extern u32 func_80040bb4();
extern s32 func_80089d54();
extern GlobalC76B0 D_800c76b0;
extern s16 ovl28_D_80168ef0[][2];
extern s16 ovl28_D_80168ef8[][2];
extern Box4S ovl28_D_80168f04[];
extern Box4S ovl28_D_80168f14[];
extern u16 ovl28_D_80168fd8[];
extern u16 ovl28_D_80168fdc[];

void ovl28_8016435c(u8 *arg0, s32 arg1, s32 arg2) {
    s32 i;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x0E001F00;
        *(u8 *)(arg0 + 6) = 1;
        if (D_800c76b0.f215FA != 3) {
            u32 best;
            i = 2;
            best = 0x7FFFFFFF;
            do {
                s32 dx;
                s32 dz;
                u32 d;
                i--;
                dx = *(s32 *)(arg0 + 0x28) - ovl28_D_80168ef0[i | (((u32)i << 1) & 1U)][0];
                dz = *(s32 *)(arg0 + 0x30) - ovl28_D_80168ef0[i | (((u32)i << 1) & 1U)][1];
                d = func_80040bb4(dx * dx + dz * dz);
                if (d < best) {
                    best = d;
                    *(s8 *)(arg0 + 0x2B7) = i;
                }
            } while (i != 0);
        } else {
            u32 best;
            i = 5;
            best = 0x7FFFFFFF;
            do {
                s32 dx;
                s32 dz;
                u32 d;
                i--;
                dx = *(s32 *)(arg0 + 0x28) - ovl28_D_80168ef8[i | (((u32)i << 1) & 1U)][0];
                dz = *(s32 *)(arg0 + 0x30) - ovl28_D_80168ef8[i | (((u32)i << 1) & 1U)][1];
                d = func_80040bb4(dx * dx + dz * dz);
                if (d < best) {
                    best = d;
                    *(s8 *)(arg0 + 0x2B7) = i;
                }
            } while (i != 0);
        }
        *(u16 *)(arg0 + 0x2B8) |= 8;
    case 1:
        if (D_800c76b0.f215FA != 3) {
            i = 2;
            do {
                if (func_80032b10(arg0 + 0x28, &ovl28_D_80168f04[i]) != 0) {
                    *(u8 *)(arg0 + 6) = 2;
                    *(u16 *)(arg0 + 0x1F6) = ovl28_D_80168fd8[i - 1];
                }
            } while (--i != 0);
        } else {
            i = 5;
            do {
                if (func_80032b10(arg0 + 0x28, &ovl28_D_80168f14[i]) != 0) {
                    *(u8 *)(arg0 + 6) = 2;
                    *(u16 *)(arg0 + 0x1F6) = ovl28_D_80168fdc[i - 1];
                }
            } while (--i != 0);
        }
        func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x10);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        *(s16 *)(arg0 + 0x1F2) = 0;
        break;
    case 2:
        func_80032ef4(arg0, *(s16 *)(arg0 + 0x1F6), 0x20);
        if (D_800c76b0.f215FA == 3) {
            if (func_80032f64(arg0, *(s16 *)(arg0 + 0x1F6), 0x10) == 0 && (*(s32 *)(arg0 + 0x1AC) & 1)) {
                *(u8 *)(arg0 + 6) = 3;
                *(s32 *)arg0 |= 8;
            }
        } else {
            if (func_80032f64(arg0, *(s16 *)(arg0 + 0x1F6), 0x10) == 0 && (*(s32 *)(arg0 + 0x1AC) & 1) && *(s32 *)(arg0 + 0x28) >= -0x2133) {
                *(u8 *)(arg0 + 6) = 3;
                *(s32 *)arg0 |= 8;
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        *(s16 *)(arg0 + 0x1F2) = 0;
        break;
    case 3:
        *(s32 *)(arg0 + 0x1E8) = 0x10001F00;
        *(u8 *)(arg0 + 6) = 4;
        *(s16 *)(arg0 + 0x1F2) = -1;
    case 4:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(u8 *)(arg0 + 6) = 5;
        }
        func_80032b5c(arg0, 0);
        break;
    case 5:
        break;
    }
}
