typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
typedef struct { u8 pad0[3]; s8 f3; u8 pad4[6]; s16 fA; void *fC; u8 pad10[4]; } Spr20;
extern void func_8004786c(Spr20 *, s32, s32, s32);
extern void func_800478ac(Spr20 *, u16, s32);
extern void func_800479bc(Spr20 *, s32, s32);
extern void func_800479c8(s32, void *, s32, s32);
extern void func_8006c070(s32);
extern u8 *D_800c52dc; extern s32 D_80112784; extern s32 D_8012f5bc;
void func_80098a04(s32 arg0) {
    Spr20 *p; s32 i, j;
    if (D_80112784 != 0) func_8006c070(0);
    p = (Spr20 *)(D_800c52dc + 0x3F800);
    i = 2;
    func_800479c8((arg0 + 7) & ~7, &D_8012f5bc, 0x15C2, 0);
    do {
        i--;
        j = 2;
        do {
            func_8004786c(p, 0x80, 0x80, 0x80);
            func_800478ac(p, (i + 6) * 8, 0);
            func_800479bc(p, 8, 8);
            p->fA = 0; p->f3 = 0; p->fC = &D_8012f5bc;
            p++; j--;
        } while (j != 0);
    } while (i != 0);
}