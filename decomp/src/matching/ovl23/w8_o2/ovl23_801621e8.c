typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    u32 flags;
    u8 pad04[0x48];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad00[0x1A2];
    u8 f1A2;
    u8 pad1A3[0x91];
    Part *parts;
} Work;

typedef struct {
    u16 id;
    u8 pad[18];
} Entry20;

extern s32 func_800667d4(VECTOR *, s32, s32, s32);
extern void ovl23_80163068(Work *, u16, s32, s32, s32);
extern Entry20 ovl23_D_801662e0[];

void ovl23_801621e8(Work *arg0, s16 arg1, s16 arg2) {
    s32 pad[2];
    VECTOR v;
    u32 i;
    Part *p;

    for (i = 0; i < 15; i++) {
        s32 x = arg1 + 14547;
        s32 z = arg2 + 14636;
        p = &arg0->parts[ovl23_D_801662e0[i].id];
        p->f4C = x + p->f4C;
        p->f54 = z + p->f54;
        v.vx = p->f4C;
        v.vy = 0;
        v.vz = p->f54;
        if (func_800667d4(&v, 0, 1 << arg0->f1A2, 0x400) != 0) {
            p->flags = 0;
        }
        ovl23_80163068(arg0, ovl23_D_801662e0[i].id, 0x40, 0x40, 0x40);
    }
}
