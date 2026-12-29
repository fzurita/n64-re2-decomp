typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

typedef struct {
    u8 pad0[0x60];
    s32 f60;
} Sub359ac;

typedef struct {
    u8 pad0[0x1827C];
    Sub359ac *f1827C;
    u8 pad1[4];
    s32 f18284;
    u8 pad2[0x17D4];
    s32 f19A5C;
    u8 pad3[0x7B98];
    s16 f215F8;
    s16 f215FA;
} S_800c76b0;

extern s32 func_80005f4c(u16, s32);
extern S_800c76b0 D_800c76b0;
extern u16 **D_80129dc8;
extern u16 **D_80129dcc;

void func_800359ac(void) {
    u16 **tbl;

    if (D_800c76b0.f19A5C < 0) {
        tbl = D_80129dcc;
    } else {
        tbl = D_80129dc8;
    }
    if (tbl[D_800c76b0.f215F8][D_800c76b0.f215FA] != 0xFFFF) {
        D_800c76b0.f1827C->f60 = D_800c76b0.f18284;
        D_800c76b0.f18284 = func_80005f4c(tbl[D_800c76b0.f215F8][D_800c76b0.f215FA], D_800c76b0.f18284);
    }
}
