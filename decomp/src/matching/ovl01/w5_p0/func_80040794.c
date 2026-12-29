typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct { u8 pad_0[2]; u8 f_0x2; u8 pad_end[5]; } Elem40794;
typedef struct {
    u8 f_0x0; u8 f_0x1; u8 pad2[7]; s8 f_0x9; u8 padA[4]; s16 f_0xE;
    u8 pad10[0x10]; u8 f_0x20; u8 f_0x21; u8 pad22[0x12];
    s16 f_0x34; s16 f_0x36; s16 f_0x38; u8 pad3A[0x36]; Elem40794 *f_0x70;
} S_800ebb94;
extern s32 func_80069f1c(s32 *, s32, s32, s32);
extern s32 func_80074d64(s32, s32);
extern S_800ebb94 *D_800ebb94;
void func_80040794(void) {
    s32 sp10[3];
    s32 var_a1;
    u8 *tab;
    var_a1 = func_80074d64(D_800ebb94->f_0x34, D_800ebb94->f_0x38);
    if (var_a1 != 0 && var_a1 < D_800ebb94->f_0x36) {
        S_800ebb94 *p1, *p2;
        u32 off;
        D_800ebb94->f_0x21 = 8;
        off = D_800ebb94->f_0x21 * 8;
        tab = (u8 *)D_800ebb94->f_0x70;
        tab += off;
        D_800ebb94->f_0x20 = tab[2];
        p1 = D_800ebb94; p1->f_0x1 = 0; p1->f_0x0 = 0;
        p2 = D_800ebb94; p2->f_0x9 = 0; p2->f_0xE = 0;
        D_800ebb94->f_0x36 = var_a1;
        return;
    }
    sp10[0] = D_800ebb94->f_0x34;
    sp10[1] = D_800ebb94->f_0x36;
    sp10[2] = D_800ebb94->f_0x38;
    var_a1 = func_80069f1c(sp10, 2, 0x2000, 1);
    if (var_a1 < D_800ebb94->f_0x36) {
        S_800ebb94 *p1, *p2;
        u32 off;
        D_800ebb94->f_0x21 = 8;
        off = D_800ebb94->f_0x21 * 8;
        tab = (u8 *)D_800ebb94->f_0x70;
        tab += off;
        D_800ebb94->f_0x20 = tab[2];
        p1 = D_800ebb94; p1->f_0x1 = 0; p1->f_0x0 = 0;
        p2 = D_800ebb94; p2->f_0x9 = 0; p2->f_0xE = 0;
        D_800ebb94->f_0x36 = var_a1;
    }
}
