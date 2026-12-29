typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct Work16 Work16;

struct Work16 {
    u8 pad0[4];
    union {
        u32 w;
        u8 b[4];
    } rno;
    u8 pad8[0x22];
    s16 pos_x;
    u8 pad2C[6];
    s16 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x18A];
    s16 hp;
    u8 pad1F4[0x98];
    u32 dist;
    u8 pad290[0x25];
    u8 f2B5;
    u8 pad2B6[0xE];
    Work16 *target;
    u16 flags;
    u8 f2CA;
};

extern s32 func_80032d14(s16, s16, s16, s16);
extern u32 func_80033604(void);
extern u32 func_80036ea0(u32, u32, u32, u32);
extern void (*ovl16_D_80167498[])(Work16 *, s32, s32);

void ovl16_80165528(Work16 *arg0, s32 arg1, s32 arg2) {
    Work16 *target;
    s16 ang;
    s32 dir;

    target = arg0->target;
    if (target->hp < 0 || arg0->rno.b[0] == 7) {
        arg0->rno.w = 0x010E0000;
    } else {
        ang = (func_80032d14(arg0->pos_x, arg0->pos_z, target->pos_x, target->pos_z) - arg0->rot_y) & 0xFFF;
        if (ang >= 0x801) {
            ang = 0x1000 - ang;
        }
        dir = func_80036ea0(ang, 0x100, 0x200, 0x600);
        switch (func_80036ea0(arg0->dist, 2500, 4500, 6500)) {
        case 0:
            switch ((s16)dir) {
            case 0:
                if (arg0->f2CA != 0) {
                    arg0->rno.w = 0x01060000;
                } else if (func_80033604() & 1) {
                    arg0->rno.w = 0x01060000;
                } else {
                    arg0->rno.w = 0x01090000;
                }
                break;
            case 1:
                if (arg0->f2CA != 0) {
                    arg0->rno.w = 0x01060000;
                } else if (func_80033604() & 3) {
                    arg0->rno.w = 0x01060000;
                } else {
                    arg0->rno.w = 0x01090000;
                }
                break;
            case 2:
            case 3:
                if (arg0->f2CA != 0) {
                    arg0->rno.w = 0x01060000;
                } else if (func_80033604() & 3) {
                    arg0->rno.w = 0x01020000;
                } else {
                    arg0->rno.w = 0x01090000;
                }
                break;
            }
            break;
        case 1:
            switch ((s16)dir) {
            case 0:
                if (arg0->f2CA != 0) {
                    arg0->rno.w = 0x01130000;
                } else {
                    arg0->rno.w = 0x01080000;
                }
                break;
            case 1:
                if (arg0->f2CA == 0) {
                    arg0->rno.w = 0x01080000;
                } else if (func_80033604() & 1) {
                    arg0->rno.w = 0x01060000;
                } else {
                    arg0->rno.w = 0x01130000;
                }
                break;
            case 2:
            case 3:
                arg0->rno.w = 0x01020000;
                break;
            }
            break;
        case 2:
            switch ((s16)dir) {
            case 0:
                if (arg0->flags & 1) {
                    arg0->rno.w = 0x01130000;
                } else if (!(func_80033604() & 2)) {
                    arg0->rno.w = 0x01130000;
                } else if ((func_80033604() & 7) < 6) {
                    arg0->rno.w = 0x010A0000;
                } else {
                    arg0->rno.w = 0x01080000;
                }
                break;
            case 1:
                if (!(func_80033604() & 3)) {
                    arg0->rno.w = 0x01020000;
                } else if (!(func_80033604() & 1)) {
                    arg0->rno.w = 0x01130000;
                } else if (arg0->target->hp < 101) {
                    arg0->rno.w = 0x010A0000;
                } else {
                    arg0->rno.w = 0x01130000;
                }
                break;
            case 2:
            case 3:
                arg0->rno.w = 0x01060000;
                break;
            }
            break;
        case 3:
            if (arg0->dist < 10000 || arg0->f2B5 != 2) {
                arg0->f2B5 = 2;
                switch ((s16)dir) {
                case 0:
                case 1:
                case 2:
                    if ((func_80033604() & 7) < 5) {
                        arg0->rno.w = 0x010A0000;
                    } else {
                        arg0->rno.w = 0x01140000;
                    }
                    break;
                case 3:
                    arg0->rno.w = 0x010C0000;
                    break;
                }
            } else {
                arg0->rno.w = 0x010C0000;
            }
            break;
        }
    }
    if (arg0->rno.b[1] != 15) {
        ovl16_D_80167498[arg0->rno.b[1]](arg0, arg1, arg2);
    }
    arg0->flags &= ~1;
}
