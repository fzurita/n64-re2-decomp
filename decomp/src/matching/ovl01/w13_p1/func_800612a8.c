typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x4C];
    u16 f1825E;
    u8 pad18260[0x8];
    u32 f18268;
    u8 pad1826C[0x180E];
    u16 f19A7A;
    u8 pad19A7C[0x7A2C];
    u32 f214A8;
} GlobalC76B0;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s16 f28;
    u8 pad2A[0x3C];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[4];
    union {
        u16 raw;
        struct {
            u16 top : 3;
            u16 rest : 13;
        } bf;
    } f1F0;
} Obj612a8;

extern void func_80077adc(u32, void *);
extern void func_80089d54(Obj612a8 *, s32, s32, s32);
extern s32 func_8008cce4(s32);
extern u8 func_8008d00c(void);

extern GlobalC76B0 D_800c76b0;
extern s8 D_8010dc05;
extern s8 D_8010dc06;
extern s8 D_8010dc07;
extern s8 D_8010dc08;

void func_800612a8(Obj612a8 *arg0, s32 arg1, s32 arg2, u32 arg3) {
    s16 tbl[5] = { 0, 18, 12, 0, 15 };
    u16 idx = arg0->f1F0.raw >> 13;

    if (arg0->f07 == 0) {
        if (((u32)arg0 << 1) & 1U) {
            idx = arg3;
        }
        arg0->f07 = 1;
        arg0->f1E8 = (tbl[idx] << 24) + 0x700;
        D_800c76b0.f19A7A |= 0x18;
    }

    if (!(arg3 & 0x100)) {
        *(s16 *)&arg0->f06 = 0x300;
        return;
    }

    if ((arg0->f1AA & 0xFFF) != 0xE && (arg0->f1AA & 0xFFF) != 0x12) {
        s32 sy = D_800c76b0.f18211;
        if ((arg3 & 0x10) || D_8010dc07 < sy) {
            if (!(arg0->f1F0.raw & 0x8000)) {
                arg0->f07 = 0;
                idx = (arg0->f1F0.raw & 0x1FFF) | 0x8000;
                arg0->f1F0.raw = idx;
                return;
            }
        }
        if ((arg3 & 0x20) || sy < D_8010dc08) {
            if (!(arg0->f1F0.raw & 0x2000)) {
                arg0->f07 = 0;
                arg0->f1F0.raw = (arg0->f1F0.raw & 0x1FFF) | 0x2000;
                return;
            }
        }
        if (!(arg3 & 0x30) && D_8010dc07 >= sy && sy >= D_8010dc08 && !(arg0->f1F0.raw & 0x4000)) {
            arg0->f07 = 0;
            arg0->f1F0.raw = (arg0->f1F0.raw & 0x1FFF) | 0x4000;
            return;
        }
    }

    if (!(D_800c76b0.f214A8 & 1)) {
        if (D_800c76b0.f1825E & 4) {
            *(s16 *)&arg0->f06 = 0x500;
        }
    }

    if (arg3 & 0x40) {
        if (func_8008cce4(arg0->f1AA & 0xFFF) != 0) {
            *(s16 *)&arg0->f06 = 0x200;
            return;
        }
        if (D_800c76b0.f18268 & 0x40) {
            if (func_8008d00c()) {
                *(s16 *)&arg0->f06 = 0x400;
            } else {
                func_80077adc(0x01010001, &arg0->f28);
            }
        }
    }

    {
        s32 sx = D_800c76b0.f18210;
        if ((arg3 & 8) || sx < D_8010dc06) {
            arg0->f66 -= 0x40;
        }
        if ((arg3 & 2) || D_8010dc05 < sx) {
            arg0->f66 += 0x40;
        }
    }

    func_80089d54(arg0, arg1, arg2, 0x200);
}
