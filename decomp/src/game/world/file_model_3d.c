/* @rodata_f32 0x3f800000=k_filemdl_one_f32 0x42f00000=k_filemdl_scale_120_f32 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 m[8];
} Mat32;

typedef struct {
    s16 x, y, z;
} Vec3s;

typedef struct {
    u8 col[4];
    u8 colc[4];
    s8 dir[3];
    u8 pad;
    u8 pad2[4];
} Light16;

typedef struct {
    u8 amb_c[4];
    u8 amb_c2[4];
    Light16 l[3];
    s32 num;
} FileModelLights;

typedef struct {
    u8 pad0[4];
    u8 mat4[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad24[0x10];
    u8 mat34[0x14];
    u8 trans_buf[0xC];
    s16 rot_x;
    u16 rot_y;
    u8 pad58[8];
    s32 parent_mtx;
    u8 pad64[4];
    FileModelLights lights;
    u8 padA4[0x10];
    s32 *model_data;
    u8 padB8[0x10];
    s32 model_gfx;
    u8 padCC[4];
    u8 n64_mtx[4];
} FileModelWork;

typedef struct {
    u8 pad0[2];
    u8 menu_mode;
    u8 pad3[0xE];
    s8 selected_idx;
    u8 pad12[0x1C];
    s16 slide_step;
    u16 carousel_angle;
} StatFileMenuWork;

extern f32 sqrtf(f32);
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_mtx_to_n64_mtx(void *, void *);
extern void gte_comp_matrix_asm(s32, void *, void *);
extern void gte_apply_matrix_asm(void *, void *, void *);
extern void camutil_noop_d(void *);
extern void t64rq_enqueue_static_model(void *);

extern Vec3s k_filemdl_default_rot;
extern Mat32 k_gte_identity_mtx;
extern s16 g_gte_light_dir_mtx[3][3];
extern s16 g_gte_light_col_mtx[3][3];
extern StatFileMenuWork g_stat_work;

void filemdl_transform_and_submit(FileModelWork *arg0, s32 arg1, s32 arg2) {
    Mat32 sp10 = k_gte_identity_mtx;
    Mat32 sp30;
    Vec3s sp50;
    Vec3s sp58;
    s32 sp60[3];
    Vec3s sp70;
    s32 i, j;
    FileModelLights *lights;
    (void)sp30;

    if (arg1 == 1) {
        sp50.x = 0;
        sp58.x = 0;
        sp50.y = 0;
        sp58.y = 0;
        sp50.z = 0;
        sp58.z = 0;
        gte_rot_matrix_yxz(&sp58, &sp10);
        gte_apply_matrix_asm(&sp10, &sp50, sp60);
        {
            s32 x = sp50.x - 0x17;
            arg0->pos_x = x - arg2;
        }
        arg0->pos_y = (sp50.y + arg2 * 0x3E) - 0xDE;
        arg0->pos_z = sp50.z + 0xE9;
    } else if (arg1 == 2) {
        s32 idx;
        sp50.x = 0;
        sp58.x = 0;
        sp50.y = 0;
        sp58.y = 0;
        sp50.z = 0;
        sp58.z = 0;
        gte_rot_matrix_yxz(&sp58, &sp10);
        gte_apply_matrix_asm(&sp10, &sp50, sp60);
        sp70 = k_filemdl_default_rot;
        idx = arg2;
        if ((u32)arg2 >= 8U) {
            idx = arg2 - 8;
            sp70.x = -0xA;
            sp70.y = 0xC;
            sp70.z = 0xFF;
        }
        {
            s32 x = sp50.x - 0x17;
            s32 y, y2;
            arg0->pos_x = (x - (s16)idx) + sp70.x;
            y = sp50.y + ((s16)idx * 0x3E);
            y2 = sp70.y - 0xDE;
            arg0->pos_y = y + y2;
        }
        arg0->pos_z = sp50.z + sp70.z;
    } else {
        StatFileMenuWork *m = &g_stat_work;
        s32 ang;
        sp58.x = 0;
        sp58.y = 0;
        sp58.z = 0;
        ang = m->carousel_angle + ((m->selected_idx - arg2) << 10);
        sp58.y = -ang;
        gte_rot_matrix_yxz(&sp58, &sp10);
        sp50.x = 0x1AE;
        sp50.y = 0;
        sp50.z = 0;
        gte_apply_matrix_asm(&sp10, &sp50, sp60);
        arg0->pos_x = sp60[0];
        arg0->pos_y = sp60[1];
        arg0->pos_z = sp60[2];
        if (m->menu_mode == 8) {
            arg0->rot_y += 0x26;
        }
        if (m->menu_mode == 9) {
            arg0->rot_y -= 0x26;
        }
        if (m->menu_mode == 0xB) {
            arg0->pos_y += 0x26;
        }
        if (m->menu_mode == 0xC) {
            arg0->pos_y -= 0x26;
        }
        if (m->menu_mode < 9U) {
            if (arg0->pos_x >= 0) {
                arg0->pos_x -= (m->slide_step + 2) * 2;
                if (arg0->pos_x <= 0) {
                    arg0->pos_x = 0;
                    goto do_neg;
                }
            } else {
do_neg:
                arg0->pos_x += (m->slide_step + 2) * 2;
                if (arg0->pos_x >= 0) {
                    arg0->pos_x = 0;
                }
            }
        } else {
            arg0->pos_x = 0;
        }
    }

    gte_rot_matrix_yxz(&arg0->rot_x, arg0->mat4);
    gte_comp_matrix_asm(arg0->parent_mtx, arg0->mat4, arg0->mat34);
    gte_mtx_to_n64_mtx(arg0->mat34, arg0->n64_mtx);
    lights = &arg0->lights;
    i = 0;
    while (1) {
        f32 fx, fy, fz, scale;
        if (i >= 3) {
            break;
        }
        for (j = 0; j < 3; j++) {
            lights->l[i].dir[j] = (u16)g_gte_light_dir_mtx[j][i] >> 8;
            lights->l[i].col[j] = (u16)g_gte_light_col_mtx[j][i] >> 4;
            lights->l[i].colc[j] = (u16)g_gte_light_col_mtx[j][i] >> 4;
        }
        fx = (f32)g_gte_light_dir_mtx[0][i];
        fy = (f32)g_gte_light_dir_mtx[1][i];
        fz = (f32)g_gte_light_dir_mtx[2][i];
        scale = sqrtf(fx * fx + fy * fy + fz * fz);
        if (scale > 1.0f) {
            scale = 120.0f / scale;
        } else {
            scale = 0.0f;
        }
        lights->l[i].dir[0] = (s8)(s32)(scale * fx);
        lights->l[i].dir[1] = (s8)(s32)(scale * fy);
        lights->l[i].dir[2] = (s8)(s32)(scale * fz);
        lights->amb_c[i] = 0x7D;
        lights->amb_c2[i] = 0x7D;
        i++;
    }
    lights->num = 3;
    camutil_noop_d(arg0->trans_buf);
    arg0->model_gfx = arg0->model_data[2];
    t64rq_enqueue_static_model(&arg0->lights);
}
