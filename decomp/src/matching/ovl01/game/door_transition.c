/* Merged Pure-C TU: ovl01/game/ovl01_mod_190 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s32 f00;
    s32 f04[3];
    s32 f10[4];
} InitVecs;
typedef struct {
    u8 pad0[0xC];
    u8 f0C;
    u8 f0D;
} DoorInfo;
typedef struct {
    u8 pad0[0x184A8];
    DoorInfo *f184A8;
    u8 pad184AC[0x1590];
    u32 f19A3C;
    u8 pad19A40[0x7BA0];
    s16 f215E0;
    s16 f215E2;
    s16 f215E4;
    s16 f215E6;
} GlobalC76B0;
typedef struct {
    u8 pad0[8];
    s32 f008;
    s32 f00C;
    s32 f010;
    u8 pad014[0x216];
    s16 f22A;
    u8 pad22C[0x18];
    s16 f244;
    u8 pad246[2];
    s32 f248;
    u8 pad24C[0x3C];
    s32 f288;
    s32 f28C;
    u8 pad290[4];
    u8 *f294;
    u8 pad298[0x14];
    s32 f2AC;
} MovieCtx;
typedef struct {
    u8 pad0[1];
    s8 f01;
    s8 f02;
    s8 f03;
    s8 f04;
    u8 pad5[3];
    s8 f08;
    u8 pad9[0x16B];
} Struct113AD0Elem;
typedef struct {
    Struct113AD0Elem arr[14];
    u8 pad1458[4];
    u8 *f145C;
} Global113AD0;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
} S_c76b0;
typedef struct {
    u8 pad0[0x200];
    Gfx *gdl;
} S_df6b0;
typedef struct {
    u8 pad0[0x15E6];
    s16 f15E6;
} S_e76b0;
typedef struct {
    u8 pad0[0xE89];
    u8 fE89;
} S_113ad0;
typedef struct {
    u8 pad0[0x1E0];
    u16 f1E0;
} S_2118;
typedef struct {
    u8 pad0[0x22A];
    u16 f22A;
} S_a430;
typedef struct {
    u8 f00;
    u8 f01;
    s8 f02;
    u8 f03;
    s8 f04[4];
    u8 pad08[0x14];
    u8 *f1C;
    u8 pad20[0x120];
    u8 **f140;
    u8 pad144[0x30];
} ScriptCtx;
typedef struct {
    ScriptCtx ctx[14];
    u8 pad1458[4];
    u32 f145C;
    u8 pad1460[4];
    u8 f1464;
} Global113AD0_u3;
typedef struct { u8 pad[0x19A3C]; u32 f19a3c; } S_c76b0_u4;
typedef struct {
    s32 f0;
    u8 pad4[0x10];
    u8 f14[0x30];
    u8 f44[0x20];
    u8 f64[0xC];
    s32 f70;
    u8 pad74[4];
    u8 f78[0x68];
    u8 fE0[0x108];
} Obj1E8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_80124830;
typedef struct {
    u8 col[4];
    u8 colc[4];
    s8 dir[4];
    u32 pad;
} Light9bb70;
typedef struct {
    u8 a_col[4];
    u8 a_colc[4];
    Light9bb70 l[3];
    s32 num;
} Lights9bb70;
typedef struct {
    u8 pad0[8];
    u8 *f8;
} Sub9bb70;
typedef struct {
    u8 pad0[0x78];
    Lights9bb70 lights;
    u8 padB4[4];
    u32 fB8;
    u32 fBC;
    u32 fC0;
    Sub9bb70 *fC4;
    u8 padC8[0xC];
    u16 fD4;
    u16 fD6;
    void *fD8;
    s32 fDC;
} Obj9bb70;
typedef struct {
    u8 pad0[0x288];
    u32 f288;
    u32 f28C;
    u32 f290;
    Sub9bb70 *f294;
    u8 pad298[0xC];
    u16 f2A4;
    u16 f2A6;
    void *f2A8;
    s32 f2AC;
} Src9bb70;
typedef struct GlobalStruct_D_8013a430 { u8 pad_0[0x244]; u16 f_0x244; u8 pad_1[0x42]; s32 f_0x288; s32 f_0x28C; s32 f_0x290; s32 f_0x294; u8 pad_2[0xC]; u16 f_0x2A4; u16 f_0x2A6; s32 f_0x2A8; s32 f_0x2AC; } GlobalStruct_D_8013a430;

extern InitVecs D_800ba3ec;
extern s32 D_800ba40c;
extern s32 D_800ba418;
extern s32 D_800e90f8;
extern u8 *D_80114f2c;
extern s32 D_80131fa4;
extern u16 D_80131fa8[];
extern u16 D_80132018[];
extern u16 D_80132088[];
extern S_df6b0 D_800df6b0;
extern S_e76b0 D_800e76b0;
extern u8 D_80131f20[];
extern u16 D_80131f5c[];
extern s32 D_8013210c;
extern s32 D_80132110;
extern s32 (*D_80113898[])(ScriptCtx *);
extern s32 D_800ba424;
extern s32 D_800e1158;
extern s32 D_800ba42c;
extern s32 D_800c4eac;
extern u8 D_8011253c[5];
extern s32 D_8012483c;
extern s32 D_8012bafc;
extern s32 D_801320f8;
extern s32 D_80132114;
extern s16 D_800e905c[3][3];
extern u16 D_80131f84[3][3];
extern s32 D_800e9028;

extern s32 rom_archive_load_entry(u16, void *, s32, void *);
extern void main_queue_video_mode(s32);
extern void fade_set_bg_clear_mode(s32, s32);
extern void gfx_cam_set_projection(s32);
extern void scd_load_thread_entry(void *, s32);
extern void mdlutil_fixup_model_ptrs(void *);
extern void camutil_set_lookat_matrix(void *, void *);
extern u8 *t64rq_load_texture_set(void *, void *, void *, u16, void *);
extern void t64rq_validate_mesh_tex_ids(void *, u16);
extern void gfx_cam_flush_state(void);
extern void gfx_cam_emit_setup_dl(s32);
extern void font_draw_encoded_str(s32, s32, void *, s32);
extern void sndmgr_load_door_edh_bank(void);
extern s32 fade_start_channel();
extern s32 fade_set_channel_rect();
extern s32 fade_is_channel_done();
extern void task_exit(void);
extern f32 sndmgr_queue_sfx_3d();
extern s32 t64rq_unregister_tex_range();
extern void func_8000d3d0(char *, void *, s32, s32, s32, s32, s32, s32);
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_mtx_to_n64_mtx(void *, void *);
extern void func_800424ec(s32, void *, void *);
extern void msg_printf_small(s32, s32, s32, s32, char *);
extern void t64rq_enqueue_static_model(void *);
extern f32 sqrtf(f32);
void doortrans_init_scene(void);
void doortrans_run_frame_loop(void);
void doortrans_step_script_threads(void);
void doortrans_cleanup_and_exit(void);
void doortrans_render_objects(void);

void doortrans_task_main(void) {
    doortrans_init_scene();
    doortrans_run_frame_loop();
    doortrans_cleanup_and_exit();
}

void doortrans_init_scene(void) {
    extern void task_sleep(s32);
    extern u8 *D_800c52dc;
    extern GlobalC76B0 D_800c76b0;
    extern Global113AD0 D_80113ad0;
    extern u8 *D_801320fc;
    extern u8 *D_80132100;
    extern u8 *D_80132104;
    extern u8 *D_80132118[10];
    extern MovieCtx *D_8013a430;

    s32 i = 0;
    InitVecs vecs = D_800ba3ec;
    s16 *p;
    u16 id;

    D_801320fc = (u8 *)(((u32)D_800c52dc + 0x40807) & ~7);
    D_800c76b0.f19A3C |= 0x02000000;
    D_8013a430 = (MovieCtx *)D_801320fc;
    D_801320fc += 0x2F0;

    for (; i < 10; i++) {
        D_80132118[i] = D_801320fc;
        D_801320fc += 0x1E8;
    }

    for (p = (s16 *)D_80132118[0]; (u32)p <= (u32)(D_80132118[9] + 0x1E2); p++) {
        *p = 0;
    }

    D_8013a430->f294 = D_801320fc;
    D_801320fc += rom_archive_load_entry(
        D_80132018[D_80131fa4 != -1 ? D_80131fa4 : D_800c76b0.f184A8->f0C],
        D_8013a430->f294, 0, &D_800ba40c);
    mdlutil_fixup_model_ptrs(D_8013a430->f294);

    id = D_80132088[D_80131fa4 != -1 ? D_80131fa4 : D_800c76b0.f184A8->f0C];
    t64rq_validate_mesh_tex_ids(&D_8013a430->f248, id);

    D_80132100 = D_801320fc;
    D_80132104 = t64rq_load_texture_set(D_801320fc, &D_8013a430->f288, &D_8013a430->f28C, id, &D_8013a430->f248);
    D_801320fc = D_80132104;

    D_8013a430->f008 = 3;
    D_8013a430->f00C = 0x140;
    D_8013a430->f010 = 0xF0;
    D_8013a430->f22A = 0;

    for (i = 10; i < 14; i++) {
        D_80113ad0.arr[i].f03 = i;
        D_80113ad0.arr[i].f01 = 0;
        D_80113ad0.arr[i].f02 = 0;
        D_80113ad0.arr[i].f04 = -1;
        D_80113ad0.arr[i].f08 = -1;
    }

    D_80114f2c = D_800c52dc + 0x3B800;
    rom_archive_load_entry(
        D_80131fa8[D_80131fa4 != -1 ? D_80131fa4 : D_800c76b0.f184A8->f0C],
        D_80113ad0.f145C, 0, &D_800ba418);
    scd_load_thread_entry(&D_80113ad0.arr[10], 0);
    gfx_cam_set_projection(0x122);
    camutil_set_lookat_matrix(vecs.f04, vecs.f10);
    D_8013a430->f2AC = -1;
    fade_set_bg_clear_mode(4, 1);
    main_queue_video_mode(0xC);
    D_800e90f8 = 1;
    task_sleep(1);

    {
        u16 d = D_800c76b0.f184A8->f0D;
        D_800c76b0.f215E2 = 0;
        D_800c76b0.f215E0 = d & 0xFF7F;
    }
    D_800c76b0.f215E4 = D_800c76b0.f184A8->f0D & 0x80;
    D_800c76b0.f215E6 = (D_80131fa4 == -1) ? D_800c76b0.f184A8->f0C : *(u16 *)((u8 *)&D_80131fa4 + 2);
    D_8013a430->f244 = 0;
}

void doortrans_run_frame_loop(void) {
    extern void task_sleep(s32);
    extern S_c76b0 D_800c76b0;
    extern S_113ad0 D_80113ad0;
    extern S_2118 *D_80132118;
    extern S_a430 *D_8013a430;

    s32 tmp;
    s32 flag;

    while (D_800c76b0.f19A3C & 0x10000) {
        task_sleep(1);
    }
    sndmgr_load_door_edh_bank();
    D_80132110 = 1;
    tmp = D_80132118->f1E0 & 0x8000;
    flag = (tmp == 0);
    while (1) {
        if (D_80113ad0.fE89 == 0) {
            break;
        }
        if (D_8013210c != 0) {
            doortrans_step_script_threads();
            if (flag) {
                doortrans_step_script_threads();
            }
        }
        gfx_cam_emit_setup_dl(0);
        {
            Gfx *_g = D_800df6b0.gdl++;
            _g->w0 = 0xE3001801;
            _g->w1 = 0;
        }
        {
            Gfx *_g = D_800df6b0.gdl++;
            _g->w0 = 0xE3001A01;
            _g->w1 = 0x10;
        }
        doortrans_render_objects();
        if (D_8013a430->f22A > 40 && D_8013a430->f22A < 260) {
            if (D_800e76b0.f15E6 == 50) {
                font_draw_encoded_str(32, 200, &D_80131f20[D_80131f5c[0]], 0x4000);
            }
            if (D_800e76b0.f15E6 == 52) {
                font_draw_encoded_str(32, 184, &D_80131f20[D_80131f5c[1]], 0x4000);
                font_draw_encoded_str(32, 200, &D_80131f20[D_80131f5c[2]], 0x4000);
            }
        }
        gfx_cam_flush_state();
        D_8013a430->f22A++;
        task_sleep(1);
    }
    D_80132110 = 0;
}

void doortrans_step_script_threads(void) {
    extern u32 D_800c52dc;
    extern Global113AD0_u3 D_80113ad0;

    u32 i;

    D_80113ad0.f1464 = 1;
    D_80113ad0.f145C = D_800c52dc + 0x3B800;
    for (i = 10; i < 14U; i++) {
        ScriptCtx *p = &D_80113ad0.ctx[i];
        if (p->f01 != 0) {
            s32 ret;
        again:
            ret = D_80113898[*p->f1C](p);
            if (ret == 1) {
                goto again;
            }
            if (ret == 2) {
                continue;
            }
            if (p->f04[p->f02] >= 0) {
                p->f1C = *--p->f140;
                p->f04[p->f02]--;
                goto again;
            }
        }
    }
}

void doortrans_cleanup_and_exit(void) {
    extern s32 task_sleep();
    extern S_c76b0_u4 D_800c76b0;
    extern s32 D_80132100;
    extern s32 D_80132104;
    extern s32 D_8013a430;

    do {
        if (fade_is_channel_done(0) != 0) break;
        task_sleep(1);
    } while (1);
    fade_start_channel(0x200, 0, 7, 1);
    fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
    if ((*(u16 *)((s8 *)(D_8013a430) + (0x244))) != 0) {
        sndmgr_queue_sfx_3d(0x10000, &D_800e1158);
    }
    t64rq_unregister_tex_range(D_80132100, D_80132104, &D_800ba424);
    D_800c76b0.f19a3c &= 0xFDFFFFFF;
    task_exit();
}

void doortrans_render_objects(void) {
    extern s32 D_801320fc;
    extern Obj1E8 *D_80132118;

    s32 pad[10];
    char buf[152];
    Obj1E8 *p;
    s32 diff;
    s32 i;
    s32 six;

    p = D_80132118;
    diff = D_801320fc - D_801320f8;
    if (D_80132114 < diff) {
        D_80132114 = diff;
    }
    if (D_800c4eac != 0) {
        func_8000d3d0(buf, &D_800ba42c, D_8012bafc, D_8011253c[0], D_8011253c[1], D_8011253c[2], D_8011253c[3], D_8011253c[4]);
        msg_printf_small(0x32, 0x23, 0, 0, buf);
    }
    six = 6; D_8012483c = six;
    i = 0;
    do {
        if (p->f0 != 0) {
            gte_rot_matrix_yxz(p->f64, p->f14);
            func_800424ec(p->f70, p->f14, p->f44);
            gte_mtx_to_n64_mtx(p->f44, p->fE0);
            t64rq_enqueue_static_model(p->f78);
        }
        i++;
        p++;
    } while (i < 10);
}

void doortrans_setup_obj_lights(Obj9bb70 *arg0, s32 arg1) {
    extern Src9bb70 *D_8013a430;

    Src9bb70 *src = D_8013a430;
    Lights9bb70 *lights;
    u8 *p;
    s32 i, j;

    arg0->fB8 = src->f288;
    arg0->fBC = src->f28C;
    arg0->fC0 = src->f290;
    arg0->fC4 = src->f294;
    arg0->fD4 = src->f2A4;
    arg0->fD6 = src->f2A6;
    arg0->fDC = src->f2AC;
    arg0->fD8 = src->f2A8;
    p = src->f294->f8 + (arg1 << 4);
    arg0->fDC = -1;
    arg0->fD8 = p;

    lights = &arg0->lights;
    for (i = 0; ; i++) {
        f32 dx, dy, dz, d;
        if (i >= 3) {
            break;
        }
        for (j = 0; j < 3; j++) {
            lights->l[i].col[j] = D_80131f84[j][i] >> 4;
            lights->l[i].colc[j] = D_80131f84[j][i] >> 4;
        }
        dx = D_800e905c[0][i];
        dy = D_800e905c[1][i];
        dz = D_800e905c[2][i];
        d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (d > 1.0f) {
            d = 120.0f / d;
        } else {
            d = 0.0f;
        }
        lights->l[i].dir[0] = (s8)(d * dx);
        lights->l[i].dir[1] = (s8)(d * dy);
        lights->l[i].dir[2] = (s8)(d * dz);
        lights->a_col[i] = 125;
        lights->a_colc[i] = 125;
    }
    lights->num = 3;
}

s32 doortrans_scd_spawn_obj(s32 arg0) {
    extern s32 D_80132118;
    extern GlobalStruct_D_8013a430 *D_8013a430;

    s32 *var_v0;
    s32 temp_a0;
    s32 temp_v1_2;
    u16 temp_v1;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_a0 = (&D_80132118)[(*(u8 *)((s8 *)(temp_a1) + (1)))];
    (*(u8 *)((s8 *)(temp_a0) + (8))) = (u8) (*(u8 *)((s8 *)(temp_a1) + (2)));
    (*(s16 *)((s8 *)(temp_a0) + (0x1AA))) = (s16) (*(u8 *)((s8 *)(temp_a1) + (3)));
    (*(s32 *)(temp_a0)) = (s32) (*(u8 *)((s8 *)(temp_a1) + (4)));
    (*(u16 *)((s8 *)(temp_a0) + (0x1E2))) = (u16) (*(u8 *)((s8 *)(temp_a1) + (5)));
    temp_v1 = (*(u16 *)((s8 *)(temp_a1) + (6)));
    (*(u16 *)((s8 *)(temp_a0) + (0x1E0))) = temp_v1;
    (*(s32 *)((s8 *)(temp_a0) + (0x10))) = (s32) (*(s16 *)((s8 *)(temp_a1) + (8)));
    (*(s32 *)((s8 *)(temp_a0) + (0x28))) = (s32) (*(s16 *)((s8 *)(temp_a1) + (0xA)));
    (*(s32 *)((s8 *)(temp_a0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(temp_a1) + (0xC)));
    (*(s32 *)((s8 *)(temp_a0) + (0x30))) = (s32) (*(s16 *)((s8 *)(temp_a1) + (0xE)));
    (*(u16 *)((s8 *)(temp_a0) + (0x64))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (0x10)));
    (*(u16 *)((s8 *)(temp_a0) + (0x66))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (0x12)));
    temp_v1_2 = temp_v1;
    (*(u16 *)((s8 *)(temp_a0) + (0x68))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (0x14)));
    if (temp_v1_2 & 0x10) {
        var_v0 = (&D_80132118)[temp_v1_2 & 0xF] + 0x44;
    } else {
        var_v0 = &D_800e9028;
    }
    (*(s32 **)((s8 *)(temp_a0) + (0x70))) = var_v0;
    if (temp_v1_2 & 0x800) {
        D_8013a430->f_0x244 = 1;
    }
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_a1) + 0x16);
    doortrans_setup_obj_lights(temp_a0, (s32) (*(u16 *)((s8 *)(temp_a0) + (0x1E2))));
    return 1;
}
