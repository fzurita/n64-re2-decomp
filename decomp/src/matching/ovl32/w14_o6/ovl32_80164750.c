typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x32];
        u16 f1AE6;
        u8 pad1AE8[0x1CC];
        u8 *f1CB4;
    } s18000;
} GameState;

extern s32 func_80032d14(s32, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 func_80037780();
extern void func_80040e58(void *, void *);
extern s32 func_8004276c();
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80052d10();
extern s32 func_80077d18();
extern u32 func_800844e4(u32);
extern s32 func_80089d54();
extern void ovl32_801623b0(void *, s32, s32);
extern s32 ovl32_80163974();
extern s32 ovl32_80163bbc();
extern void ovl32_80163ddc(void *);
extern s32 ovl32_80163e98();
extern void ovl32_8016464c(void *, s32, s32);
extern void ovl32_801667c0(s32, s32);
extern void ovl32_8016698c(s32, s32, s32);
extern GameState D_800c76b0;
extern s32 D_800e9028;
extern SVECTOR ovl32_D_8016700c[];

void ovl32_80164750(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    SVECTOR sp18;
    MATRIX sp20;
    u8 sp40[8];
    u8 *p;
    s32 cnt;
    s32 tmp;
    s32 i;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        s32 flag;
        sp18.vx = 0;
        sp18.vz = 0;
        sp18.vy = D_800c76b0.s18000.f1AE6;
        func_80040e58(&sp18, &sp20);
        sp18.vx = 0x1000;
        sp18.vy = 0;
        func_8004276c(&sp20, &sp18, &sp18);
        flag = 0;
        if (sp18.vx < -0x40) {
            u8 c = *(u8 *)(arg0 + 5);
            if (c != 0x10 && (c < 9 || c >= 0xD)) {
                s32 px = D_800c76b0.s18000.f1AA8 - 0xC6F;
                s32 dz = (s32)(sp18.vz * (*(s32 *)(arg0 + 0x28) - px)) / sp18.vx;
                sp10.vz = dz;
                sp10.vx = *(u16 *)(arg0 + 0x2A) + 0xC6F;
                sp10.vy = -0x578;
                if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) == 0) {
                    sp18.vy = -0x2BC;
                }
                if ((u8)(*(u8 *)(arg0 + 0x26E) % 3U) == 2) {
                    sp18.vy = -0x7D0;
                }
                sp10.vz += (u16)D_800c76b0.s18000.f1AB0;
                if (sp10.vz >= -0x5013) {
                    sp10.vz = -0x5014;
                }
                if (sp10.vz < -0x6590) {
                    sp10.vz = -0x6590;
                }
                if (*(u8 *)(arg0 + 5) == 1) {
                    sp10.vz = *(u16 *)(D_800c76b0.s18000.f1CB4 + 0x107E);
                }
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), 0, &D_800e9028, &sp10);
                sp10.vx += 0x1F4;
                sp10.vz = (u16)sp10.vz - ((func_80033604() & 0xFF) - 0x80U);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0), 0, &D_800e9028, &sp10);
                if (sp10.vz < -0x57E4) {
                    if (sp10.vz >= -0x5DBF) {
                        flag = 1;
                    }
                }
            }
        }
        tmp = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), (s16)D_800c76b0.s18000.f1AA8, (s16)D_800c76b0.s18000.f1AB0);
        if (flag == 1) {
            sp10.vx = *(u16 *)(arg0 + 0x142) + 0x1F4;
            sp10.vy = *(u16 *)(arg0 + 0x146);
            sp10.vz = *(u16 *)(arg0 + 0x14A);
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x1FA0, (s16)tmp, &D_800e9028, &sp10);
            sp18.vx += 0x1F4;
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x1FA0) | 0x10000, (s16)tmp, &D_800e9028, &sp10);
            if (*(u8 *)(arg0 + 5) != 1) {
                func_80077d18(8, arg0);
            }
        }
        if (*(u8 *)(arg0 + 5) == 9 || *(u8 *)(arg0 + 5) == 0x11) {
            ovl32_80163ddc(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xA) {
            ovl32_80163974(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xB) {
            ovl32_80163bbc(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl32_80163e98(arg0);
        }
        *(u8 *)(arg0 + 0x2C1) = 0xF0;
        if (*(u16 *)(arg0 + 0x2C2) & 2) {
            *(s16 *)(arg0 + 0x1F2) = 0;
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            *(u16 *)(arg0 + 0x2C2) |= 4;
            if (*(u8 *)(arg0 + 4) == 1) {
                ovl32_801623b0(arg0, arg1, arg2);
                return;
            }
            ovl32_8016464c(arg0, arg1, arg2);
            return;
        }
        *(s16 *)(arg0 + 0x1F2) = -1;
        *(s32 *)(arg0 + 0x1E8) = 0x06001F00;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x270) |= 2;
        func_80077d18(0xA, arg0);
        p = *(u8 **)(arg0 + 0x234);
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        cnt = 7;
        do {
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x38, 0);
            p += 0x178;
        } while (--cnt != 0);
        *(s8 *)(arg0 + 0x2B4) = 5;
        *(s8 *)(arg0 + 0x2B5) = 0;
        *(u8 *)(arg0 + 0x207) = 0;
        *(u8 *)(arg0 + 0x25C) |= 2;
        func_80077d18(0xD, arg0);
        func_80052c6c(0xFA, 0xB4, 0);
        func_80052d10(0x96, 0xB4, 0, 0xFA);
        func_80052d10(0xA, 0xB4, 0xDC, 0x14);
        func_80052d10(0xA, 0xDC, 0xB4, 0x1E);
        func_80052d10(0xA, 0xB4, 0xDC, 0x28);
        func_80052d10(0xA, 0xDC, 0xB4, 0x32);
        func_80052d10(0xA, 0xB4, 0xDC, 0x41);
        func_80052d10(0xA, 0xDC, 0xB4, 0x4B);
        func_80052d10(0xA, 0xB4, 0xDC, 0xE6);
        func_80052d10(0xA, 0xDC, 0xB4, 0xF0);
    }
    case 1: {
        s32 idx;
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x1E8) = 0x07001F00;
            *(u16 *)(arg0 + 0x1F4) = 0xFA;
        }
        idx = *(s8 *)(arg0 + 0x207) >> 4;
        if (idx < 3) {
            s32 next = idx + 1;
            s32 d0, d1, d2;
            sp10.vx = ovl32_D_8016700c[idx].vx;
            sp10.vy = ovl32_D_8016700c[idx].vy;
            sp10.vz = ovl32_D_8016700c[idx].vz;
            sp18.vx = ovl32_D_8016700c[next].vx - ovl32_D_8016700c[idx].vx;
            sp18.vy = ovl32_D_8016700c[next].vy - ovl32_D_8016700c[idx].vy;
            sp18.vz = ovl32_D_8016700c[next].vz - ovl32_D_8016700c[idx].vz;
            d0 = sp18.vx / 16;
            sp18.vx = (*(u8 *)(arg0 + 0x207) & 0xF) * d0;
            d1 = sp18.vy / 16;
            sp18.vy = (*(u8 *)(arg0 + 0x207) & 0xF) * d1;
            d2 = sp18.vz / 16;
            sp18.vz = (*(u8 *)(arg0 + 0x207) & 0xF) * d2;
            sp10.vx += sp18.vx;
            sp10.vy += sp18.vy;
            sp10.vz += sp18.vz;
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), *(s16 *)(arg0 + 0x66), p + 0x328, &sp10);
            *(u8 *)(arg0 + 0x207) += 1;
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x3C) {
            *(u8 *)(arg0 + 0x207) = 0;
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((*(u8 *)(arg0 + 0x2C4) >> i) & 1) && !((*(u8 *)(arg0 + 0x2C4) >> (i + 4)) & 1)) {
                    sp40[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                ovl32_801667c0(sp40[(func_80033604() & 0xFF) % n], 0xE01);
                func_80052bd0(3, 0);
                func_80052c6c(0xF, 0xFA, 0);
            }
        }
        break;
    }
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(s32 *)(arg0 + 0x1E8) = 0x06001F00;
            if (!(func_80033604() & 3)) {
                *(s32 *)(arg0 + 0x1E8) = 0x08001F00;
            }
        }
        *(s16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x1F4) == -1) {
            u8 *base;
            *(u8 *)(arg0 + 6) = 3;
            *(u16 *)(arg0 + 0x2C2) |= 8;
            ovl32_8016698c(0, 0, 0);
            ovl32_8016698c(1, 0, 0);
            base = *(u8 **)(arg0 + 0x234);
            *(u32 *)(base + 0x2F0) |= 0x400;
            p = base + 0x2F0;
            *(s16 *)(p + 0x124) = 0x1000;
            *(s16 *)(p + 0x126) = 0x1000;
            *(s16 *)(p + 0x128) = 0x1000;
            *(s32 *)(arg0 + 0x1E8) = 0x0A001F00;
            func_80052c6c(5, 0xC8, 0);
            func_80052d10(0xC8, 0xC8, 0, 5);
            func_80052bd0(3, 0);
            func_80052bd0(3, 5);
            func_80052bd0(2, 0xF);
            func_80052bd0(3, 0x3C);
            func_80052bd0(3, 0x41);
            func_80052bd0(2, 0x4B);
            func_80052bd0(3, 0x5A);
            func_80052bd0(3, 0x5F);
            func_80052bd0(2, 0x69);
            func_80052bd0(2, 0x6E);
            func_80052bd0(2, 0x73);
            func_80052bd0(1, 0x78);
        }
        if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((*(u8 *)(arg0 + 0x2C4) >> i) & 1) && !((*(u8 *)(arg0 + 0x2C4) >> (i + 4)) & 1)) {
                    sp40[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                ovl32_801667c0(sp40[(func_80033604() & 0xFF) % n], 0xE01);
                func_80052bd0(3, 0);
                func_80052c6c(0xF, 0xFA, 0);
            }
        }
        break;
    case 3:
        if (!(*(u16 *)(arg0 + 0x1F4) & 1)) {
            *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x80);
        }
    case 4: {
        s16 val;
        s32 y;
        *(s16 *)(arg0 + 0x1F4) += 1;
        if (*(u16 *)(arg0 + 0x1F4) & 1) {
            p = *(u8 **)(arg0 + 0x234);
            if ((*(u32 *)(p + 0x60) & 0xFF) != 0x30) {
                *(u32 *)(p + 0x60) -= 1;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF00) != 0x3000) {
                *(u32 *)(p + 0x60) -= 0x100;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF0000) != 0x400000) {
                *(u32 *)(p + 0x60) -= 0x10000;
            }
            *(u32 *)(p + 0xCC) = func_800844e4(*(u32 *)(p + 0x60)) | 0xFF;
            p = *(u8 **)(arg0 + 0x234) + 0x2F0;
            if ((*(u32 *)(p + 0x60) & 0xFF) != 0x30) {
                *(u32 *)(p + 0x60) -= 1;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF00) != 0x3000) {
                *(u32 *)(p + 0x60) -= 0x100;
            }
            if ((*(u32 *)(p + 0x60) & 0xFF0000) != 0x400000) {
                *(u32 *)(p + 0x60) -= 0x10000;
            }
            *(u32 *)(p + 0xCC) = func_800844e4(*(u32 *)(p + 0x60)) | 0xFF;
        }
        p = *(u8 **)(arg0 + 0x234) + 0x2F0;
        val = *(s16 *)(*(u8 **)(p + 0x120) + 0x14);
        tmp = 0x10;
        if (val >= 0xC01) {
            tmp = 4;
        } else if (val >= 0x801) {
            tmp = 8;
        } else if (val >= 0x401) {
            tmp = 0xC;
        }
        *(s16 *)(*(u8 **)(p + 0x120) + 0x14) += tmp;
        if (*(s16 *)(*(u8 **)(p + 0x120) + 0x14) >= 0x1001) {
            *(u8 *)(arg0 + 6) = 5;
        }
        y = 0x1194 - ((s32)(*(s16 *)(*(u8 **)(p + 0x120) + 0x14) * 0xB86) / 4096);
        *(s32 *)(p + 0x20) = y;
        *(s32 *)(arg0 + 0x2C) = 0x1194 - y;
        break;
    }
    case 5:
        break;
    }
}
