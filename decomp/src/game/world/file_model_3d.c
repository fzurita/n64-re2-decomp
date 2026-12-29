/* @rodata_f32 0x3f800000=k_filemdl_one_f32 0x42f00000=k_filemdl_scale_120_f32 */
#include "re2_constants.h"

#define FILEMDL_BASE_X_OFS       0x17
#define FILEMDL_SLOT_Y_STEP      0x3E
#define FILEMDL_BASE_Y_OFS       0xDE
#define FILEMDL_BASE_Z_OFS       0xE9
#define FILEMDL_COL2_START_IDX   8U
#define FILEMDL_COL2_OFS_X       (-10)
#define FILEMDL_COL2_OFS_Y       12
#define FILEMDL_COL2_OFS_Z       0xFF
#define FILEMDL_CAROUSEL_RADIUS  0x1AE
#define FILEMDL_ROT_Y_STEP       0x26
#define FILEMDL_POS_Y_STEP       0x26
#define FILEMDL_MODE_ROT_CW      8
#define FILEMDL_MODE_ROT_CCW     9
#define FILEMDL_MODE_MOVE_DOWN   11
#define FILEMDL_MODE_MOVE_UP     12
#define FILEMDL_LIGHT_DIR_SCALE  120.0f
#define FILEMDL_AMBIENT_GRAY     0x7D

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
extern void camutil_noop_d(void);
extern void t64rq_enqueue_static_model(void *);

extern Vec3s k_filemdl_default_rot;
extern Mat32 k_gte_identity_mtx;
extern s16 g_gte_light_dir_mtx[3][3];
extern s16 g_gte_light_col_mtx[3][3];
extern StatFileMenuWork g_stat_work;

void filemdl_transform_and_submit(FileModelWork *model_work, s32 layout_mode, s32 slot_idx) {
    Mat32 rot_mtx = k_gte_identity_mtx;
    Mat32 unused_mtx;
    Vec3s base_pos;
    Vec3s rot_vec;
    s32 trans_pos[3];
    Vec3s offset_vec;
    s32 i, j;
    FileModelLights *lights;
    (void)unused_mtx;

    if (layout_mode == 1) {
        base_pos.x = 0;
        rot_vec.x = 0;
        base_pos.y = 0;
        rot_vec.y = 0;
        base_pos.z = 0;
        rot_vec.z = 0;
        gte_rot_matrix_yxz(&rot_vec, &rot_mtx);
        gte_apply_matrix_asm(&rot_mtx, &base_pos, trans_pos);
        {
            s32 x = base_pos.x - FILEMDL_BASE_X_OFS;
            model_work->pos_x = x - slot_idx;
        }
        model_work->pos_y = (base_pos.y + slot_idx * FILEMDL_SLOT_Y_STEP) - FILEMDL_BASE_Y_OFS;
        model_work->pos_z = base_pos.z + FILEMDL_BASE_Z_OFS;
    } else if (layout_mode == 2) {
        s32 idx;
        base_pos.x = 0;
        rot_vec.x = 0;
        base_pos.y = 0;
        rot_vec.y = 0;
        base_pos.z = 0;
        rot_vec.z = 0;
        gte_rot_matrix_yxz(&rot_vec, &rot_mtx);
        gte_apply_matrix_asm(&rot_mtx, &base_pos, trans_pos);
        offset_vec = k_filemdl_default_rot;
        idx = slot_idx;
        if ((u32)slot_idx >= FILEMDL_COL2_START_IDX) {
            idx = slot_idx - 8;
            offset_vec.x = FILEMDL_COL2_OFS_X;
            offset_vec.y = FILEMDL_COL2_OFS_Y;
            offset_vec.z = FILEMDL_COL2_OFS_Z;
        }
        {
            s32 x = base_pos.x - FILEMDL_BASE_X_OFS;
            s32 y, y2;
            model_work->pos_x = (x - (s16)idx) + offset_vec.x;
            y = base_pos.y + ((s16)idx * FILEMDL_SLOT_Y_STEP);
            y2 = offset_vec.y - FILEMDL_BASE_Y_OFS;
            model_work->pos_y = y + y2;
        }
        model_work->pos_z = base_pos.z + offset_vec.z;
    } else {
        StatFileMenuWork *m = &g_stat_work;
        s32 ang;
        rot_vec.x = 0;
        rot_vec.y = 0;
        rot_vec.z = 0;
        ang = m->carousel_angle + ((m->selected_idx - slot_idx) << 10);
        rot_vec.y = -ang;
        gte_rot_matrix_yxz(&rot_vec, &rot_mtx);
        base_pos.x = FILEMDL_CAROUSEL_RADIUS;
        base_pos.y = 0;
        base_pos.z = 0;
        gte_apply_matrix_asm(&rot_mtx, &base_pos, trans_pos);
        model_work->pos_x = trans_pos[0];
        model_work->pos_y = trans_pos[1];
        model_work->pos_z = trans_pos[2];
        if (m->menu_mode == FILEMDL_MODE_ROT_CW) {
            model_work->rot_y += FILEMDL_ROT_Y_STEP;
        }
        if (m->menu_mode == FILEMDL_MODE_ROT_CCW) {
            model_work->rot_y -= FILEMDL_ROT_Y_STEP;
        }
        if (m->menu_mode == FILEMDL_MODE_MOVE_DOWN) {
            model_work->pos_y += FILEMDL_POS_Y_STEP;
        }
        if (m->menu_mode == FILEMDL_MODE_MOVE_UP) {
            model_work->pos_y -= FILEMDL_POS_Y_STEP;
        }
        if (m->menu_mode < 9U) {
            if (model_work->pos_x >= 0) {
                model_work->pos_x -= (m->slide_step + 2) * 2;
                if (model_work->pos_x <= 0) {
                    model_work->pos_x = 0;
                    goto do_neg;
                }
            } else {
do_neg:
                model_work->pos_x += (m->slide_step + 2) * 2;
                if (model_work->pos_x >= 0) {
                    model_work->pos_x = 0;
                }
            }
        } else {
            model_work->pos_x = 0;
        }
    }

    gte_rot_matrix_yxz(&model_work->rot_x, model_work->mat4);
    gte_comp_matrix_asm(model_work->parent_mtx, model_work->mat4, model_work->mat34);
    gte_mtx_to_n64_mtx(model_work->mat34, model_work->n64_mtx);
    lights = &model_work->lights;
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
            scale = FILEMDL_LIGHT_DIR_SCALE / scale;
        } else {
            scale = 0.0f;
        }
        lights->l[i].dir[0] = (s8)(s32)(scale * fx);
        lights->l[i].dir[1] = (s8)(s32)(scale * fy);
        lights->l[i].dir[2] = (s8)(s32)(scale * fz);
        lights->amb_c[i] = FILEMDL_AMBIENT_GRAY;
        lights->amb_c2[i] = FILEMDL_AMBIENT_GRAY;
        i++;
    }
    lights->num = 3;
    ((void (*)(void *))camutil_noop_d)(model_work->trans_buf);
    model_work->model_gfx = model_work->model_data[2];
    t64rq_enqueue_static_model(&model_work->lights);
}
