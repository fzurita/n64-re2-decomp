/* @rodata_f32 0x3f800000=D_800b8a10 0x47800000=D_800b8a14 */
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 m[4][3];
} Mtx43;

typedef struct {
    u32 i[4][2];
    u32 f[4][2];
} MtxL;

extern s32 D_800efc40;

#define FTOFIX32(x) ((s32)((x) * 65536.0f))

void func_80049b94(Mtx43 *mf, MtxL *ml, s32 flag) {
    f32 scale;
    s32 e1, e2;

    scale = 1.0f / (f32)(1 << D_800efc40);

    e1 = FTOFIX32(mf->m[0][0] * scale);
    e2 = FTOFIX32(mf->m[0][1] * scale);
    ml->i[0][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
    ml->f[0][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = FTOFIX32(mf->m[0][2] * scale);
    ml->i[0][1] = (e1 & 0xFFFF0000);
    ml->f[0][1] = ((e1 << 16) & 0xFFFF0000);

    e1 = FTOFIX32(mf->m[1][0] * scale);
    e2 = FTOFIX32(mf->m[1][1] * scale);
    ml->i[1][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
    ml->f[1][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = FTOFIX32(mf->m[1][2] * scale);
    ml->i[1][1] = (e1 & 0xFFFF0000);
    ml->f[1][1] = ((e1 << 16) & 0xFFFF0000);

    e1 = FTOFIX32(mf->m[2][0] * scale);
    e2 = FTOFIX32(mf->m[2][1] * scale);
    ml->i[2][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
    ml->f[2][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
    e1 = FTOFIX32(mf->m[2][2] * scale);
    ml->i[2][1] = (e1 & 0xFFFF0000);
    ml->f[2][1] = ((e1 << 16) & 0xFFFF0000);

    if (flag != 0) {
        e1 = FTOFIX32(mf->m[3][0] * scale);
        e2 = FTOFIX32(mf->m[3][1] * scale);
        ml->i[3][0] = (e1 & 0xFFFF0000) | (((u32)e2 >> 16) & 0xFFFF);
        ml->f[3][0] = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
        e1 = FTOFIX32(mf->m[3][2] * scale);
        ml->i[3][1] = (e1 & 0xFFFF0000) | 1;
        ml->f[3][1] = ((e1 << 16) & 0xFFFF0000);
    }
}
