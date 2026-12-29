typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVEC;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VEC;

typedef struct {
    u8 pad0[8];
    u16 attr;
} ScaData;

typedef struct {
    u8 pad_0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad_1[0x32];
    s16 cdir_y;
    u8 pad_2[0x8];
    s32 f_0x70;
    u8 pad_3[0x192];
    s8 f_0x206;
    u8 f_0x207;
    u8 pad_4[0xB4];
    ScaData *f_0x2BC;
} Work14;

extern s16 func_80032d14(s32, s32, s32, s32);
extern void func_800667d4(VEC *, s32, s32, s32);
extern s32 func_8006a42c(VEC *, ScaData *);
extern s32 func_8006a880(u32, ScaData *);
extern void func_8008383c(s32, s32, s32, SVEC *);
extern ScaData *D_800e1068[];

u32 ovl16_801621c4(Work14 *arg0, s32 arg1) {
    SVEC sv;
    VEC v;
    ScaData **p;
    u32 ret;
    s32 floor;
    s32 dir;

    func_8008383c(arg0->cdir_y, arg0->f_0x70, arg1, &sv);
    arg0->f_0x206 = ((func_80032d14(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00) >> 10;
    v.vx = sv.vx + arg0->x;
    v.vy = sv.vy;
    v.vz = sv.vz + arg0->z;
    ret = 0x80000000;
    floor = 1 << (arg0->y / -1800);
    func_800667d4(&v, 10, floor, 0x200);
    p = D_800e1068;
    if (*p == 0) {
        return 0x40000000;
    }
    func_800667d4(&v, 10, floor, 0x600);
    do {
        if ((*p)->attr & 0x200) {
            dir = func_8006a42c(&v, *p);
            if (*p != arg0->f_0x2BC) {
                arg0->f_0x2BC = *p;
                if ((dir ^ arg0->f_0x207) & 1) {
                    arg0->f_0x2BC = *p;
                    return dir & 0xFF;
                }
            } else {
                if (arg0->f_0x207 & 1) {
                    arg0->z = func_8006a880(arg0->f_0x207, *p++);
                } else {
                    arg0->x = func_8006a880(arg0->f_0x207, *p++);
                }
                continue;
            }
        } else {
            ret |= 0x20000000;
        }
        p++;
    } while (*p != 0);
    return ret;
}
