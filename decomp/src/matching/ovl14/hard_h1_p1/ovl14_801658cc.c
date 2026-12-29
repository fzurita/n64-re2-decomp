typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { SVECTOR v[4]; } Svec4;
typedef struct { u8 pad0[0x19C74]; s16 unk_19C74; } GlobalC76B0;
typedef struct { u8 pad0[0x2CF]; u8 unk_2CF; u8 pad1[8]; s32 unk_2D8; } Work14;
extern void func_800837d0();
extern s32 ovl14_80168600();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1130;
extern Svec4 ovl14_D_80168820;
static __inline__ void split_cse(s32 flag) { if (flag) { func_800837d0(); } }
void ovl14_801658cc(Work14 *arg0) {
    Svec4 sp20;
    sp20 = ovl14_D_80168820;
    if (!(arg0->unk_2CF & 1)) {
        s32 ang;
        if ((((u32)arg0 << 1) & 1U)) { arg0->unk_2CF = 0; }
        ang = (s16)(D_800c76b0.unk_19C74 * 0x800);
        func_800837d0(ang, &sp20.v[arg0->unk_2CF >> 1], &sp20.v[arg0->unk_2CF >> 1]);
        ovl14_80168600(&D_800e1130, 0, 2, 0x2400, 0, 0, &sp20.v[arg0->unk_2CF >> 1]);
    }
    arg0->unk_2CF += 1;
    if (arg0->unk_2CF == 7) {
        arg0->unk_2D8 = 0;
    }
}
