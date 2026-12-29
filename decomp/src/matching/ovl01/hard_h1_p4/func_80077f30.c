typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad00[0x38];
    u8 f38[0x1A];
    s16 f52;
    u8 pad54[0x124];
} Part;

typedef struct {
    u8 pad00[8];
    u8 f08;
    u8 pad09[0x1F];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x16E];
    u8 f1A2;
    u8 pad1A3[5];
    s16 f1A8;
    u8 pad1AA[0x8A];
    Part *f234;
    u8 pad238[0x48];
    u32 f280;
} Obj;

typedef union {
    s32 w;
    struct {
        u8 b0;
        u8 b1;
        u8 b2;
        u8 b3;
    } b;
} SndEntry;

typedef struct {
    u8 f00;
    u8 f01;
} SndMap;

typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[2];
    s16 f04;
    s16 f06;
    s16 f08;
    u8 pad0A[8];
    s16 f12;
    f32 f14;
    f32 f18;
    f32 f1C;
    s16 f20;
    u8 pad22[2];
} SndSlot;

typedef struct {
    u8 pad00[0x19AE6];
    s16 f19AE6;
} GlobalC76B0;

extern GlobalC76B0 D_800c76b0;
extern s8 D_80119ea8[];
extern SndEntry *D_80119ed4;
extern SndEntry *D_80119edc;
extern SndMap D_80119efc[];
extern SndSlot D_80119f2c[];
extern u8 D_8011a28e;

u8 func_80074e84(s32, s32, u32);
void func_80052d10(u32, u32, u32, u32);
void func_80037780(u32, s16, void *, SVECTOR *);
u8 func_800787dc(s32, u8);

void func_80077f30(u16 arg0, u16 arg1, Obj *arg2) {
    SVECTOR sp10;
    s16 sp1E;
    Part *p;
    s32 ch;
    SndEntry *tbl;
    s32 fp;
    s32 prio;
    SndSlot *slot;

    if (arg2->f08 == 0xD) {
        tbl = D_80119edc;
        fp = 4;
        ch = (arg1 != 4);
        sp1E = 0xB;
    } else {
        fp = 2;
        sp1E = func_80074e84(arg2->f28, arg2->f30, arg2->f1A2);
        tbl = D_80119ed4;
        if (arg2->f08 >= 0x10) {
            ch = (arg1 == 4) ? 2 : 3;
        } else {
            ch = (arg1 != 4);
        }
    }

    if (arg2->f1A8 != 0) {
        tbl = D_80119ed4;
        p = arg2->f234;
        p++;
        sp10.vy = arg2->f1A8 - p->f52;
        fp = 2;
        sp1E = 0x1A;
        if (arg1 == 4) {
            sp10.vz = -0xA0;
        } else {
            sp10.vz = 0xA0;
        }
        if (arg2->f08 == 0xF) {
            if (sp10.vy < 500) {
                s32 one = 1;
                if (arg0 == 0) {
                    func_80052d10(one, 0x82, 0x64, 0);
                    func_80052d10(9, 0x55, 0xA, one);
                }
                if (arg0 == one) {
                    func_80052d10(3, 0x32, 0x64, 0);
                    func_80052d10(5, 0x55, 0, 3);
                }
            }
            sp10.vy += 0x64;
            if (arg0 == 0) {
                sp10.vx = 0x64;
                func_80037780(0x1A000E00, D_800c76b0.f19AE6, p->f38, &sp10);
                sp10.vx = 0;
                func_80037780(0x1A000C00, D_800c76b0.f19AE6 + 0x400, p->f38, &sp10);
                func_80037780(0x1A000C00, D_800c76b0.f19AE6 + 0xC00, p->f38, &sp10);
            }
            if (arg0 == 1) {
                sp10.vx = 0x12C;
                func_80037780(0x1A001200, D_800c76b0.f19AE6, p->f38, &sp10);
                sp10.vx = 0;
                func_80037780(0x1A000E00, D_800c76b0.f19AE6 + 0x400, p->f38, &sp10);
                func_80037780(0x1A000E00, D_800c76b0.f19AE6 + 0xC00, p->f38, &sp10);
            }
        } else {
            if (sp10.vy < 1200 && arg2->f08 < 0x10) {
                if (arg0 == 0) {
                    func_80052d10(1, 0x82, 0x64, 0);
                    func_80052d10(9, 0x55, 0xA, 1);
                }
                if (arg0 == 1) {
                    func_80052d10(3, 0x32, 0x64, 0);
                    func_80052d10(5, 0x55, 0xA, 3);
                }
            }
            if (arg0 == 0) {
                sp10.vx = 0xC8;
                func_80037780(0x1A000E00, D_800c76b0.f19AE6, p->f38, &sp10);
                sp10.vx = 0;
                func_80037780(0x1A000C00, D_800c76b0.f19AE6 + 0x400, p->f38, &sp10);
                func_80037780(0x1A000C00, D_800c76b0.f19AE6 + 0xC00, p->f38, &sp10);
            }
            if (arg0 == 1) {
                sp10.vx = 0x258;
                func_80037780(0x1A001600, D_800c76b0.f19AE6, p->f38, &sp10);
                sp10.vx = 0;
                func_80037780(0x1A001100, D_800c76b0.f19AE6 + 0x400, p->f38, &sp10);
                func_80037780(0x1A001100, D_800c76b0.f19AE6 + 0xC00, p->f38, &sp10);
            }
        }
    }

    {
        s32 idx = sp1E & 0x7F;
        if (arg2->f280 != 0) {
            arg0 = 6;
        } else {
            arg0 += idx;
        }
    }

    tbl += arg0;
    if (tbl->w == -1) {
        return;
    }
    if (D_80119ea8[fp] == -1) {
        return;
    }

    prio = tbl->b.b2 & 0xF;
    prio--;
    if (func_800787dc(ch, prio) != 0) {
        ch = 0x17;
    }

    {
        u32 v6 = tbl->b.b1 & 0x7F;
        u32 v8 = tbl->b.b2 >> 4;
        D_80119efc[ch].f00 = prio & 7;
        D_80119efc[ch].f01 = ch;

        slot = &D_80119f2c[ch];
        if (D_8011a28e != 0) {
            slot->f20 = 1;
        } else {
            slot->f20 = 0;
        }
        slot->f01 = arg0;
        slot->f00 = 1;
        slot->f04 = fp;
        slot->f06 = v6;
        slot->f08 = v8;
    }
    slot->f14 = (f32)arg2->f28;
    slot->f18 = (f32)arg2->f2C;
    slot->f1C = (f32)arg2->f30;
    slot->f12 = 1;
}
