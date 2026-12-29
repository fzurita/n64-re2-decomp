typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    union {
        s32 w;
        struct {
            u8 b0, b1, b2;
            s8 b3;
        } b;
    } f_0x0;
    s32 xy;
    s8 u;
    s8 v;
    s16 clut;
    void *tex;
    s32 wh;
} Sprite20;

typedef struct {
    Sprite20 spr[256];
    u8 pad[0xB400];
    Sprite20 *cur;
} SprPool;

typedef struct {
    u8 pad[0x18204];
    s32 ot;
} SysC76B0;

extern s32 func_80043868(s32, Sprite20 *, Sprite20 *);
extern u8 *func_8004bad8(u32);
extern SysC76B0 D_800c76b0;
extern s8 D_800f9ec0[];
extern SprPool D_800fe288;
extern s32 D_8010b2bc;

void func_8004bf6c(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    Sprite20 *p;
    Sprite20 *end;
    s32 clut;
    u8 *str;
    u32 ch = arg3;
    u32 c;

    p = D_800fe288.cur;
    end = &D_800fe288.spr[256];
    clut = (arg2 & 0x30) << 2;
    str = func_8004bad8(ch);
    arg2 &= 0x4000;
    while (*str != 0xF7) {
        s32 adv = 0xE;
        switch (*str) {
        case 0x0:
            if (arg2) {
                arg0 -= D_800f9ec0[0];
                adv = D_800f9ec0[1] + D_800f9ec0[0];
            }
            str++;
            arg0 += adv;
            continue;
        case 0xEE:
            str++;
            do { p->v = (*str / 18) * 14 - 46; } while (0);
            break;
        case 0xEF:
            str++;
            do { p->v = (*str / 18) * 14; } while (0);
            break;
        case 0xF0:
            str++;
            do { p->v = (*str / 18) * 14 - 60; } while (0);
            break;
        default:
            do { p->v = (*str / 18) * 14 + 28; } while (0);
            if (arg2) {
                c = *str;
                if (c < 0x57) {
                    s8 x;
                    c <<= 1;
                    x = D_800f9ec0[c];
                    arg0 -= x;
                    adv = D_800f9ec0[c + 1] + x;
                }
            }
            break;
        }
        p->f_0x0.w = 0x64808080;
        p->xy = (arg1 & 0xFFFF) | (arg0 << 16);
        p->wh = 0xE000E;
        p->u = (*str % 18) * 14;
        p->f_0x0.b.b3 = 0;
        p->clut = clut;
        p->tex = &D_8010b2bc;
        p++;
        if (p == end) {
            break;
        }
        str++;
        arg0 += adv;
    }
    if (D_800fe288.cur != p) {
        D_800c76b0.ot = func_80043868(D_800c76b0.ot, D_800fe288.cur, p);
    }
    D_800fe288.cur = p;
}
