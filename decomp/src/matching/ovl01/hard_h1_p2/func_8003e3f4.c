typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f_0x0;
    u8 f_0x1;
    u8 f_0x2;
    u8 f_0x3;
    u8 pad_04[0x14];
    u16 f_0x18;
    u8 pad_1A[0x4];
    u8 f_0x1E;
    u8 pad_1F[0x3];
    u16 f_0x22;
    u8 pad_24[0x8];
    s32 f_0x2C;
    u8 pad_30[0xA];
    u16 f_0x3A;
    u8 pad_3C[0x30];
    s32 f_0x6C;
} Obj3E3F4;

extern u8 func_80033604(void);
extern void func_80038a20(u32, s32, s32, void *);
extern Obj3E3F4 *D_800ebb94;

static inline u32 bit_or(u32 a, u32 b) { return a | b; }
void func_8003e3f4(void) {
    u8 s4 = D_800ebb94->f_0x1E & 0xF8;
    Obj3E3F4 *p;
    u32 id;

    switch (D_800ebb94->f_0x2) {
    case 0:
        D_800ebb94->f_0x18 = 0x8002;
        D_800ebb94->f_0x2 = 1;
        D_800ebb94->f_0x3 = 0x5A;
    case 1:
        p = D_800ebb94;
        if (p->f_0x3 != 0) {
            func_80038a20(bit_or((((u8)(func_80033604() % 3U)) + s4) << 16, D_800ebb94->f_0x3A | 0x26000000), (s16)(D_800ebb94->f_0x22 + ((u8)(func_80033604() % 30U)) * 0x190), D_800ebb94->f_0x6C, &D_800ebb94->f_0x2C);
            func_80038a20(bit_or((((u8)(func_80033604() % 3U)) + s4) << 16, D_800ebb94->f_0x3A | 0x26000000), (s16)(D_800ebb94->f_0x22 + ((u8)(func_80033604() % 30U)) * 0x190), D_800ebb94->f_0x6C, &D_800ebb94->f_0x2C);
            func_80038a20(bit_or((((u8)(func_80033604() % 3U)) + s4) << 16, D_800ebb94->f_0x3A | 0x26000000), (s16)(D_800ebb94->f_0x22 + ((u8)(func_80033604() % 30U)) * 0x190), D_800ebb94->f_0x6C, &D_800ebb94->f_0x2C);
            if (D_800ebb94->f_0x3 < 0x41) {
                D_800ebb94->f_0x3A = (D_800ebb94->f_0x3A * 955) / 1000;
            }
            D_800ebb94->f_0x3--;
        } else {
            p->f_0x1 = 0;
            p->f_0x0 = 0;
            p->f_0x18 = 0;
        }
        break;
    }
}
