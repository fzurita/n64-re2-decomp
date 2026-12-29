
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0x390]; s16 *unk390; } S;
extern S D_8010b328; extern s32 D_80139b30;
extern s32 func_80007450(); extern s32 func_8000dcb0();
void func_8004cdd4(void) {
    S *p = &D_8010b328;
    *p->unk390 = 0;
    func_80007450(&D_80139b30, (((u32)p << 1) & 1U), 0);
    func_8000dcb0(0);
}
