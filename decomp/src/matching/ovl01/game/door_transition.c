/* Merged Pure-C TU: ovl01/game/ovl01_mod_190 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s32 pad00;
    s32 cam_eye[3];
    s32 cam_at[4];
} InitVecs;
typedef struct {
    u8 pad0[0xC];
    u8 door_model_id;
    u8 door_lock_flags;
} DoorInfo;
typedef struct {
    u8 pad0[0x184A8];
    DoorInfo *active_door_info;
    u8 pad184AC[0x1590];
    u32 engine_flags;
    u8 pad19A40[0x7BA0];
    s16 door_flags;
    s16 door_state_val;
    s16 door_reverse_flag;
    s16 door_id;
} GameStateDoorInitView;
typedef struct {
    u8 pad0[8];
    s32 frame_div;
    s32 screen_w;
    s32 screen_h;
    u8 pad014[0x216];
    s16 frame_counter;
    u8 pad22C[0x18];
    s16 sfx_pending_flag;
    u8 pad246[2];
    s32 tex_info_buf;
    u8 pad24C[0x3C];
    s32 tex_vram_start;
    s32 tex_vram_end;
    u8 pad290[4];
    u8 *model_data_ptr;
    u8 pad298[0x14];
    s32 active_mesh_idx;
} DoorSceneCtx;
typedef struct {
    u8 pad0[1];
    s8 active;
    s8 stack_depth;
    s8 thread_id;
    s8 call_depth;
    u8 pad5[3];
    s8 wait_timer;
    u8 pad9[0x16B];
} ScdDoorThreadInitSlot;
typedef struct {
    ScdDoorThreadInitSlot arr[14];
    u8 pad1458[4];
    u8 *script_base_ptr;
} ScdVmDoorInitView;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x19A3C];
    s32 engine_flags;
} GameStateDoorLoopView;
typedef struct {
    u8 pad0[0x200];
    Gfx *gdl;
} GameStateGdlHiView;
typedef struct {
    u8 pad0[0x15E6];
    s16 door_id;
} GameStateSaveDoorView;
typedef struct {
    u8 pad0[0xE89];
    u8 door_thread_active;
} ScdVmDoorLoopView;
typedef struct {
    u8 pad0[0x1E0];
    u16 obj_flags;
} DoorObjFlagsView;
typedef struct {
    u8 pad0[0x22A];
    u16 frame_counter;
} DoorSceneFrameView;
typedef struct {
    u8 flags;
    u8 active;
    s8 stack_depth;
    u8 thread_id;
    s8 call_depth[4];
    u8 pad08[0x14];
    u8 *pc;
    u8 pad20[0x120];
    u8 **ret_stack_ptr;
    u8 pad144[0x30];
} ScriptCtx;
typedef struct {
    ScriptCtx ctx[14];
    u8 pad1458[4];
    u32 script_base_addr;
    u8 pad1460[4];
    u8 is_door_script;
} ScdVmDoorStepView;
typedef struct { u8 pad[0x19A3C]; u32 engine_flags; } GameStateDoorExitView;
typedef struct {
    s32 active;
    u8 pad4[0x10];
    u8 local_mtx[0x30];
    u8 world_mtx[0x20];
    u8 rot_vec[0xC];
    s32 parent_mtx;
    u8 pad74[4];
    u8 render_node[0x68];
    u8 n64_mtx[0x108];
} DoorRenderObj;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} DoorDebugVec4;
typedef struct {
    u8 col[4];
    u8 colc[4];
    s8 dir[4];
    u32 pad;
} DoorObjLight;
typedef struct {
    u8 a_col[4];
    u8 a_colc[4];
    DoorObjLight l[3];
    s32 num;
} DoorObjLights;
typedef struct {
    u8 pad0[8];
    u8 *mesh_table;
} DoorModelHeader;
typedef struct {
    u8 pad0[0x78];
    DoorObjLights lights;
    u8 padB4[4];
    u32 tex_vram_start;
    u32 tex_vram_end;
    u32 tex_extra;
    DoorModelHeader *model_hdr;
    u8 padC8[0xC];
    u16 prim_flag_a;
    u16 prim_flag_b;
    void *mesh_ptr;
    s32 mesh_idx;
} DoorLightObj;
typedef struct {
    u8 pad0[0x288];
    u32 tex_vram_start;
    u32 tex_vram_end;
    u32 tex_extra;
    DoorModelHeader *model_hdr;
    u8 pad298[0xC];
    u16 prim_flag_a;
    u16 prim_flag_b;
    void *mesh_ptr;
    s32 mesh_idx;
} DoorSceneLightSrc;
typedef struct DoorSceneSpawnView { u8 pad_0[0x244]; u16 sfx_pending_flag; u8 pad_1[0x42]; s32 tex_vram_start; s32 tex_vram_end; s32 tex_extra; s32 model_hdr; u8 pad_2[0xC]; u16 prim_flag_a; u16 prim_flag_b; s32 mesh_ptr; s32 mesh_idx; } DoorSceneSpawnView;

extern InitVecs k_doortrans_default_cam_vecs;
extern s32 k_tag_door_mdl;
extern s32 k_tag_door_scd;
extern s32 g_pad_rumble_stop_req;
extern u8 *g_scd_event_script_base_ptr;
extern s32 g_doortrans_override_door_id;
extern u16 k_doortrans_script_asset_ids[];
extern u16 k_doortrans_model_asset_ids[];
extern u16 k_doortrans_tex_asset_ids[];
extern GameStateGdlHiView g_game_state_hi;
extern GameStateSaveDoorView g_game_state_save_hi;
extern u8 k_doortrans_msg_str_blob[];
extern u16 k_doortrans_msg_str_offs[];
extern s32 g_doortrans_show_debug_msg;
extern s32 g_doortrans_active_flag;
extern s32 (*k_scd_opcode_handler_table[])(ScriptCtx *);
extern s32 k_tag_door_tex;
extern s32 g_player_pos;
extern s32 k_fmt_doortrans_debug_stats;
extern s32 g_debug_hud_enable;
extern u8 g_rdt_load_step_counters[5];
extern s32 g_t64rq_render_pass_count;
extern s32 g_romdma_max_depth;
extern s32 g_doortrans_heap_start;
extern s32 g_doortrans_heap_peak_used;
extern s16 g_gte_light_dir_mtx[3][3];
extern u16 k_doortrans_obj_light_colors[3][3];
extern s32 k_gte_identity_mtx;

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
extern void sprintf(char *, void *, s32, s32, s32, s32, s32, s32);
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_mtx_to_n64_mtx(void *, void *);
extern void gte_comp_matrix_asm(s32, void *, void *);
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
    extern u8 *g_arena_asset_work_buf;
    extern GameStateDoorInitView g_game_state;
    extern ScdVmDoorInitView g_scd_vm_work;
    extern u8 *g_doortrans_heap_cursor;
    extern u8 *g_doortrans_tex_range_start;
    extern u8 *g_doortrans_tex_range_end;
    extern u8 *g_doortrans_obj_ptrs[10];
    extern DoorSceneCtx *g_doortrans_scene_ctx;

    s32 i = 0;
    InitVecs vecs = k_doortrans_default_cam_vecs;
    s16 *p;
    u16 id;

    g_doortrans_heap_cursor = (u8 *)(((u32)g_arena_asset_work_buf + 0x40807) & ~7);
    g_game_state.engine_flags |= 0x02000000;
    g_doortrans_scene_ctx = (DoorSceneCtx *)g_doortrans_heap_cursor;
    g_doortrans_heap_cursor += 0x2F0;

    for (; i < 10; i++) {
        g_doortrans_obj_ptrs[i] = g_doortrans_heap_cursor;
        g_doortrans_heap_cursor += 0x1E8;
    }

    for (p = (s16 *)g_doortrans_obj_ptrs[0]; (u32)p <= (u32)(g_doortrans_obj_ptrs[9] + 0x1E2); p++) {
        *p = 0;
    }

    g_doortrans_scene_ctx->model_data_ptr = g_doortrans_heap_cursor;
    g_doortrans_heap_cursor += rom_archive_load_entry(
        k_doortrans_model_asset_ids[g_doortrans_override_door_id != -1 ? g_doortrans_override_door_id : g_game_state.active_door_info->door_model_id],
        g_doortrans_scene_ctx->model_data_ptr, 0, &k_tag_door_mdl);
    mdlutil_fixup_model_ptrs(g_doortrans_scene_ctx->model_data_ptr);

    id = k_doortrans_tex_asset_ids[g_doortrans_override_door_id != -1 ? g_doortrans_override_door_id : g_game_state.active_door_info->door_model_id];
    t64rq_validate_mesh_tex_ids(&g_doortrans_scene_ctx->tex_info_buf, id);

    g_doortrans_tex_range_start = g_doortrans_heap_cursor;
    g_doortrans_tex_range_end = t64rq_load_texture_set(g_doortrans_heap_cursor, &g_doortrans_scene_ctx->tex_vram_start, &g_doortrans_scene_ctx->tex_vram_end, id, &g_doortrans_scene_ctx->tex_info_buf);
    g_doortrans_heap_cursor = g_doortrans_tex_range_end;

    g_doortrans_scene_ctx->frame_div = 3;
    g_doortrans_scene_ctx->screen_w = 0x140;
    g_doortrans_scene_ctx->screen_h = 0xF0;
    g_doortrans_scene_ctx->frame_counter = 0;

    for (i = 10; i < 14; i++) {
        g_scd_vm_work.arr[i].thread_id = i;
        g_scd_vm_work.arr[i].active = 0;
        g_scd_vm_work.arr[i].stack_depth = 0;
        g_scd_vm_work.arr[i].call_depth = -1;
        g_scd_vm_work.arr[i].wait_timer = -1;
    }

    g_scd_event_script_base_ptr = g_arena_asset_work_buf + 0x3B800;
    rom_archive_load_entry(
        k_doortrans_script_asset_ids[g_doortrans_override_door_id != -1 ? g_doortrans_override_door_id : g_game_state.active_door_info->door_model_id],
        g_scd_vm_work.script_base_ptr, 0, &k_tag_door_scd);
    scd_load_thread_entry(&g_scd_vm_work.arr[10], 0);
    gfx_cam_set_projection(0x122);
    camutil_set_lookat_matrix(vecs.cam_eye, vecs.cam_at);
    g_doortrans_scene_ctx->active_mesh_idx = -1;
    fade_set_bg_clear_mode(4, 1);
    main_queue_video_mode(0xC);
    g_pad_rumble_stop_req = 1;
    task_sleep(1);

    {
        u16 d = g_game_state.active_door_info->door_lock_flags;
        g_game_state.door_state_val = 0;
        g_game_state.door_flags = d & 0xFF7F;
    }
    g_game_state.door_reverse_flag = g_game_state.active_door_info->door_lock_flags & 0x80;
    g_game_state.door_id = (g_doortrans_override_door_id == -1) ? g_game_state.active_door_info->door_model_id : *(u16 *)((u8 *)&g_doortrans_override_door_id + 2);
    g_doortrans_scene_ctx->sfx_pending_flag = 0;
}

void doortrans_run_frame_loop(void) {
    extern void task_sleep(s32);
    extern GameStateDoorLoopView g_game_state;
    extern ScdVmDoorLoopView g_scd_vm_work;
    extern DoorObjFlagsView *g_doortrans_obj_ptrs;
    extern DoorSceneFrameView *g_doortrans_scene_ctx;

    s32 tmp;
    s32 flag;

    while (g_game_state.engine_flags & 0x10000) {
        task_sleep(1);
    }
    sndmgr_load_door_edh_bank();
    g_doortrans_active_flag = 1;
    tmp = g_doortrans_obj_ptrs->obj_flags & 0x8000;
    flag = (tmp == 0);
    while (1) {
        if (g_scd_vm_work.door_thread_active == 0) {
            break;
        }
        if (g_doortrans_show_debug_msg != 0) {
            doortrans_step_script_threads();
            if (flag) {
                doortrans_step_script_threads();
            }
        }
        gfx_cam_emit_setup_dl(0);
        {
            Gfx *_g = g_game_state_hi.gdl++;
            _g->w0 = 0xE3001801;
            _g->w1 = 0;
        }
        {
            Gfx *_g = g_game_state_hi.gdl++;
            _g->w0 = 0xE3001A01;
            _g->w1 = 0x10;
        }
        doortrans_render_objects();
        if (g_doortrans_scene_ctx->frame_counter > 40 && g_doortrans_scene_ctx->frame_counter < 260) {
            if (g_game_state_save_hi.door_id == 50) {
                font_draw_encoded_str(32, 200, &k_doortrans_msg_str_blob[k_doortrans_msg_str_offs[0]], 0x4000);
            }
            if (g_game_state_save_hi.door_id == 52) {
                font_draw_encoded_str(32, 184, &k_doortrans_msg_str_blob[k_doortrans_msg_str_offs[1]], 0x4000);
                font_draw_encoded_str(32, 200, &k_doortrans_msg_str_blob[k_doortrans_msg_str_offs[2]], 0x4000);
            }
        }
        gfx_cam_flush_state();
        g_doortrans_scene_ctx->frame_counter++;
        task_sleep(1);
    }
    g_doortrans_active_flag = 0;
}

void doortrans_step_script_threads(void) {
    extern u32 g_arena_asset_work_buf;
    extern ScdVmDoorStepView g_scd_vm_work;

    u32 i;

    g_scd_vm_work.is_door_script = 1;
    g_scd_vm_work.script_base_addr = g_arena_asset_work_buf + 0x3B800;
    for (i = 10; i < 14U; i++) {
        ScriptCtx *p = &g_scd_vm_work.ctx[i];
        if (p->active != 0) {
            s32 ret;
        again:
            ret = k_scd_opcode_handler_table[*p->pc](p);
            if (ret == 1) {
                goto again;
            }
            if (ret == 2) {
                continue;
            }
            if (p->call_depth[p->stack_depth] >= 0) {
                p->pc = *--p->ret_stack_ptr;
                p->call_depth[p->stack_depth]--;
                goto again;
            }
        }
    }
}

void doortrans_cleanup_and_exit(void) {
    extern s32 task_sleep();
    extern GameStateDoorExitView g_game_state;
    extern s32 g_doortrans_tex_range_start;
    extern s32 g_doortrans_tex_range_end;
    extern s32 g_doortrans_scene_ctx;

    do {
        if (fade_is_channel_done(0) != 0) break;
        task_sleep(1);
    } while (1);
    fade_start_channel(0x200, 0, 7, 1);
    fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
    if ((*(u16 *)((s8 *)(g_doortrans_scene_ctx) + (0x244))) != 0) {
        sndmgr_queue_sfx_3d(0x10000, &g_player_pos);
    }
    t64rq_unregister_tex_range(g_doortrans_tex_range_start, g_doortrans_tex_range_end, &k_tag_door_tex);
    g_game_state.engine_flags &= 0xFDFFFFFF;
    task_exit();
}

void doortrans_render_objects(void) {
    extern s32 g_doortrans_heap_cursor;
    extern DoorRenderObj *g_doortrans_obj_ptrs;

    s32 pad[10];
    char buf[152];
    DoorRenderObj *p;
    s32 diff;
    s32 i;
    s32 six;

    p = g_doortrans_obj_ptrs;
    diff = g_doortrans_heap_cursor - g_doortrans_heap_start;
    if (g_doortrans_heap_peak_used < diff) {
        g_doortrans_heap_peak_used = diff;
    }
    if (g_debug_hud_enable != 0) {
        sprintf(buf, &k_fmt_doortrans_debug_stats, g_romdma_max_depth, g_rdt_load_step_counters[0], g_rdt_load_step_counters[1], g_rdt_load_step_counters[2], g_rdt_load_step_counters[3], g_rdt_load_step_counters[4]);
        msg_printf_small(0x32, 0x23, 0, 0, buf);
    }
    six = 6; g_t64rq_render_pass_count = six;
    i = 0;
    do {
        if (p->active != 0) {
            gte_rot_matrix_yxz(p->rot_vec, p->local_mtx);
            gte_comp_matrix_asm(p->parent_mtx, p->local_mtx, p->world_mtx);
            gte_mtx_to_n64_mtx(p->world_mtx, p->n64_mtx);
            t64rq_enqueue_static_model(p->render_node);
        }
        i++;
        p++;
    } while (i < 10);
}

void doortrans_setup_obj_lights(DoorLightObj *arg0, s32 arg1) {
    extern DoorSceneLightSrc *g_doortrans_scene_ctx;

    DoorSceneLightSrc *src = g_doortrans_scene_ctx;
    DoorObjLights *lights;
    u8 *p;
    s32 i, j;

    arg0->tex_vram_start = src->tex_vram_start;
    arg0->tex_vram_end = src->tex_vram_end;
    arg0->tex_extra = src->tex_extra;
    arg0->model_hdr = src->model_hdr;
    arg0->prim_flag_a = src->prim_flag_a;
    arg0->prim_flag_b = src->prim_flag_b;
    arg0->mesh_idx = src->mesh_idx;
    arg0->mesh_ptr = src->mesh_ptr;
    p = src->model_hdr->mesh_table + (arg1 << 4);
    arg0->mesh_idx = -1;
    arg0->mesh_ptr = p;

    lights = &arg0->lights;
    for (i = 0; ; i++) {
        f32 dx, dy, dz, d;
        if (i >= 3) {
            break;
        }
        for (j = 0; j < 3; j++) {
            lights->l[i].col[j] = k_doortrans_obj_light_colors[j][i] >> 4;
            lights->l[i].colc[j] = k_doortrans_obj_light_colors[j][i] >> 4;
        }
        dx = g_gte_light_dir_mtx[0][i];
        dy = g_gte_light_dir_mtx[1][i];
        dz = g_gte_light_dir_mtx[2][i];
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
    extern s32 g_doortrans_obj_ptrs;
    extern DoorSceneSpawnView *g_doortrans_scene_ctx;

    s32 *var_v0;
    s32 temp_a0;
    s32 temp_v1_2;
    u16 temp_v1;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_a0 = (&g_doortrans_obj_ptrs)[(*(u8 *)((s8 *)(temp_a1) + (1)))];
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
        var_v0 = (&g_doortrans_obj_ptrs)[temp_v1_2 & 0xF] + 0x44;
    } else {
        var_v0 = &k_gte_identity_mtx;
    }
    (*(s32 **)((s8 *)(temp_a0) + (0x70))) = var_v0;
    if (temp_v1_2 & 0x800) {
        g_doortrans_scene_ctx->sfx_pending_flag = 1;
    }
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)(temp_a1) + 0x16);
    doortrans_setup_obj_lights(temp_a0, (s32) (*(u16 *)((s8 *)(temp_a0) + (0x1E2))));
    return 1;
}
