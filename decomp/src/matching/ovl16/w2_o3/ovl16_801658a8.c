typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u32 f0;
    u8 f4;
    u8 f5;
    u8 pad6[6];
    u8 fC;
    u8 padD[0x261];
    u8 f26E;
    u8 pad26F[0x46];
    s8 f2B5;
    u8 pad2B6[0xE];
    void *f2C4;
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
} Work;

extern s32 ovl16_80165974();
extern s32 D_800e1130;
extern s32 ovl16_D_801674f8;
extern s32 ovl16_D_80167540;

void ovl16_801658a8(Work *arg0, s32 arg1, s32 arg2) {
    if (arg0->f5 != 0xFF) {
        if (((u32)arg0 << 1) & 1U) { arg0->f5 = 0; }
        arg0->f2CB = arg0->f5;
        arg0->f2C4 = &D_800e1130;
        if (ovl16_D_80167540 == arg0->fC) {
            ovl16_D_80167540 = 0;
        }
        arg0->f5 = 0xFFU;
        arg0->f2B5 = 2;
        ovl16_80165974(arg0);
        if (arg0->f26E != 0) {
            arg0->f0 &= ~0xE;
            arg0->f2C8 &= 0xFD0F;
        }
    }
    ((s32 (*)(Work *, s32, s32)) (&ovl16_D_801674f8)[arg0->f26E])(arg0, arg1, arg2);
}
