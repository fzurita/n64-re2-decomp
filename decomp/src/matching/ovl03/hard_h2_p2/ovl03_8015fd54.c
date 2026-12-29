typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef struct { u8 pad[0x18204]; s32 f18204; } S_800c76b0;
typedef struct { u8 pad0[4]; u8 r, g, b; u8 pad7[0x1D]; u8 r2, g2, b2; u8 pad27; } S_80160888;
typedef struct { u8 pad0[0x14]; s16 f14; } S_80160c1c;
extern s32 func_80046f98();
extern S_800c76b0 D_800c76b0;
extern S_80160888 ovl03_D_80160888;
extern S_80160c1c ovl03_D_80160c1c;
void ovl03_8015fd54(void) {
    ovl03_D_80160888.r2 = ovl03_D_80160c1c.f14;
    ovl03_D_80160888.g2 = ovl03_D_80160c1c.f14;
    ovl03_D_80160888.b2 = ovl03_D_80160c1c.f14;
    ovl03_D_80160888.r = ovl03_D_80160c1c.f14;
    ovl03_D_80160888.g = ovl03_D_80160c1c.f14;
    ovl03_D_80160888.b = ovl03_D_80160c1c.f14;
    do {
        if (ovl03_D_80160c1c.f14 > 0) {
            D_800c76b0.f18204 = func_80046f98(D_800c76b0.f18204, &ovl03_D_80160888);
            D_800c76b0.f18204 = func_80046f98(D_800c76b0.f18204, (u8 *)&ovl03_D_80160888 + 0x20);
        }
    } while (0);
}