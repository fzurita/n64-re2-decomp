/* game/world/door_transition.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define DOOR_HEAP_BASE_OFS            0x40807
#define DOOR_ENG_FLG_ACTIVE           0x02000000
#define DOOR_ENG_FLG_ACTIVE_MASK      0xFDFFFFFF
#define DOOR_ENG_FLG_WAIT_LOAD        0x10000
#define DOOR_SCENE_CTX_SIZE           0x2F0
#define DOOR_OBJ_STRIDE               0x1E8
#define DOOR_OBJ_CLEAR_END_OFS        0x1E2
#define DOOR_OBJ_MAX_COUNT            10
#define DOOR_SCD_THREAD_START         10
#define DOOR_SCD_THREAD_END           14
#define DOOR_SCD_THREAD_END_U         14U
#define DOOR_SCD_BUF_OFS              0x3B800
#define DOOR_CAM_PROJ_FOV             0x122
#define DOOR_VIDEO_MODE_IDX           0xC
#define DOOR_LOCK_FLAG_MASK           0xFF7F
#define DOOR_LOCK_FLAG_REVERSE        0x80
#define DOOR_OBJ_FLG_HALF_RATE        0x8000
#define DOOR_OBJ_FLG_HAS_PARENT       0x10
#define DOOR_OBJ_FLG_QUEUE_SFX        0x800
#define GBI_SETOTHERMODE_H_DOOR_A     0xE3001801
#define GBI_SETOTHERMODE_H_DOOR_B     0xE3001A01
#define GBI_SETOTHERMODE_H_DOOR_B_LO  0x10
#define DOOR_FONT_DRAW_FLAGS          0x4000
#define DOOR_MSG_FRAME_MIN            40
#define DOOR_MSG_FRAME_MAX            260
#define DOOR_MSG_ID_A                 50
#define DOOR_MSG_ID_B                 52
#define DOOR_MSG_X                    32
#define DOOR_MSG_Y_TOP                184
#define DOOR_MSG_Y_BOT                200
#define DOOR_FADE_SPEED               0x200
#define DOOR_SFX_CLOSE                0x10000
#define DOOR_DEBUG_HUD_X              0x32
#define DOOR_DEBUG_HUD_Y              0x23
#define DOOR_LIGHT_DIR_SCALE_F        120.0f
#define DOOR_LIGHT_AMB_LEVEL          125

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
    F5_PTR_CELL(DoorInfo) active_door_info;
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
    s32 tex_info_buf;
    u8 pad24C[0x3C];
    s32 tex_vram_start;
    s32 tex_vram_end;
    u8 pad290[4];
    F5_PTR_CELL(u8) model_data_ptr;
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
    F5_PTR_CELL(u8) script_base_ptr;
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
    F5_PTR_CELL(Gfx) gdl;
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
typedef F5_PTR_CELL(u8) ScdRetStackCell;
typedef struct {
    u8 flags;
    u8 active;
    s8 stack_depth;
    u8 thread_id;
    s8 call_depth[4];
    u8 pad08[0x14];
    F5_PTR_CELL(u8) pc;
    u8 pad20[0x120];
    F5_PTR_CELL(ScdRetStackCell) ret_stack_ptr;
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
    F5_PTR_CELL(u8) mesh_table;
} DoorModelHeader;
typedef struct {
    u8 pad0[0x78];
    DoorObjLights lights;
    u8 padB4[4];
    u32 tex_vram_start;
    u32 tex_vram_end;
    u32 tex_extra;
    F5_PTR_CELL(DoorModelHeader) model_hdr;
    u8 padC8[0xC];
    u16 prim_flag_a;
    u16 prim_flag_b;
    F5_PTR_CELL(void) mesh_ptr;
    s32 mesh_idx;
} DoorLightObj;
typedef struct {
    u8 pad0[0x288];
    u32 tex_vram_start;
    u32 tex_vram_end;
    u32 tex_extra;
    F5_PTR_CELL(DoorModelHeader) model_hdr;
    u8 pad298[0xC];
    u16 prim_flag_a;
    u16 prim_flag_b;
    F5_PTR_CELL(void) mesh_ptr;
    s32 mesh_idx;
} DoorSceneLightSrc;
typedef struct DoorSceneSpawnView { u8 pad_0[0x244]; u16 sfx_pending_flag; u8 pad_1[0x42]; s32 tex_vram_start; s32 tex_vram_end; s32 tex_extra; s32 model_hdr; u8 pad_2[0xC]; u16 prim_flag_a; u16 prim_flag_b; s32 mesh_ptr; s32 mesh_idx; } DoorSceneSpawnView;
typedef union {
    s32 word;
    struct {
        u16 hi;
        u16 lo;
    } half;
} DoorOverrideId;
typedef struct {
    u8 opcode;
    u8 obj_idx;
    u8 model_flags;
    u8 extra_param;
    u8 active;
    u8 mesh_idx;
    u16 obj_flags;
    s16 depth_offset;
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
} DoorSpawnCmd;
typedef struct {
    s32 active;
    u8 pad_04[4];
    u8 model_flags;
    u8 pad_09[7];
    s32 depth_offset;
    u8 pad_14[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x10];
    s32 world_mtx[8];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad_6A[6];
    F5_PTR_CELL(s32) parent_mtx;
    u8 pad_74[0x136];
    s16 extra_param;
    u8 pad_1AC[0x34];
    u16 obj_flags;
    u16 mesh_idx;
} DoorSpawnObj;

extern InitVecs k_doortrans_default_cam_vecs;
extern s32 k_tag_door_mdl;
extern s32 k_tag_door_scd;
extern s32 g_pad_rumble_stop_req;
extern F5_PTR_CELL(u8) g_scd_event_script_base_ptr;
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
typedef s32 (*k_scd_opcode_handler_table_PcFn)(ScriptCtx *);
extern F5_FPTR_CELL(k_scd_opcode_handler_table_PcFn) k_scd_opcode_handler_table[];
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
extern F5_PTR_CELL(u8) g_arena_asset_work_buf;
extern GameStateDoorInitView g_game_state;
extern u8 g_scd_vm_work[];
extern F5_PTR_CELL(u8) g_doortrans_heap_cursor;
extern F5_PTR_CELL(u8) g_doortrans_tex_range_start;
extern F5_PTR_CELL(u8) g_doortrans_tex_range_end;
extern F5_PTR_CELL(u8) g_doortrans_obj_ptrs[10];
extern F5_PTR_CELL(DoorSceneCtx) g_doortrans_scene_ctx;

extern s32 rom_archive_load_entry(u16, void *, s32, void *);
extern void main_queue_video_mode(s32);
extern void fade_set_bg_clear_mode(s32, s32);
extern void gfx_cam_set_projection(s32);
extern void scd_load_thread_entry(void *, s32);
extern void mdlutil_fixup_model_ptrs(void *);
extern void camutil_set_lookat_matrix(void *, void *);
extern u8 *t64rq_load_texture_set(void *, void *, void *, u16, void *);
extern s32 t64rq_validate_mesh_tex_ids(void *, u16);
extern void gfx_cam_flush_state(void);
extern void *gfx_cam_emit_setup_dl(void *);
extern void font_draw_encoded_str(s32, s32, void *, s32);
extern void sndmgr_load_door_edh_bank(void);
extern void fade_start_channel(s32, s32, s32, s32);
extern void fade_set_channel_rect(s32, s16, s32, void *);
extern u32 fade_is_channel_done(s32);
extern void task_exit(void);
extern void task_sleep(s32);
extern void sndmgr_queue_sfx_3d(u32, void *);
extern void t64rq_unregister_tex_range(void *, void *, const void *);
extern int sprintf(char *, const char *, ...);
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_mtx_to_n64_mtx(void *, void *);
extern void gte_comp_matrix_asm(s32, void *, void *);
extern s32 msg_printf_small(s32, s32, s32, s32, void *, ...);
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
    s32 i = 0;
    InitVecs vecs = k_doortrans_default_cam_vecs;
    s16 *p;
    u16 id;

    F5_PTR_SET(g_doortrans_heap_cursor, u8, F5_PTR(u8, (F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8)) + DOOR_HEAP_BASE_OFS) & ~7));
    g_game_state.engine_flags |= DOOR_ENG_FLG_ACTIVE;
    F5_PTR_SET(g_doortrans_scene_ctx, DoorSceneCtx, (DoorSceneCtx *)F5_PTR_GET(g_doortrans_heap_cursor, u8));
    F5_PTR_ADD(g_doortrans_heap_cursor, u8, DOOR_SCENE_CTX_SIZE);

    for (; i < DOOR_OBJ_MAX_COUNT; i++) {
        F5_PTR_SET(g_doortrans_obj_ptrs[i], u8, F5_PTR_GET(g_doortrans_heap_cursor, u8));
        F5_PTR_ADD(g_doortrans_heap_cursor, u8, DOOR_OBJ_STRIDE);
    }

    for (p = (s16 *)F5_PTR_GET(g_doortrans_obj_ptrs[0], u8); F5_PTR_ADDR(p) <= F5_PTR_ADDR(F5_PTR_GET(g_doortrans_obj_ptrs[9], u8) + DOOR_OBJ_CLEAR_END_OFS); p++) {
        *p = 0;
    }

    F5_PTR_SET(F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->model_data_ptr, u8, F5_PTR_GET(g_doortrans_heap_cursor, u8));
    F5_PTR_ADD(g_doortrans_heap_cursor, u8, rom_archive_load_entry(
        k_doortrans_model_asset_ids[g_doortrans_override_door_id != -1 ? g_doortrans_override_door_id : F5_PTR_GET(g_game_state.active_door_info, DoorInfo)->door_model_id],
        F5_PTR_GET(F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->model_data_ptr, u8), 0, &k_tag_door_mdl));
    mdlutil_fixup_model_ptrs(F5_PTR_GET(F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->model_data_ptr, u8));

    id = k_doortrans_tex_asset_ids[g_doortrans_override_door_id != -1 ? g_doortrans_override_door_id : F5_PTR_GET(g_game_state.active_door_info, DoorInfo)->door_model_id];
    t64rq_validate_mesh_tex_ids(&F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->tex_info_buf, id);

    F5_PTR_SET(g_doortrans_tex_range_start, u8, F5_PTR_GET(g_doortrans_heap_cursor, u8));
    F5_PTR_SET(g_doortrans_tex_range_end, u8, t64rq_load_texture_set(F5_PTR_GET(g_doortrans_heap_cursor, u8), &F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->tex_vram_start, &F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->tex_vram_end, id, &F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->tex_info_buf));
    F5_PTR_SET(g_doortrans_heap_cursor, u8, F5_PTR_GET(g_doortrans_tex_range_end, u8));

    F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->frame_div = 3;
    F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->screen_w = RE2_SCREEN_WIDTH;
    F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->screen_h = RE2_SCREEN_HEIGHT;
    F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->frame_counter = 0;

    for (i = DOOR_SCD_THREAD_START; i < DOOR_SCD_THREAD_END; i++) {
        ((ScdVmDoorInitView *)g_scd_vm_work)->arr[i].thread_id = i;
        ((ScdVmDoorInitView *)g_scd_vm_work)->arr[i].active = 0;
        ((ScdVmDoorInitView *)g_scd_vm_work)->arr[i].stack_depth = 0;
        ((ScdVmDoorInitView *)g_scd_vm_work)->arr[i].call_depth = -1;
        ((ScdVmDoorInitView *)g_scd_vm_work)->arr[i].wait_timer = -1;
    }

    F5_PTR_SET(g_scd_event_script_base_ptr, u8, F5_PTR_GET(g_arena_asset_work_buf, u8) + DOOR_SCD_BUF_OFS);
    rom_archive_load_entry(
        k_doortrans_script_asset_ids[g_doortrans_override_door_id != -1 ? g_doortrans_override_door_id : F5_PTR_GET(g_game_state.active_door_info, DoorInfo)->door_model_id],
        F5_PTR_GET(((ScdVmDoorInitView *)g_scd_vm_work)->script_base_ptr, u8), 0, &k_tag_door_scd);
    scd_load_thread_entry(&((ScdVmDoorInitView *)g_scd_vm_work)->arr[DOOR_SCD_THREAD_START], 0);
    gfx_cam_set_projection(DOOR_CAM_PROJ_FOV);
    camutil_set_lookat_matrix(vecs.cam_eye, vecs.cam_at);
    F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->active_mesh_idx = -1;
    fade_set_bg_clear_mode(4, 1);
    main_queue_video_mode(DOOR_VIDEO_MODE_IDX);
    g_pad_rumble_stop_req = 1;
    task_sleep(1);

    {
        u16 d = F5_PTR_GET(g_game_state.active_door_info, DoorInfo)->door_lock_flags;
        g_game_state.door_state_val = 0;
        g_game_state.door_flags = d & DOOR_LOCK_FLAG_MASK;
    }
    g_game_state.door_reverse_flag = F5_PTR_GET(g_game_state.active_door_info, DoorInfo)->door_lock_flags & DOOR_LOCK_FLAG_REVERSE;
    g_game_state.door_id = (g_doortrans_override_door_id == -1) ? F5_PTR_GET(g_game_state.active_door_info, DoorInfo)->door_model_id : ((DoorOverrideId *)&g_doortrans_override_door_id)->half.lo;
    F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneCtx)->sfx_pending_flag = 0;
}

void doortrans_run_frame_loop(void) {
    s32 tmp;
    s32 flag;

    while (g_game_state.engine_flags & DOOR_ENG_FLG_WAIT_LOAD) {
        task_sleep(1);
    }
    sndmgr_load_door_edh_bank();
    g_doortrans_active_flag = 1;
    tmp = F5_PTR_GET(g_doortrans_obj_ptrs[0], DoorObjFlagsView)->obj_flags & DOOR_OBJ_FLG_HALF_RATE;
    flag = (tmp == 0);
    while (1) {
        if (((ScdVmDoorLoopView *)g_scd_vm_work)->door_thread_active == 0) {
            break;
        }
        if (g_doortrans_show_debug_msg != 0) {
            doortrans_step_script_threads();
            if (flag) {
                doortrans_step_script_threads();
            }
        }
        gfx_cam_emit_setup_dl(NULL);
        {
            Gfx *_g = F5_PTR_POSTINC(g_game_state_hi.gdl, Gfx);
            _g->w0 = GBI_SETOTHERMODE_H_DOOR_A;
            _g->w1 = 0;
        }
        {
            Gfx *_g = F5_PTR_POSTINC(g_game_state_hi.gdl, Gfx);
            _g->w0 = GBI_SETOTHERMODE_H_DOOR_B;
            _g->w1 = GBI_SETOTHERMODE_H_DOOR_B_LO;
        }
        doortrans_render_objects();
        if (F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneFrameView)->frame_counter > DOOR_MSG_FRAME_MIN && F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneFrameView)->frame_counter < DOOR_MSG_FRAME_MAX) {
            if (g_game_state_save_hi.door_id == DOOR_MSG_ID_A) {
                font_draw_encoded_str(DOOR_MSG_X, DOOR_MSG_Y_BOT, &k_doortrans_msg_str_blob[k_doortrans_msg_str_offs[0]], DOOR_FONT_DRAW_FLAGS);
            }
            if (g_game_state_save_hi.door_id == DOOR_MSG_ID_B) {
                font_draw_encoded_str(DOOR_MSG_X, DOOR_MSG_Y_TOP, &k_doortrans_msg_str_blob[k_doortrans_msg_str_offs[1]], DOOR_FONT_DRAW_FLAGS);
                font_draw_encoded_str(DOOR_MSG_X, DOOR_MSG_Y_BOT, &k_doortrans_msg_str_blob[k_doortrans_msg_str_offs[2]], DOOR_FONT_DRAW_FLAGS);
            }
        }
        gfx_cam_flush_state();
        F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneFrameView)->frame_counter++;
        task_sleep(1);
    }
    g_doortrans_active_flag = 0;
}

void doortrans_step_script_threads(void) {
    u32 i;

    ((ScdVmDoorStepView *)g_scd_vm_work)->is_door_script = 1;
    ((ScdVmDoorStepView *)g_scd_vm_work)->script_base_addr = F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8) + DOOR_SCD_BUF_OFS);
    for (i = DOOR_SCD_THREAD_START; i < DOOR_SCD_THREAD_END_U; i++) {
        ScriptCtx *p = &((ScdVmDoorStepView *)g_scd_vm_work)->ctx[i];
        if (p->active != 0) {
            s32 ret;
        again:
            ret = F5_FPTR_GET(k_scd_opcode_handler_table[*F5_PTR_GET(p->pc, u8)], k_scd_opcode_handler_table_PcFn)(p);
            if (ret == 1) {
                goto again;
            }
            if (ret == 2) {
                continue;
            }
            if (p->call_depth[p->stack_depth] >= 0) {
                F5_PTR_SET(p->pc, u8, F5_PTR_GET(*F5_PTR_ADD(p->ret_stack_ptr, ScdRetStackCell, -1), u8));
                p->call_depth[p->stack_depth]--;
                goto again;
            }
        }
    }
}

void doortrans_cleanup_and_exit(void) {
    do {
        if (fade_is_channel_done(0) != 0) break;
        task_sleep(1);
    } while (1);
    fade_start_channel(DOOR_FADE_SPEED, 0, 7, 1);
    fade_set_channel_rect(0, S16_MAX_VAL, HALFWORD_MASK, NULL);
    if (F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneSpawnView)->sfx_pending_flag != 0) {
        sndmgr_queue_sfx_3d(DOOR_SFX_CLOSE, &g_player_pos);
    }
    t64rq_unregister_tex_range(F5_PTR_GET(g_doortrans_tex_range_start, u8), F5_PTR_GET(g_doortrans_tex_range_end, u8), &k_tag_door_tex);
    g_game_state.engine_flags &= DOOR_ENG_FLG_ACTIVE_MASK;
    task_exit();
}

void doortrans_render_objects(void) {
    s32 pad[10];
    char buf[152];
    DoorRenderObj *p;
    s32 diff;
    s32 i;
    s32 six;

    p = F5_PTR_GET(g_doortrans_obj_ptrs[0], DoorRenderObj);
    diff = (s32)F5_PTR_ADDR(F5_PTR_GET(g_doortrans_heap_cursor, u8)) - g_doortrans_heap_start;
    if (g_doortrans_heap_peak_used < diff) {
        g_doortrans_heap_peak_used = diff;
    }
    if (g_debug_hud_enable != 0) {
        sprintf(buf, (const char *)&k_fmt_doortrans_debug_stats, g_romdma_max_depth, g_rdt_load_step_counters[0], g_rdt_load_step_counters[1], g_rdt_load_step_counters[2], g_rdt_load_step_counters[3], g_rdt_load_step_counters[4]);
        msg_printf_small(DOOR_DEBUG_HUD_X, DOOR_DEBUG_HUD_Y, 0, 0, buf);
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
    } while (i < DOOR_OBJ_MAX_COUNT);
}

void doortrans_setup_obj_lights(DoorLightObj *obj, s32 mesh_idx) {
    DoorSceneLightSrc *src = F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneLightSrc);
    DoorObjLights *lights;
    u8 *p;
    s32 i, j;

    obj->tex_vram_start = src->tex_vram_start;
    obj->tex_vram_end = src->tex_vram_end;
    obj->tex_extra = src->tex_extra;
    F5_PTR_SET(obj->model_hdr, DoorModelHeader, F5_PTR_GET(src->model_hdr, DoorModelHeader));
    obj->prim_flag_a = src->prim_flag_a;
    obj->prim_flag_b = src->prim_flag_b;
    obj->mesh_idx = src->mesh_idx;
    F5_PTR_SET(obj->mesh_ptr, void, F5_PTR_GET(src->mesh_ptr, void));
    p = F5_PTR_GET(F5_PTR_GET(src->model_hdr, DoorModelHeader)->mesh_table, u8) + (mesh_idx << 4);
    obj->mesh_idx = -1;
    F5_PTR_SET(obj->mesh_ptr, void, p);

    lights = &obj->lights;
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
            d = DOOR_LIGHT_DIR_SCALE_F / d;
        } else {
            d = 0.0f;
        }
        lights->l[i].dir[0] = (s8)(d * dx);
        lights->l[i].dir[1] = (s8)(d * dy);
        lights->l[i].dir[2] = (s8)(d * dz);
        lights->a_col[i] = DOOR_LIGHT_AMB_LEVEL;
        lights->a_colc[i] = DOOR_LIGHT_AMB_LEVEL;
    }
    lights->num = 3;
}

s32 doortrans_scd_spawn_obj(ScriptCtx *ctx) {
    s32 *parent_mtx;
    DoorSpawnObj *obj;
    s32 flags_i;
    u16 flags;
    DoorSpawnCmd *cmd;

    cmd = (DoorSpawnCmd *)F5_PTR_GET(ctx->pc, u8);
    obj = F5_PTR_GET(g_doortrans_obj_ptrs[cmd->obj_idx], DoorSpawnObj);
    obj->model_flags = cmd->model_flags;
    obj->extra_param = cmd->extra_param;
    obj->active = cmd->active;
    obj->mesh_idx = cmd->mesh_idx;
    flags = cmd->obj_flags;
    obj->obj_flags = flags;
    obj->depth_offset = cmd->depth_offset;
    obj->pos_x = cmd->pos_x;
    obj->pos_y = cmd->pos_y;
    obj->pos_z = cmd->pos_z;
    obj->rot_x = cmd->rot_x;
    obj->rot_y = cmd->rot_y;
    flags_i = flags;
    obj->rot_z = cmd->rot_z;
    if (flags_i & DOOR_OBJ_FLG_HAS_PARENT) {
        parent_mtx = F5_PTR_GET(g_doortrans_obj_ptrs[flags_i & BIT_MASK_4], DoorSpawnObj)->world_mtx;
    } else {
        parent_mtx = &k_gte_identity_mtx;
    }
    F5_PTR_SET(obj->parent_mtx, s32, parent_mtx);
    if (flags_i & DOOR_OBJ_FLG_QUEUE_SFX) {
        F5_PTR_GET(g_doortrans_scene_ctx, DoorSceneSpawnView)->sfx_pending_flag = 1;
    }
    F5_PTR_SET(ctx->pc, u8, (u8 *)(cmd + 1));
    doortrans_setup_obj_lights((DoorLightObj *)obj, obj->mesh_idx);
    return 1;
}
