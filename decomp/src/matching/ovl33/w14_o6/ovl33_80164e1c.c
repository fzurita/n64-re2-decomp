typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 f0;
    u16 f2;
    s16 f4;
} Table6;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 pad1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1BE];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
        u8 pad1CF0[0x50];
        u8 *f1D40;
    } s18000;
} GameState;

extern s32 func_80032dbc();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80059e00();
extern s32 func_80077d18();
extern s32 func_80089d54();
extern GameState D_800c76b0;
extern s32 D_800e1134;
extern Table6 ovl33_D_80167278[];

void ovl33_80164e1c(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p = *(u8 **)(arg0 + 0x234);
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(arg0 + 0x1E8) = 0;
        *(u8 *)(arg0 + 6) = 1;
        *(u32 *)p |= 1;
        *(u16 *)(arg0 + 0x68) = ovl33_D_80167278[*(u8 *)(arg0 + 0x2B4)].f2;
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x10);
        *(s16 *)(arg0 + 0x64) = 0;
        {
            s32 bit = *(u8 *)(arg0 + 0x2B4) + 4;
            u8 *q = D_800c76b0.s18000.f1D40;
            *(q + 0x2C4) |= 1 << bit;
            func_80077d18(0, arg0, bit, q);
        }
        *(u32 *)arg0 |= 0x100000;
    case 1:
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x10);
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s16 *)(p + 0x124) += 0x40;
        if (*(s16 *)(p + 0x124) >= 0xDF5) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = (ovl33_D_80167278[*(u8 *)(arg0 + 0x2B4)].f0 << 0x18) + 0x1F00;
            *(u16 *)(arg0 + 0x1F6) = 0;
        }
        *(u16 *)(arg0 + 0x68) -= 8;
        break;
    case 2:
        *(s16 *)(p + 0x124) += 0x40;
        if (*(s16 *)(p + 0x124) >= 0x1001) {
            *(u8 *)(arg0 + 6) = 3;
            *(u16 *)(p + 0x124) = 0x1000;
        }
        *(s8 *)(arg0 + 0x207) = 0;
    case 3:
        if (*(u8 *)(arg0 + 0x1E9) >= 0x15) {
            *(s16 *)(arg0 + 0x68) += *(s16 *)(arg0 + 0x1F6);
            *(s16 *)(arg0 + 0x1F6) += 8;
            if (*(s16 *)(arg0 + 0x68) > 0) {
                *(s16 *)(arg0 + 0x68) = 0;
            }
        }
        if ((u32)(*(u8 *)(arg0 + 0x1E9) - 0x1A) < 7U && (*(u16 *)(arg0 + 0x2BC) & 4)) {
            if (D_800c76b0.s18000.f1CEF == 0) {
                func_80059e00(0xF, 1);
                D_800c76b0.s18000.f1CD0 = arg0;
                D_800c76b0.s18000.f1CEF |= 0x80;
                D_800c76b0.s18000.f1CA4 = *(s32 *)(arg0 + 0x224);
                D_800c76b0.s18000.f1CA8 = *(s32 *)(arg0 + 0x228);
                D_800e1134 = 0x05030000;
                func_80077d18(3, arg0, D_800c76b0.s18000.f1CA8);
                *(s8 *)(arg0 + 0x207) = 1;
                func_80052bd0(3, 0);
                func_80052c6c(0xA, 0xFA, 0);
            }
            if ((*(u16 *)(arg0 + 0x2BC) & 4) && D_800c76b0.s18000.f1CEF != 0 && *(s8 *)(arg0 + 0x207) == 0 && D_800c76b0.s18000.f1C72 >= 0) {
                func_80059e00(0xA, 1);
                D_800c76b0.s18000.f1CD0 = arg0;
                D_800c76b0.s18000.f1CEF |= 0x80;
                D_800c76b0.s18000.f1CA4 = *(s32 *)(arg0 + 0x224);
                D_800c76b0.s18000.f1CA8 = *(s32 *)(arg0 + 0x228);
                D_800e1134 = 0x05040000;
                func_80077d18(3, arg0, D_800c76b0.s18000.f1CA8);
                *(s8 *)(arg0 + 0x207) = 1;
                func_80052bd0(3, 0);
                func_80052c6c(0xA, 0xFA, 0);
            }
        }
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        break;
    case 4:
        *(u8 *)(arg0 + 6) = 5;
        *(s32 *)(arg0 + 0x1E8) = 0x3F00;
    case 5:
        func_80089d54(arg0, arg1, arg2, 0x40);
        *(s16 *)(p + 0x124) -= 0x80;
        if (*(s16 *)(p + 0x124) < 0) {
            *(u16 *)(p + 0x124) = 0;
            *(s32 *)(arg0 + 4) = 0x01000000;
            *(D_800c76b0.s18000.f1D40 + 0x2C4) &= ~(1 << (*(u8 *)(arg0 + 0x2B4) + 4));
            *(u32 *)arg0 &= ~0x100000;
        }
        break;
    }
}
