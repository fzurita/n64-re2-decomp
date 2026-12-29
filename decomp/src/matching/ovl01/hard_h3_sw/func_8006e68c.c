typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct { u8 pad00[0x1C]; u8 *f1C; } ScdWork;
typedef struct { u8 op; u8 pad; u16 f2; s16 f4; } ScdOp;
typedef struct { u8 pad00[0x1C]; ScdOp *f1C; } ScdWork2;
extern s16 D_800e8c78[];

s32 func_8006e68c(ScdWork *arg0) {
    u8 *p = arg0->f1C;
    u32 t = *(u16 *)(p + 2);
    s32 imm = *(s16 *)(p + 4);
    s32 idx;
    s32 val;
    arg0->f1C = p + 6;
    idx = t >> 8;
    val = D_800e8c78[idx];

    switch (t & 0xFF) {
    case 0: return val == imm;
    case 1: return val > imm;
    case 2: return val >= imm;
    case 3: return val < imm;
    case 4: return val <= imm;
    case 5: return val != imm;
    case 6: return (val & imm) != 0;
    }
}
