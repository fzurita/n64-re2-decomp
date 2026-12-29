typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 f00;
    s32 f04;
    u16 m[3][3];
    s16 pad1A;
    s32 f1C;
    s32 f20;
    s32 f24;
    s16 f28;
    s16 f2A;
    s16 f2C;
    u8 pad2E[0xA];
    MATRIX mat;
    s32 f58;
    s16 f5C;
    s16 pad5E;
    s32 f60;
    void *f64;
    u8 pad68[0xA8];
    s8 f110;
    u8 pad111[0x1B];
    void *f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part8940c;

typedef struct {
    u8 pad0[0x14];
    u8 f14[0x5C];
    void *f70;
    u8 pad74[0x12F];
    u8 f1A3;
    u8 pad1A4[0x14];
    MATRIX mat;
    s32 f1D8;
    s16 f1DC;
    u8 pad1DE[0x56];
    Part8940c *f234;
} Obj8940c;

typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    s16 f08[1];
} Arg1_8940c;

extern MATRIX D_800e9028;
extern u16 D_800e9048[3][3];

void func_8008940c(Obj8940c *arg0, Arg1_8940c *arg1) {
    u8 pad_stack[0x110];
    s32 i, j, k;
    s32 idx;
    Part8940c *part;
    Part8940c *base_part;
    u32 *tree;
    u32 *tree_base;
    s32 n_parts;
    u32 n_tree;
    s16 *pos;
    s32 part_id;

    idx = part_id = 0;
    n_parts = arg0->f1A3;
    part = arg0->f234;
    n_tree = arg1->f06;
    tree = (u32 *)((u8 *)arg1 + (arg1->f02 & 0xFFFC));
    part->f64 = arg0->f14;
    base_part = part;
    pos = arg1->f08;
    part->f12C = arg0;
    arg0->f1D8 = 0;
    arg0->f1DC = 0;
    arg0->mat = D_800e9028;
    arg0->f70 = &arg0->mat;
    tree_base = tree;
    while (--n_parts != -1) {
        u16 *dst_row;
        u16 *src_row;
        part->mat = D_800e9028;
        dst_row = &part->m[0][0];
        i = 2;
        src_row = &D_800e9048[0][0];
        do {
            u16 *dst_p = dst_row;
            u16 *src_p;
            j = 2;
            src_p = src_row;
            do {
                *dst_p++ = *src_p++;
            } while (--j != -1);
            dst_row += 3;
            src_row += 3;
        } while (--i != -1);
        part->f60 = 0x808080;
        part->f04 = 0;
        part->f58 = 0;
        part->f5C = 0;
        part->f130 = 0;
        part->f132 = 0;
        part->f134 = 0;
        part->f136 = 0;
        part->f138 = 0;
        part->f13A = 0;
        part->f00 = 1;
        *(s16 *)&part->mat.t[0] = 0;
        part->f110 = part_id;
        part->f28 = part->f1C = pos[idx ^ 1];
        part->f2A = part->f20 = pos[(idx + 1) ^ 1];
        part->f2C = part->f24 = pos[(idx + 2) ^ 1];
        idx += 3;
        if (n_tree != 0) {
            u32 entry = *tree;
            u8 *ch = (u8 *)tree_base + (entry >> 16);
            k = entry & 0xFFFF;
            for (k--; k != -1; k--) {
                u8 *p = (u8 *)((u32)ch ^ 3);
                ch++;
                base_part[*p].f64 = &part->mat;
                base_part[*p].f12C = part;
            }
            tree++;
            n_tree--;
        } else {
            part->f64 = &D_800e9028;
            part->f12C = 0;
        }
        part++;
        part_id++;
    }
}
