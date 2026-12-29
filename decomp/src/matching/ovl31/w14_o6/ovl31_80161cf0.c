typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A60];
        u32 f1A60;
        u8 pad1A64[0x46];
        u16 f1AAA;
        u8 pad1AAC[6];
        u16 f1AB2;
    } s18000;
} GameState;

typedef struct {
    u8 pad00[0xD];
    u8 f0D;
    u8 pad0E[0x132];
    s32 f140;
    s32 pad144;
    s32 f148;
    u8 pad14C[0xE8];
    u8 *f234;
} WorkTail;

extern u32 func_80033604(void);
extern s32 func_80033648();
extern s32 func_8004d3a0();
extern s32 func_8004da40();
extern s32 func_8004dcb8();
extern s32 func_800653d0();
extern s32 func_8006568c();
extern s32 ovl31_80167cc0();
extern s32 ovl31_8016ab84();
extern s32 ovl31_8016b8d4();
extern s32 ovl31_8016baa0();
extern s32 ovl31_8016bac8();
extern s32 ovl31_8016bf68();
extern GameState D_800c76b0;
extern s32 D_800e1158;
extern s32 D_800e13e8;
extern void (*ovl31_D_8016c350[])(void *, s32, s32);

void ovl31_80161cf0(u8 *arg0) {
    s32 pad[2];

    func_800653d0(arg0, &D_800e1158, 0, 0);
    if ((func_8006568c(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32)) & 0xFF) == 0xFF) {
        *(u16 *)(arg0 + 0x260) = D_800c76b0.s18000.f1AAA;
        *(u16 *)(arg0 + 0x262) = D_800c76b0.s18000.f1AB2;
    }
    if (!(D_800c76b0.s18000.f1A60 & 0x20000000)) {
        if (*(u8 *)(arg0 + 0x26F) & 0x7F) {
            *(u8 *)(arg0 + 0x26F) -= 1;
        }
        if (*(u16 *)(arg0 + 0x2B6) & 1) {
            if (--(*(u8 *)(arg0 + 0x2B8)) == 0xFF) {
                if (*(u8 *)(arg0 + 0x2B9) != 0) {
                    *(u8 *)(arg0 + 0x2B9) -= 1;
                }
                *(u8 *)(arg0 + 0x2B8) = 0xF;
                if (*(u8 *)(arg0 + 0x2B9) == 0) {
                    *(u16 *)(arg0 + 0x2B6) &= 0xFFFE;
                }
            }
        }
        if (*(u8 *)(arg0 + 0x2BA) != 0) {
            *(u8 *)(arg0 + 0x2BA) -= 1;
        }
        if (*(u8 *)(arg0 + 0x2CE) != 0) {
            *(u8 *)(arg0 + 0x2CE) -= 1;
        }
        if (*(u8 *)(arg0 + 0x2CF) != 0) {
            *(u8 *)(arg0 + 0x2CF) -= 1;
        }
        if (*(u8 *)(arg0 + 0x2D8) != 0) {
            *(u8 *)(arg0 + 0x2D8) -= 1;
        }
        if (*(u16 *)(arg0 + 0x1AA) & 1) {
            u8 *p = *(u8 **)(arg0 + 0x208);
            *(s16 *)(p + 4) = (*(s32 *)(arg0 + 0x2C) * 0x17) / 100 + 0x8FC;
            *(s16 *)(p + 6) = (*(s32 *)(arg0 + 0x2C) * 0xD) / 100 + 0x514;
        }
        ovl31_8016bf68(arg0);
        ovl31_D_8016c350[*(u8 *)(arg0 + 4)](arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218));
        ovl31_80167cc0(arg0);
        ovl31_8016ab84(arg0, *(u8 **)(arg0 + 0x234) + 0xEB0);
        ovl31_8016b8d4(arg0);
        if (!(*(u8 *)(arg0 + 0x1E9) & 0x1F) && !(*(u16 *)(arg0 + 0x2B6) & 0x800)) {
            ovl31_8016baa0(0, 7 - (u8)((func_80033604() & 0xFF) % 14U), 7 - (u8)((func_80033604() & 0xFF) % 14U));
            ovl31_8016baa0(1, (s16)(4 - (func_80033604() & 7)), (s16)(4 - (func_80033604() & 7)));
            ovl31_8016baa0(2, 7 - (u8)((func_80033604() & 0xFF) % 14U), 7 - (u8)((func_80033604() & 0xFF) % 14U));
        }
        ovl31_8016bac8(arg0, 0);
        ovl31_8016bac8(arg0, 1);
        ovl31_8016bac8(arg0, 2);
        func_80033648(arg0);
        func_8004da40(arg0, arg0 + 0x28);
        {
            WorkTail *w = (WorkTail *)arg0;
            u8 *q = w->f234 + 0x2630;
            w->f140 = *(s32 *)(q + 0x4C);
            w->f148 = *(s32 *)(q + 0x54);
            w->f0D = 0xFF;
        }
        func_8004d3a0(D_800e13e8, arg0);
        if (*(u16 *)(arg0 + 0x2B6) & 0x40) {
            func_8004dcb8(arg0, 0x600);
        } else {
            func_8004dcb8(arg0, 0x400);
        }
        *(u16 *)(arg0 + 0x2B6) &= 0xFFBF;
        if (!(*(u16 *)(arg0 + 0x2B6) & 0x1000)) {
            if (*(u16 *)(arg0 + 0x136) < 0x578U) {
                *(u16 *)(arg0 + 0x136) += 0xA;
                *(u16 *)(arg0 + 0x138) += 0xA;
                *(u16 *)(arg0 + 0x12C) += 0xA;
                *(u16 *)(arg0 + 0x12E) += 0xA;
            }
        }
        *(u32 *)arg0 &= ~0x400;
        if (*(s16 *)(arg0 + 0x25E) != 0) {
            *(u32 *)arg0 |= 0x400;
        }
    }
}
