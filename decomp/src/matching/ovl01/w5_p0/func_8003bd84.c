typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef struct {
    u8 pad0[3]; u8 f3; u8 pad4[0x14]; u16 f18; u8 pad1A[6]; u8 f20; u8 f21; u8 pad22[0x4E]; u8 *f70;
} S_800ebb94;
extern u32 func_80033604(void);
extern S_800ebb94 *D_800ebb94;
void func_8003bd84(void) {
    if (D_800ebb94->f3 != 0) {
        S_800ebb94 *p;
        D_800ebb94->f3--;
        p = D_800ebb94;
        if (p->f21 == 0x12) {
            u32 off;
            p->f21 = 0xB;
            p->f18 = 0x8000;
            off = D_800ebb94->f21 * 8;
            D_800ebb94->f20 = *(u8 *)(D_800ebb94->f70 + off + 2);
        }
    } else {
        D_800ebb94->f18 = 0xB803;
        D_800ebb94->f3 = ((func_80033604() & 0xFF) % 30U) + 0x3C;
    }
}
