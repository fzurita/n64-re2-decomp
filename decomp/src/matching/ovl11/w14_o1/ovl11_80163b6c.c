typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GlobalC76B0;

extern s32 func_80032b5c();
extern s32 func_80032dbc();
extern s32 func_80032e74();
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern s32 func_80077d18();
extern s32 func_80089d54();
extern s32 func_8008aeec();
extern s32 ovl11_80162f78();
extern GlobalC76B0 D_800c76b0;

void ovl11_80163b6c(u8 *arg0) {
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(u8 *)(arg0 + 6) = 1;
        *(s32 *)(arg0 + 0x1E8) = ((*(u8 *)(arg0 + 0x2B4) + 4) << 24) + 0xF00;
        *(u16 *)(arg0 + 0x1F4) = (func_80033604() & 0x3F) + 0xB4;
        if (*(u8 *)(arg0 + 0x2D5) == 0) {
            func_80077d18(!(func_80033604() & 1) ? 0xA : 0xB, arg0);
            *(u8 *)(arg0 + 0x2D5) = 0x96;
        }
        func_800334c8(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        *(u8 *)(arg0 + 0x1E9) = func_80033604() & 0x1F;
        func_800334c8(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        *(u16 *)(arg0 + 0x1F6) = (func_80033604() & 0x1F) + 0x2D;
        *(s8 *)(arg0 + 0x206) = 0;
    case 1:
        if (*(s8 *)(arg0 + 0x206) == 0) {
            func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 0x10);
        } else {
            func_80032dbc(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), -0x10);
            *(s8 *)(arg0 + 0x206) -= 1;
        }
        if (*(u32 *)(arg0 + 0x1AC) & 1) {
            if (--*(s16 *)(arg0 + 0x1F6) == -1) {
                *(u16 *)(arg0 + 0x1F6) = (func_80033604() & 0x1F) + 0x2D;
                *(s8 *)(arg0 + 0x206) = (func_80033604() & 7) + 5;
            }
        }
        func_800334c8(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        func_80089d54(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        if (((*(u16 *)(arg0 + 0x1AA) & 0x80) || (*(u16 *)(arg0 + 0x2B6) & 0x8000)) && ((u8)(*(u8 *)(arg0 + 0x1E9) % 3U) == 2)) {
            ovl11_80162f78(arg0);
            func_8008aeec(arg0, *(s32 *)(arg0 + 0x218));
        }
        func_80032b5c(arg0, 0);
        if ((*(u16 *)(arg0 + 0x1AA) & 0x80) || (*(u16 *)(arg0 + 0x2B6) & 0x1000)) {
            if (!(*(u16 *)(arg0 + 0x2D2) & 7) && (*(u16 *)(arg0 + 0x2B6) & 0x800)) {
                if (--*(s16 *)(arg0 + 0x1F2) < 0) {
                    *(s32 *)(arg0 + 4) = 0x030A0000;
                    if (*(u16 *)(arg0 + 0x2B6) & 0x1000) {
                        *(s32 *)(arg0 + 4) = 0x030B0000;
                    }
                    *(s8 *)(arg0 + 0x26E) = 4;
                    *(u8 *)(arg0 + 0x26F) |= 0x80;
                    *(u16 *)(arg0 + 0x2B6) |= 0x2000;
                    break;
                }
            }
            if (*(u16 *)(arg0 + 0x2B6) & 0x1000) {
                s32 r = ((func_80033604() & 0xFF) >> 1) - 0x40;
                *(u16 *)(arg0 + 0x66) -= r;
            }
        }
        if ((--*(s16 *)(arg0 + 0x1F4) == -1) || (D_800c76b0.f19CEF & 0x80)) {
            *(s32 *)(arg0 + 4) = 0x01010000;
        }
        if ((*(u32 *)(arg0 + 0x28C) > 0x1388U) || (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400) != 0)) {
            if (*(s16 *)(arg0 + 0x1F4) < 0x78) {
                *(s32 *)(arg0 + 4) = 0x01010000;
            }
        }
        break;
    }
}
