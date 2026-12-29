typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct {
    s32 f0;
    u8 pad4[0x1DD];
    s8 f1E1;
    u8 pad1E2[0x186];
} Elem6d2c8;
typedef struct {
    u8 pad[2];
    u8 f2;
} Sub6d2c8;
typedef struct {
    u8 pad0[0x1827C];
    Sub6d2c8 *f1827C;
    u8 pad1[0x220];
    s32 f184A0;
    s32 f184A4;
    u8 pad2[0x1DA0];
    Elem6d2c8 f1A248[32];
} S_800c76b0;
extern S_800c76b0 D_800c76b0;
void func_8006d2c8(void) {
    S_800c76b0 *g = &D_800c76b0;
    Elem6d2c8 *p;
    s32 i;
    g->f184A0 = 0;
    g->f184A4 = 0;
    p = g->f1A248;
    for (i = 32; i != 0; i--) {
        p->f0 = 0;
        p->f1E1 = 0;
        p++;
    }
    for (i = g->f1827C->f2; i != 0; i--) {
    }
}