typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad[0x28];
    s32 x;
    s32 y;
    s32 z;
} Ent734b0;

typedef struct {
    u8 pad[0x19D38];
    Ent734b0 *ents[16];
} G800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
} Cmd734b0;

typedef struct {
    u8 pad[0x1C];
    Cmd734b0 *f1c;
} Arg734b0;

extern s32 func_8006ab40(s32 *, s32 *, u32, u32);
extern G800c76b0 D_800c76b0;

s32 func_800734b0(Arg734b0 *arg0) {
    s32 sp10[3];
    s32 sp20[3];
    Cmd734b0 *cmd = arg0->f1c;
    s32 i1 = cmd->f1;
    s32 i2 = cmd->f2;

    sp10[0] = D_800c76b0.ents[i1]->x;
    sp10[1] = D_800c76b0.ents[i1]->y;
    sp10[2] = D_800c76b0.ents[i1]->z;
    sp20[0] = D_800c76b0.ents[i2]->x;
    sp20[1] = D_800c76b0.ents[i2]->y;
    sp20[2] = D_800c76b0.ents[i2]->z;
    arg0->f1c = (Cmd734b0 *)((u8 *)arg0->f1c + 6);
    return func_8006ab40(sp10, sp20, cmd->f4, cmd->f3) == 0;
}
