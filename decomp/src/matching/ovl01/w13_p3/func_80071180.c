typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f00;
    u8 f01;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
} Cmd71180;

typedef struct {
    u8 pad0[0x1C];
    Cmd71180 *cmd;
} Scr71180;

typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x334];
} Ent71180;

typedef struct {
    u8 pad0[0x19D38];
    Ent71180 *ptrs[34];
} Global71180;

extern Global71180 D_800c76b0;
extern Ent71180 D_800e18f8[];
extern void func_80077adc(u32, s32 *);

s32 func_80071180(Scr71180 *arg0) {
    s32 pos[3];
    Cmd71180 *cmd;
    Ent71180 *ent;
    s32 x, y, z;
    u8 a3;
    s32 a2;
    s32 a1;

    cmd = arg0->cmd;
    a1 = cmd->f04;
    a3 = cmd->f01;
    a2 = cmd->f02;
    switch ((u32)a1 >> 8) {
    case 0:
        z = y = x = 0;
        goto set_pos;
    case 1:
        ent = D_800c76b0.ptrs[0];
        break;
    case 2:
        ent = D_800c76b0.ptrs[1];
        break;
    case 3:
        ent = D_800c76b0.ptrs[(a1 & 0xFF) + 2];
        break;
    case 4:
        ent = &D_800e18f8[a1 & 0xFF];
        break;
    }
    x = ent->x;
    y = ent->y;
    z = ent->z;
set_pos:
    pos[0] = cmd->f06 + x;
    pos[1] = cmd->f08 + y;
    pos[2] = cmd->f0A + z;
    func_80077adc(((u32)a3 << 24) | (((u32)a2 >> 8) << 16) | (a2 & 0xFF), pos);
    arg0->cmd = cmd + 1;
    return 1;
}
