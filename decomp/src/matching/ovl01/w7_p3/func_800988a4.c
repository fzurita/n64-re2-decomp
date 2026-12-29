typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
typedef struct { u8 pad0[0x18204]; s32 f18204; u8 pad18208[0x330]; u8 f18538; } S_800c76b0;
typedef struct { u8 pad0[0x4C]; s16 f4C; s16 f4E; } S_8012bf98;
typedef struct { u8 pad0[0x14]; } Spr20;
extern s32 func_80043988(s32, Spr20 *, s32, s32);
extern void func_800478b8(Spr20 *, u16, u16);
extern void func_800479bc(Spr20 *, u16, u16);
extern u8 *D_800c52dc; extern S_800c76b0 D_800c76b0; extern S_8012bf98 D_8012bf98;
extern u8 D_8012bf9a; extern s16 D_8012fe54; extern s16 D_8012fe56; extern u16 D_8012fe58; extern u16 D_8012fe5a;
void func_800988a4(s32 arg0) {
    Spr20 *spr0 = (Spr20 *)(D_800c52dc + 0x3FB00);
    Spr20 *spr1 = (Spr20 *)(D_800c52dc + 0x3F800);
    s32 x1 = D_8012bf98.f4C + D_8012fe54;
    s32 y1 = D_8012bf98.f4E + D_8012fe56;
    u16 y0 = D_8012bf98.f4E;
    u16 x0;
    if (D_800c76b0.f18538 != 0) spr0++;
    x0 = D_8012bf98.f4C;
    if (arg0 != 0) {
        func_800478b8(spr0, x0 + 0x10, y0 + 0xA);
    } else {
        func_800478b8(spr0, x0 + 0x32, y0 + 0xA);
    }
    D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, spr0, 0, 0);
    if (arg0 != 0) {
        if (D_800c76b0.f18538 != 0) spr1++;
        func_800478b8(spr1, x1, y1);
        func_800479bc(spr1, D_8012fe58, D_8012fe5a);
        if (D_8012bf9a == 2) D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, spr1, 0x70, 0x48);
    }
}