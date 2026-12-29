typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 tag;
    s32 xy;
    u8 u;
    s8 v;
    s16 clut;
    void *tpage;
    u32 wh;
} Sprt4bbf4;

typedef struct {
    u8 pad0[0xD00F];
    u8 fD00F;
    u8 padD010[4];
    u8 *fD014;
    u8 *fD018;
    u8 padD01C[4];
    u16 fD020;
    u16 fD022;
    u16 fD024;
    u16 fD026;
    u16 fD028;
} Msg4bbf4;

typedef struct {
    Sprt4bbf4 spr[256];
    u8 pad0[0xB400];
    Sprt4bbf4 *fC800;
} GfxBuf4bbf4;

typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
} Global4bbf4;

extern s32 func_80043868(s32, Sprt4bbf4 *, Sprt4bbf4 *);
extern u8 *func_8004bad8(u8);
extern Global4bbf4 D_800c76b0;
extern s8 D_800f9ec0[];
extern GfxBuf4bbf4 D_800fe288;
extern u32 D_8010b2bc;

void func_8004bbf4(Msg4bbf4 *arg0) {
    Sprt4bbf4 *s4;
    Sprt4bbf4 *end;
    u8 *p;
    u8 *saved_p;
    u32 s2;
    u32 flag;
    s16 clut;
    s32 adv;
    u32 c;

    s4 = D_800fe288.fC800;
    end = &D_800fe288.spr[256];
    p = arg0->fD014;
    clut = 0;
    arg0->fD022 = arg0->fD026;
    s2 = arg0->fD024 | (arg0->fD022 << 16);
    flag = arg0->fD028 & 0x4000;
    if (p != arg0->fD018) {
        do {
        u8 ch = *p;
        adv = 14;
        if (ch == 0) {
            goto case_0;
        }
        switch (ch) {
        case 0xFD:
            arg0->fD022 = arg0->fD026;
        case 0xFA:
            p++;
        case 0xFE:
            p++;
            arg0->fD022 = arg0->fD026;
            break;
        case 0xF9:
            p++;
            clut = (*p & 0xF) << 7;
            p++;
            break;
        case 0xFC:
            p++;
            arg0->fD022 += 16;
            s2 = arg0->fD024 | (arg0->fD022 << 16);
            break;
        case 0xEE:
            p++;
            s4->v = (*p / 18) * 14 - 46;
            goto draw_char;
        case 0xEF:
            p++;
            s4->v = (*p / 18) * 14;
            goto draw_char;
        case 0xF0:
            p++;
            s4->v = (*p / 18) * 14 - 60;
            goto draw_char;
        case 0xF8:
            saved_p = p;
            p++;
            c = (*p != 0) ? *p : arg0->fD00F;
            p = func_8004bad8((u8)c);
            break;
        case 0xF7:
            p = saved_p + 2;
            break;
        default:
            s4->v = (*p / 18) * 14 + 28;
draw_char:
            if (flag != 0) {
                c = *p;
                if (c < 0x57 && (u32)(p[-1] - 0xEE) >= 3) {
                    s8 x;
                    c <<= 1;
                    x = D_800f9ec0[c];
                    s2 -= x;
                    adv = D_800f9ec0[c + 1] + x;
                }
            }
            s4->xy = (s2 << 16) | (s2 >> 16);
            s4->tag = 0x64808080;
            s4->u = (*p % 18) * 14;
            s4->clut = clut;
            ((u8 *)s4)[3] = 0;
            s4->tpage = &D_8010b2bc;
            s4->wh = 0x000E000E;
            s4++;
            if (s4 == end) {
                goto done;
            }
            goto advance;
        case 0xF5:
            goto advance;
        }
        continue;
case_0:
        if (flag != 0) {
            s2 -= D_800f9ec0[0];
            adv = D_800f9ec0[1] + D_800f9ec0[0];
        }
advance:
            p++;
            s2 += adv;
        } while (p != arg0->fD018);
    }
done:
    if (D_800fe288.fC800 != s4) {
        D_800c76b0.f18204 = func_80043868(D_800c76b0.f18204, D_800fe288.fC800, s4);
    }
    D_800fe288.fC800 = s4;
    arg0->fD020 = s2;
}
