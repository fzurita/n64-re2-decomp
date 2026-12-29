typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 a[5];
} Arr5S16;

typedef struct {
    u8 a, b, c, d, e, f;
} Ent6;

typedef struct {
    u8 pad_0[0x14E0];
    s32 f_0x14E0;
} Sub61;

typedef struct {
    u32 f_0x0;
    u8 pad_4[2];
    union {
        u16 f_0x6;
        struct {
            u8 b6;
            u8 f_0x7;
        } b;
    } u6;
    u8 pad_8[0x20];
    u8 f_0x28[0x3E];
    u16 f_0x66;
    u8 pad_68[0x140];
    s16 f_0x1A8;
    u16 f_0x1AA;
    u8 pad_1AC[0x3C];
    union {
        s32 w;
        struct {
            u8 f_0x1E8;
            u8 f_0x1E9;
            s8 f_0x1EA;
            u8 f_0x1EB;
        } b;
    } u1E8;
    u8 pad_1EC[4];
    u16 f_0x1F0;
    u8 pad_1F2[0x15];
    s8 f_0x207;
    u8 pad_208[0x2C];
    Sub61 *f_0x234;
    u8 pad_238[0x26];
    s16 f_0x25E;
} Obj61;

typedef struct {
    u8 pad_0[0x18210];
    s8 f_0x18210;
    s8 f_0x18211;
    u8 pad_18212[0x56];
    s32 f_0x18268;
    u8 pad_1826C[0x19A7A - 0x1826C];
    u16 f_0x19A7A;
} S_800c76b0;

extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, u8, s32);
extern void func_8005ab10(Obj61 *, void *);
extern void func_8005ab48(Obj61 *, s32, void *);
extern void func_8005bdf4(Obj61 *, s32, s32);
extern void func_8005c3e8(Obj61 *);
extern void func_80077adc(s32, void *);
extern u8 func_80089d54(Obj61 *, s32, s32, s32);
extern s32 func_8008cce4(s32);
extern s32 func_8008cea0(s32, s32);
extern u8 func_8008d00c(void);

extern Arr5S16 D_800b9108;
extern Arr5S16 D_800b9114;
extern S_800c76b0 D_800c76b0;
extern s8 D_8010dc05;
extern s8 D_8010dc06;
extern s8 D_8010dc07;
extern s8 D_8010dc08;
extern u8 D_80110370[];
extern Ent6 D_80110f6c[];
extern u8 D_80111024[];
extern void (*D_8011102c[])(Obj61 *);
extern void (*D_80111078[])(Obj61 *);

void func_800615c8(Obj61 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Arr5S16 sp10 = D_800b9108;
    Arr5S16 sp20 = D_800b9114;
    u32 s3;

    func_8005bdf4(arg0, arg0->f_0x234->f_0x14E0, arg0->f_0x1AA & 0xFFF);
    s3 = arg0->f_0x0 >> 29;
    switch (arg0->u6.b.f_0x7) {
    case 0:
        arg0->u1E8.w = (sp10.a[arg0->f_0x1F0 >> 13] << 24) + 0x700;
        D_8011102c[(arg0->f_0x1AA & 0xFFF) - 1](arg0);
        func_80052d10(0xA, 0, D_80110f6c[(arg0->f_0x1AA & 0xFFF) - 2].c, 0);
    case 1: {
        u8 v = (u8)sp10.a[arg0->f_0x1F0 >> 13];
        arg0->u1E8.b.f_0x1EA = 7;
        arg0->u1E8.b.f_0x1E8 = v;
        func_8005ab10(arg0, D_80110370 + (arg0->f_0x1AA & 0xFFF) * 0x18 + D_80111024[s3] * 8);
        arg0->u6.b.f_0x7 = 2;
        arg0->f_0x207 = 9;
    }
    case 2: {
        s32 id = arg0->f_0x1AA & 0xFFF;
        if (id == 0xF) {
            if ((u8)(arg0->u1E8.b.f_0x1E9 % 3) == 0 && func_8008cea0(0xF, 0) == 0) {
                arg0->u6.b.f_0x7 = 3;
                return;
            }
        } else {
            if (func_8008cea0(id, 0) == 0) {
                arg0->u6.b.f_0x7 = 3;
                return;
            }
        }
        {
            s32 w;
            s32 sy;
            D_800c76b0.f_0x19A7A |= 1;
            w = arg0->f_0x1AA & 0xFFF;
            func_8005ab48(arg0, ((w - 1) << 16) | (u8)s3, D_80110370 + w * 0x18 + D_80111024[(u8)s3] * 8);
            func_80089d54(arg0, arg1, arg2, 0x200);
            D_80111078[(arg0->f_0x1AA & 0xFFF) - 1](arg0);
            if (!(arg3 & 0x100)) {
                arg0->u6.f_0x6 = 0x300;
                return;
            }
            sy = D_800c76b0.f_0x18211;
            if ((arg3 & 0x10) || (D_8010dc07 < sy)) {
                if (!(arg0->f_0x1F0 & 0x8000)) {
                    arg0->u6.b.f_0x7 = 1;
                    arg0->f_0x1F0 = (arg0->f_0x1F0 & 0x1FFF) | 0x8000;
                    if ((arg0->f_0x1AA & 0xFFF) == 0x10) {
                        func_80077adc(0x010D0001, arg0->f_0x28);
                        func_80052bd0(4, 0);
                        func_80052c6c(5, 0xFA, 0);
                    }
                    return;
                }
            }
            if ((arg3 & 0x20) || (sy < D_8010dc08)) {
                if (!(arg0->f_0x1F0 & 0x2000)) {
                    arg0->u6.b.f_0x7 = 1;
                    arg0->f_0x1F0 = (arg0->f_0x1F0 & 0x1FFF) | 0x2000;
                    if ((arg0->f_0x1AA & 0xFFF) == 0x10) {
                        func_80077adc(0x010D0001, arg0->f_0x28);
                        func_80052bd0(4, 0);
                        func_80052c6c(5, 0xFA, 0);
                    }
                    return;
                }
            }
            if (!(arg3 & 0x30) && D_8010dc07 >= sy && sy >= D_8010dc08 && !(arg0->f_0x1F0 & 0x4000)) {
                arg0->u6.b.f_0x7 = 1;
                arg0->f_0x1F0 = (arg0->f_0x1F0 & 0x1FFF) | 0x4000;
                if ((arg0->f_0x1AA & 0xFFF) == 0x10) {
                    func_80077adc(0x010D0001, arg0->f_0x28);
                }
                return;
            }
            if (!(arg3 & 0x40)) {
                arg0->u6.b.f_0x7 = 3;
                return;
            }
            if (arg0->f_0x1A8 != 0 && arg0->f_0x1A8 < arg0->f_0x25E && !(arg0->u1E8.b.f_0x1E9 & 3)) {
                func_8005c3e8(arg0);
            }
            break;
        }
    }
    case 3:
        arg0->u1E8.w = (sp20.a[arg0->f_0x1F0 >> 13] << 24) + 0x700;
        arg0->u6.b.f_0x7 = 4;
    case 4:
        arg0->u6.b.f_0x7 += func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg3 & 0x40) {
            if (func_8008cce4(arg0->f_0x1AA & 0xFFF) != 0) {
                arg0->u6.f_0x6 = 0x201;
                return;
            }
            if (D_800c76b0.f_0x18268 & 0x40) {
                if (func_8008d00c() != 0) {
                    arg0->u6.f_0x6 = 0x400;
                } else {
                    func_80077adc(0x01010001, arg0->f_0x28);
                }
            }
        }
        break;
    case 5:
        arg0->u6.f_0x6 = 0x100;
        break;
    }

    {
        s32 sx = D_800c76b0.f_0x18210;
        if ((arg3 & 8) || (sx < D_8010dc06)) {
            arg0->f_0x66 -= 0x20;
        }
        if ((arg3 & 2) || (D_8010dc05 < sx)) {
            arg0->f_0x66 += 0x20;
        }
    }
}
