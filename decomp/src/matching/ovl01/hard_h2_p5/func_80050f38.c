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
    u8 pad0[0xC];
    s8 fC;
    s8 fD;
    s8 fE;
    u8 padF[0x21];
} S_vtx;

typedef struct {
    S_vtx *vtx;
    u8 pad4[0xA];
    s16 count;
} S_mesh;

typedef struct {
    s32 count;
    u8 pad4[4];
    S_mesh *meshes;
} S_mdl;

typedef struct {
    u32 f0;
    u8 pad4[0x5C];
    s32 f60;
    u8 pad64[0x64];
    S_mdl *fC8;
    u8 padCC[0x64];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    u16 f138;
    u8 pad13A[2];
    s16 f13C;
} S_sub1E8;

typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x58];
    s32 fC0;
    u8 padC4[0x124];
    S_sub1E8 f1E8;
} S_arg0;

extern s32 D_800f9e30;

void func_80050f38(S_arg0 *arg0) {
    S_sub1E8 *sub;
    S_mdl *mdl;
    S_mesh *mesh;
    S_vtx *vtx;
    s32 i;
    s32 j;
    s32 r;
    s32 val;
    u16 tmp;

    *(u32 *)((u8 *)arg0 + 0x1E8) |= 0x4A;
    tmp = arg0->f66;
    sub = &arg0->f1E8;
    sub->f134 = 0;
    sub->f136 = 0;
    sub->f13C = 0;
    sub->f60 = 0x404040;
    do { do { sub->f130 = tmp + 0x800; } while (0); } while (0);
    sub->f138 = 0x8000;
    sub->f132 = -10;
    mdl = sub->fC8;
    mesh = mdl->meshes;
    if (arg0->fC0 == 0 || mesh == NULL) {
        if (mesh != NULL) {
            mdl->meshes = NULL;
        }
    } else {
        i = mdl->count;
        for (;;) {
            i--;
            if (i == -1) {
                return;
            }
            vtx = mesh->vtx;
            j = mesh->count;
            for (;;) {
                if (j == 0) {
                    goto next_mesh;
                }
                r = D_800f9e30 * 0x41C64E6D + 0x3039;
                D_800f9e30 = r;
                val = vtx->fC + ((r >> 16) & 0xF) - 8;
                if (val >= 0x80) val = 0x80;
                else if (val < -0x80) val = -0x80;
                vtx->fC = val;

                r = D_800f9e30 * 0x41C64E6D + 0x3039;
                D_800f9e30 = r;
                val = vtx->fD + ((r >> 16) & 0xF) - 8;
                if (val >= 0x80) val = 0x80;
                else if (val < -0x80) val = -0x80;
                vtx->fD = val;

                r = D_800f9e30 * 0x41C64E6D + 0x3039;
                D_800f9e30 = r;
                val = vtx->fE + ((r >> 16) & 0xF) - 8;
                if (val >= 0x80) val = 0x80;
                else if (val < -0x80) val = -0x80;
                vtx->fE = val;

                vtx++;
                j -= 3;
            }
            return;
        next_mesh:
            mesh++;
        }
    }
}
