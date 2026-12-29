typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad00[0xD];
    u8 f0D;
    u8 pad0E[0x1D2];
    s16 f1E0;
    u8 pad1E2[0xAA];
    u32 f28C;
    u8 pad290[0x28];
    u8 f2B8;
    u8 pad2B9;
    u8 f2BA;
    s8 f2BB;
    s8 f2BC;
    u8 pad2BD[7];
    union {
        u32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
    } f2C4;
} Work;

typedef struct {
    u8 pad00[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x19AA8 - 0x19A7A];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19C72 - 0x19AB4];
    s16 f19C72;
} GState;

extern s32 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern s8 func_80065628(void);
extern void ovl13_80165c68(Work *, s32);
extern GState D_800c76b0;

void ovl13_80165da8(Work *arg0) {
    if (D_800c76b0.f19C72 < 0) {
        return;
    }
    if ((arg0->f2C4.w & 0xA) == 0xA) {
        ovl13_80165c68(arg0, 0xD);
        arg0->f2B8 = 0;
        arg0->f2C4.h.h2 &= ~0x48;
        return;
    }
    if (arg0->f2B8 != 0) {
        arg0->f2B8--;
        return;
    }
    if (arg0->f28C > 0x384U && arg0->f28C < 0x1C20U &&
        !(D_800c76b0.f19A78 & 1) && (arg0->f2C4.h.h2 & 2) &&
        func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100) == 0) {
        D_800c76b0.f19A78 |= 1;
        arg0->f2C4.h.h2 |= 4;
        if (!(func_80033604() & 0xF)) {
            ovl13_80165c68(arg0, 0xB);
        } else {
            ovl13_80165c68(arg0, 0xD);
        }
        return;
    }
    if (arg0->f0D == 0) {
        if (arg0->f2BA == 0) {
            if (arg0->f1E0 >= 0xE7 && !(D_800c76b0.f19A78 & 1) &&
                func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100) == 0) {
                ovl13_80165c68(arg0, 0xC);
            }
        }
        if (arg0->f2BA >= 0xBU) {
            ovl13_80165c68(arg0, 8);
            arg0->f2BC = func_80033604() & 0x7F;
            arg0->f2BB = func_80065628();
        }
        if (arg0->f1E0 >= 0x65) {
            arg0->f1E0 -= 4;
        }
        arg0->f2BA++;
    } else {
        arg0->f2BA = 0;
    }
}
