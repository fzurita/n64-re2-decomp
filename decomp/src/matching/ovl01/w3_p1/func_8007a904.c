typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
typedef struct {
    s32 f00;
    u8 pad04[0xA4];
    s32 fa8; s32 fac; s32 fb0; s32 fb4;
    u8 padb8[0xC];
    u16 fc4; u16 fc6; s32 fc8; s32 fcc;
    u8 padd0[0x178 - 0xD0];
} S7aElem;
typedef struct {
    u8 pad0[0x1AA];
    u16 f1aa;
    u8 pad1ac[0x88];
    S7aElem *f234;
} S7aArg;
extern s32 func_8008794c();
void func_8007a904(S7aArg *arg0) {
    if (arg0->f1aa & 0x100) {
        S7aElem *arr = arg0->f234;
        S7aElem *src = &arr[16];
        S7aElem *dst = &arr[1];
        arg0->f1aa &= 0xFEFF;
        dst->fa8 = src->fa8;
        dst->fac = src->fac;
        dst->fb0 = src->fb0;
        dst->fb4 = src->fb4;
        dst->fc4 = src->fc4;
        dst->fc6 = src->fc6;
        dst->fcc = src->fcc;
        dst->fc8 = src->fc8;
        if (((u32)dst << 1) & 1U) { dst->f00 = 0; }
        arr[16].f00 = 0;
        arg0->f234[2].f00 = 0;
        arg0->f234[3].f00 = 0;
        arg0->f234[4].f00 = 0;
        arg0->f234[5].f00 = 0;
        do { arg0->f234[6].f00 = 0; } while (0);
        arg0->f234[7].f00 = 0;
        func_8008794c(arg0, &arg0->f234[8], 1);
        func_8008794c(arg0, &arg0->f234[0], 1);
        func_8008794c(arg0, &arg0->f234[9], 1);
        func_8008794c(arg0, &arg0->f234[10], 1);
        func_8008794c(arg0, &arg0->f234[12], 1);
        func_8008794c(arg0, &arg0->f234[13], 1);
    }
}