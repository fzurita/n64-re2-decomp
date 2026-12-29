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
} SVECTOR6;

typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } rno;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x28];
    u32 *f214;
    u8 pad218[0x1C];
    s32 f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
    u8 pad2B8[0x18];
    u8 f2D0;
    u8 pad2D1[4];
    u8 f2D5;
} Work11;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
    } s18000;
} GameState;

extern void func_80032dbc(Work11 *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80033680(Work11 *, s32, s32);
extern void func_80037780(s32, s32, s32, SVECTOR6 *);
extern void func_80077d18(s32, Work11 *);
extern s32 func_80089d54(Work11 *, s32, s32, s32);
extern GameState D_800c76b0;

typedef struct {
    u8 a[8];
} Tbl8;

extern const Tbl8 ovl11_D_8016dda4;

void ovl11_8016544c(Work11 *arg0, s32 arg1, s32 arg2) {
    Tbl8 tbl = ovl11_D_8016dda4;
    SVECTOR6 vec;

    switch (arg0->rno.b.b2) {
    case 0:
        arg0->rno.b.b2 = 1;
        arg0->f1E8.w = (tbl.a[func_80033604() & 7] << 24) + 0x700;
        arg0->f26F |= 0x80;
    case 1:
        arg0->rno.b.b2 += func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f1E8.b.b2 == 0) {
            func_80033680(arg0, 0, 1);
        }
        if (*arg0->f214 & 0x10000) {
            s32 p = arg0->f234;
            vec.vx = 200;
            vec.vy = 0;
            vec.vz = 0;
            func_80037780(0x13D0, (func_80033604() & 0xFF) << 4, p + 0xBF8, &vec);
        }
        if (!(arg0->f1AA & 0x4000)) {
            arg0->rno.b.b2 = 3;
        }
        break;
    case 2:
        arg0->f1E8.w = (tbl.a[func_80033604() & 7] << 24) + 0x30000;
        arg0->rno.b.b2 = 1;
        break;
    case 3:
        arg0->rno.b.b2 = 4;
        arg0->f1E8.w = 0x15000F00;
        arg0->f2D0 = 2;
        arg0->f26F &= 0x7F;
        arg0->f2B6 |= 0x10;
        if (arg0->f2D5 == 0) {
            if (!(func_80033604() & 1)) {
                if (func_80033604() & 1) {
                    func_80077d18(11, arg0);
                } else if (func_80033604() & 1) {
                    func_80077d18(10, arg0);
                }
            }
            arg0->f2D5 = 150;
        }
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->rno.b.b2 = 5;
            arg0->f2B6 &= ~0x10;
        }
        break;
    case 5:
        arg0->rno.w = 0x01010000;
        arg0->f26F &= 0x7F;
        arg0->f2B6 &= ~0x10;
        break;
    case 6:
        arg0->rno.b.b2 = 7;
        arg0->f1E8.w = ((func_80033604() & 7) << 16) + 0x15000F00;
    case 7:
        func_80032dbc(arg0, D_800c76b0.s18000.f1AA8, D_800c76b0.s18000.f1AB0, 0x10);
        arg0->rno.b.b2 += func_80089d54(arg0, arg1, arg2, 0x10100);
        break;
    case 8:
        arg0->rno.b.b2 = 0;
        break;
    }
}
