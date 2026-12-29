typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad00[0x1C];
    u8 *f1C;
} ScdWork;

typedef struct {
    u8 pad00[8];
    u8 f08;
} UnkBF98;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
} Item4;

typedef struct {
    u8 pad00[0x21818];
    Item4 f21818[16];
} GState;

extern GState D_800c76b0;
extern UnkBF98 D_8012bf98;

s32 func_800727b0(ScdWork *arg0) {
    u8 *p = arg0->f1C;
    u32 val;
    u8 op;
    u32 imm;

    if (D_8012bf98.f08 & 0x80) {
        val = 0;
    } else {
        val = D_800c76b0.f21818[D_8012bf98.f08].f01;
    }
    arg0->f1C += 3;
    op = p[1];
    imm = p[2];
    switch (op) {
    case 0:
        return val == imm;
    case 1:
        return val > imm;
    case 2:
        return val >= imm;
    case 3:
        return val < imm;
    case 4:
        return val <= imm;
    case 5:
        return val != imm;
    case 6:
        return (val & imm) != 0;
    }
    return 1;
}
