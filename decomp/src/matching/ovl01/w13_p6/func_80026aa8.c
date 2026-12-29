typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct {
    u8 pad00[0x215F8];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
} GlobalC76B0;

typedef struct {
    u8 pad00[0xC8];
    u8 fC8;
} GlobalE9174;

extern u32 D_80000318;
extern u32 D_800c4f60;
extern GlobalC76B0 D_800c76b0;
extern u32 D_800e9108;
extern s32 D_800e910c;
extern s32 D_800e9110;
extern s32 D_800e9114;
extern s32 D_800e9118;
extern s32 D_800e911c;
extern s32 D_800e9120;
extern s32 D_800e9124;
extern s32 D_800e9128;
extern s32 D_800e912c;
extern s32 D_800e9130;
extern GlobalE9174 D_800e9174;
extern u8 D_800e9183;
extern s32 D_800e924c;
extern s32 D_800e9250;
extern u32 D_8010b6e4;
extern u32 D_8010b6e8;
extern u32 D_8010b6ec;
extern u32 D_8010b6f8;
extern u32 D_8010b6fc;
extern u8 D_80112974[2];
extern u32 D_801137d8;
extern u32 D_801137dc;
extern u32 D_801137f0;
extern u32 D_801137f4;
extern u16 **D_8011c3b0[];

void func_8006bccc(u32);
void func_8006bd38(u32);
void func_80084420(void);
void func_80025ba8(s32);
void func_8002607c(u32);
void func_800310b0(u32, s32);
void func_80062cfc(u32);

void func_80026aa8(void) {
    if (D_800e9174.fC8 == 0 || D_800e9174.fC8 == 3) {
        u16 val = D_8011c3b0[D_800c76b0.f215F8][D_800c76b0.f215FA][D_800c76b0.f215FC];
        if (val == 0x1112 || val == 0x14AA) {
            D_800e9174.fC8 = 3;
        } else {
            D_800e9174.fC8 = 0;
        }
        if (D_800e9183 != 0) {
            u8 saved[2];
            func_8006bccc(0);
            func_8006bd38(0);
            saved[0] = D_80112974[0];
            saved[1] = D_80112974[1];
            D_80112974[1] = 0;
            D_80112974[0] = 0;
            func_80084420();
            D_80112974[0] = saved[0];
            D_80112974[1] = saved[1];
        }
    }

    if (D_800e910c != -1) {
        func_80025ba8(D_800e910c);
        D_800e9250 = D_800e910c;
        D_800e910c = -1;
    }

    if (D_800e9108 != 0) {
        if (D_800e9108 == D_800e911c && D_800e9250 == D_800e9124) {
            func_8002607c(D_8010b6e8);
            D_800e924c = D_800e9108;
            D_800e9108 = 0;
        }
        if (D_800e9108 == D_800e9120 && D_800e9250 == D_800e9128) {
            func_8002607c(D_8010b6ec);
            D_800e924c = D_800e9108;
            D_800e9108 = 0;
        }
    }

    if ((D_800e9108 != 0 && D_800e9114 != 0) || D_800e9130 != 0) {
        func_8006bd38(0);
        if (D_800e9130 != 0) {
            u32 sz = D_801137f0 * D_801137f4 * 2;
            D_800e9130 = 0;
            D_8010b6f8 = D_8010b6e8 - sz;
            D_8010b6fc = D_8010b6e4 + sz;
        }
    }

    if (D_800e9108 != 0 && D_800e9114 != 0) {
        switch (D_800e9108) {
        case 0xFDB:
            func_800310b0(D_8010b6e8, 0xFDB);
            D_800e911c = D_800e9108;
            D_800e9124 = D_800e9250;
            func_8002607c(D_8010b6e8);
            if (D_80000318 <= 0x7FFFFF) {
                u64 *p = (u64 *)(D_8010b6e8 + D_801137d8 * (D_801137dc - 50) * 2);
                u32 cnt = (D_801137d8 * 50 * 2) >> 3;
                while (cnt-- != 0) {
                    *p++ = 0x0000000000010001ULL;
                }
            }
            break;

        case 0x1112:
            func_800310b0(D_8010b6e8 - D_801137d8 * D_801137dc * 2, 0x1113);
            func_800310b0(D_8010b6e8, D_800e9108);
            D_800e9110 = 0;
            D_800e9120 = -1;
            D_800e911c = -1;
            {
                u32 sz = D_801137f0 * D_801137f4 * 2;
                D_8010b6f8 = D_8010b6e8 - sz;
                D_8010b6fc = D_8010b6e4 + sz;
                func_8002607c(D_8010b6e8);
            }
            break;

        case 0x14AA:
            func_800310b0(D_8010b6e8 - D_801137d8 * D_801137dc * 2, 0x14AB);
            func_800310b0(D_8010b6e8, D_800e9108);
            D_800e9110 = 0;
            {
                u32 sz = D_801137f0 * D_801137f4 * 2;
                D_8010b6f8 = D_8010b6e8 - sz;
                D_8010b6fc = D_8010b6e4 + sz;
                func_8002607c(D_8010b6e8);
            }
            break;

        default:
            D_8010b6f8 = D_8010b6e4 + D_801137f0 * D_801137f4 * 2;
            D_8010b6fc = D_8010b6e8 - D_801137f0 * D_801137f4 * 2;
            if (D_800e912c == 0) {
                func_800310b0(D_8010b6e8, D_800e9108);
                D_800e911c = D_800e9108;
                D_800e9124 = D_800e9250;
                func_8002607c(D_8010b6e8);
            } else {
                func_800310b0(D_8010b6ec, D_800e9108);
                D_800e9120 = D_800e9108;
                D_800e9128 = D_800e9250;
                func_8002607c(D_8010b6ec);
            }
            if (D_8010b6ec != 0) {
                D_800e912c ^= 1;
            }
            break;
        }
        D_800c4f60 = 1;
        D_800e924c = D_800e9108;
        D_800e9108 = 0;
    }

    if (D_800e9110 != 0 && D_800e9118 != 0) {
        u32 cnt;
        u64 *p;
        func_8006bccc(0);
        cnt = (D_801137f0 * D_801137f4 * 2) >> 3;
        p = (u64 *)D_8010b6f8;
        while (cnt-- != 0) {
            *p++ = 0xFFFDFFFDFFFDFFFDULL;
        }
        func_80062cfc(1);
        D_800e9110 = 0;
    }
}
