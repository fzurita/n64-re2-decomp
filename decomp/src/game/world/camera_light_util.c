/* game/world/camera_light_util.c (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define MDL_VER_EXT_TEX           0x12D
#define MDL_VER_OBJ_EXTRA         0x140
#define LIGHT_DIR_SCALE_F         120.0f
#define CAM_PROBE_RADIUS_SCALE    0xB3
#define CAM_ZONE_ENTRY_SIZE       0x14
#define CAM_LOD_EM_ID_MAX         0x40
#define CAM_LOD_MAX_SCORE         20
#define GAME_FLG_LOD_PENALTY_HI   0x00080000
#define GAME_FLG_LOD_PENALTY_WPN  0x10
#define SYS_FLG_LOD_PENALTY       9
#define SYS_FLG_SKIP_BG_LOAD      0x20000000
#define BSWAP_MID_BYTE_MASK       0xFF00
#define BSWAP_SHIFT_16            16
#define BSWAP_SHIFT_24            24
#define MDL_OBJ_ENTRY_BYTES       16
#define MDL_MESH_PART_BYTES       16
#define MDL_VTX_ENTRY_BYTES       16
#define MDLUTIL_CLONE_SCHED_GUARD(addr, entry_ptr) if (((u32)(addr) << 1) & 1U) { s32 t = (s32)(addr); t = (t ^ 1) + 3; t = (t ^ 2) + 3; t = (t ^ 3) + 3; t = (t ^ 4) + 3; t = (t ^ 5) + 3; t = (t ^ 6) + 3; t = (t ^ 7) + 3; t = (t ^ 8) + 3; t = (t ^ 9) + 3; t = (t ^ 10) + 3; t = (t ^ 11) + 3; t = (t ^ 12) + 3; t = (t ^ 13) + 3; t = (t ^ 14) + 3; t = (t ^ 15) + 3; t = (t ^ 16) + 3; t = (t ^ 17) + 3; t = (t ^ 18) + 3; t = (t ^ 19) + 3; t = (t ^ 20) + 3; t = (t ^ 21) + 3; t = (t ^ 22) + 3; t = (t ^ 23) + 3; t = (t ^ 24) + 3; t = (t ^ 25) + 3; t = (t ^ 26) + 3; t = (t ^ 27) + 3; t = (t ^ 28) + 3; t = (t ^ 29) + 3; t = (t ^ 30) + 3; t = (t ^ 31) + 3; t = (t ^ 32) + 3; t = (t ^ 33) + 3; t = (t ^ 34) + 3; t = (t ^ 35) + 3; t = (t ^ 36) + 3; t = (t ^ 37) + 3; t = (t ^ 38) + 3; t = (t ^ 39) + 3; t = (t ^ 40) + 3; t = (t ^ 41) + 3; t = (t ^ 42) + 3; t = (t ^ 43) + 3; t = (t ^ 44) + 3; t = (t ^ 45) + 3; t = (t ^ 46) + 3; t = (t ^ 47) + 3; t = (t ^ 48) + 3; t = (t ^ 49) + 3; t = (t ^ 50) + 3; t = (t ^ 51) + 3; t = (t ^ 52) + 3; t = (t ^ 53) + 3; t = (t ^ 54) + 3; t = (t ^ 55) + 3; t = (t ^ 56) + 3; t = (t ^ 57) + 3; t = (t ^ 58) + 3; t = (t ^ 59) + 3; t = (t ^ 60) + 3; t = (t ^ 61) + 3; t = (t ^ 62) + 3; t = (t ^ 63) + 3; t = (t ^ 64) + 3; t = (t ^ 65) + 3; t = (t ^ 66) + 3; t = (t ^ 67) + 3; t = (t ^ 68) + 3; t = (t ^ 69) + 3; t = (t ^ 70) + 3; return F5_PTR(void, t + (s32)F5_PTR_ADDR(entry_ptr)); }

typedef struct {
    F5_PTR_CELL(void) vtx_ptr;
    F5_PTR_CELL(void) nrm_ptr;
    F5_PTR_CELL(void) prim_ptr;
    F5_PTR_CELL(void) extra_ptr;
} MdlPrimGroup;
typedef struct {
    s32 count;
    F5_PTR_CELL(MdlPrimGroup) prim_groups;
    F5_PTR_CELL(MdlPrimGroup) alt_prim_groups;
    F5_PTR_CELL(void) extra_data;
} MdlObjectEntry;
typedef struct {
    s16 ver;
    s16 flag;
    s32 count;
    F5_PTR_CELL(MdlObjectEntry) entries;
    F5_PTR_CELL(void) extra_ptr;
    F5_PTR_CELL(F5_PTR_CELL(void)) tex_list;
    s32 tex_count;
} MdlFileHeader;
typedef struct {
    F5_PTR_CELL(void) vtx_data;
    u8 pad4[0xA];
    s16 vtx_count;
} MdlCloneMeshPart;
typedef struct {
    s32 sub_count;
    F5_PTR_CELL(MdlCloneMeshPart) subs;
    u32 tex_info;
    u32 dynamic_flag;
} MdlCloneObjEntry;
typedef struct {
    u32 ver_flags;
    s32 cnt;
    F5_PTR_CELL(MdlCloneObjEntry) entries;
    u32 extra_ptr;
    u32 tex_list;
    u32 tex_count;
} MdlCloneFileHdr;
typedef struct {
    u8 pad0[0x78];
    u8 vtx_work[0x40];
    u32 mesh_a;
    u32 mesh_b;
    u32 padC0;
    F5_PTR_CELL(MdlCloneFileHdr) mdl_hdr;
    u8 padC8[0xC];
    u16 param_a;
    u16 param_b;
    u32 param_c;
    u32 param_d;
} MdlCloneInstance;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VEC;
typedef struct {
    u8 pad0[0x40];
    u8 n64_view_mtx[0x40];
    VEC eye;
    VEC target;
} GfxCameraLookAtState;
typedef struct {
    u8 pad[0x80];
    s32 a[3];
    s32 b[3];
} GfxCameraEyeTarget;
typedef struct {
    s32 x, y, z;
} VECTOR;
typedef struct {
    u8 pad[0x19A41];
    u8 mirror_axis_mode;
} GameStateMirror;
typedef struct {
    u8 flags;
    u8 type[3];       /* 0x01..0x03 */
    u8 col[3][3];     /* 0x04..0x0C */
    u8 amb[3];        /* 0x0D..0x0F */
    s16 pos[3][3];    /* 0x10..0x21 */
    u16 rad[3];       /* 0x22..0x27 */
} LightRoom;
typedef struct {
    u8 pad[0x2C];
    F5_PTR_CELL(LightRoom) lights;
} RdtLightHeader;
typedef struct {
    u8 pad[0x1827C];
    F5_PTR_CELL(RdtLightHeader) rdt_hdr;
    u8 pad2[0x215FC - 0x18280];
    s16 cam_id;
} GameStateLights;
typedef struct {
    u8 col1[4];       /* 0x00 */
    u8 col2[4];       /* 0x04 */
    s8 dir[4];        /* 0x08 */
    u8 pad[4];        /* 0x0C */
} LightEntry;
typedef struct {
    u8 amb1[4];       /* 0x00 */
    u8 amb2[4];       /* 0x04 */
    LightEntry l[3];  /* 0x08..0x37 */
    s32 num;          /* 0x38 */
} LightOut;
typedef struct {
    s16 rx;
    s16 ry;
    s32 rz_pad;
} RotYVec;
typedef struct {
    s16 rx;
    s16 ry;
    s16 rz;
    s16 pad;
} RotYMtxVec;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} Vec3i;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    u8 pad0[0x2A];
    u16 pos_x_lo;
    u8 pad1[0x32 - 0x2C];
    u16 pos_z_lo;
    u8 pad2[0x66 - 0x34];
    s16 yaw;
    u8 pad3[0x12C - 0x68];
    u16 probe_radius;
    u8 pad4[0x1F8 - 0x12E];
    s16 probe_x;
    u8 pad5[2];
    s16 probe_z;
} ActorProbeWork;
typedef struct {
    u8 active_flag;
    u8 floor_id;
    u8 from_cam_id;
    u8 to_cam_id;
    u8 pad4[0x10];
} CamEntry;
typedef struct {
    u8 pad0[0x18294];
    F5_PTR_CELL(CamEntry) cam_zone_ptr;
    u8 pad18298[0x1810];
    s32 player_pos_x;
    u8 pad19AAC[0x176];
    u8 player_floor;
    u8 pad19C23[0x79D9];
    s16 cam_id;
} GameStateCamZones;
typedef struct {
    u16 flags;
    u16 fov_raw;
    u8 eye_pos[0xC];
    u8 target_pos[0x10];
} RdtCamCutParam;
typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(RdtCamCutParam) cam_cuts;
} RdtCamCutHeader;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(RdtCamCutHeader) rdt_hdr;
    u8 pad1[0x14];
    s32 cam_zone_ptr;
    u8 pad2[0x9364];
    s16 cam_id;
} GameStateCamSwitch;
typedef struct {
    u8 pad[0x28];
    F5_PTR_CELL(void) cam_zones;
} RdtCamZoneHeader;
typedef struct {
    u8 pad[0x1827C];
    F5_PTR_CELL(RdtCamZoneHeader) rdt_hdr;
} GameStateZoneLookup;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Rect16;
typedef struct {
    u8 pad0[4];
    s16 x0, z0;
    s16 x1, z1;
    s16 x2, z2;
    s16 x3, z3;
} Quad16;
typedef struct {
    s16 x;
    s16 z;
} Pt2S;
typedef struct {
    u8 pad0[4];
    Pt2S pts[4];
} QuadArea;
typedef struct {
    u8 pad0[0x290];
    F5_PTR_CELL(QuadArea) cur_cam_quad;
} GameStateHiZone;
typedef struct {
    u32 flags;
    u8 pad04[4];
    u8 enemy_id;
} EnemyPtr;
typedef struct {
    u8 pad0[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(EnemyPtr)) enemy_list_end;
    u8 pad18290[0x17AC];
    u32 sys_flags;
    u8 pad19A40[0x1C];
    u32 game_flags;
    u8 pad19A60[0x2E0];
    F5_PTR_CELL(EnemyPtr) enemy_list[1];
    u8 pad19D44[0x78B4];
    s16 stage_id;
    s16 room_id;
    s16 cam_id;
} GameStateLodBudget;
typedef struct {
    u8 pad0[0x80];
    s32 eye_x;
    s32 eye_y;
    s32 eye_z;
    s32 target_x;
    s32 target_y;
    s32 target_z;
} GfxCameraCoords;
typedef struct {
    f32 alt_weight;
    f32 base_weight;
} WeightPair;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
    u8 pad1[0x7BB8];
    s16 stage_id;
    s16 room_id;
    s16 cam_id;
} GameStateBgLoad;

extern u32 g_gfx_fb_width;
extern u32 g_gfx_fb_height;
extern F5_PTR_CELL(s32) g_gfx_bg_color_buf_0;
extern F5_PTR_CELL(s32) g_gfx_bg_color_buf_1;
extern MATRIX k_gte_identity_mtx;
extern MATRIX g_cam_view_mtx;
extern s32 g_camutil_lookat_dist;
extern MATRIX g_cam_mirror_view_mtx;
extern s32 g_gfx_mirror_view_mtx;
extern GameStateHiZone g_game_state_hi;
extern F5_PTR_CELL(F5_PTR_CELL(s8)) k_camutil_room_lod_bias_ptrs[];
extern WeightPair k_camutil_em_lod_weight_table[];
extern u8 k_camutil_wpn_lod_penalty_table[];
extern u8 g_stat_work_equipped_wpn_id;
extern u8 g_cam_cut_pending_flag;
extern F5_PTR_CELL(F5_PTR_CELL(u16)) k_camutil_room_bg_rom_id_ptrs[];
extern u8 g_game_state[];
extern u8 g_gfx_camera_state[];

extern void *memcpy(void *, const void *, unsigned long);
extern void *em_mgr_alloc_mesh_vtx_buf(void *, void *);
extern s32 gte_sqrt_u32(s32);
extern void gte_mul_matrix_asm(MATRIX *, MATRIX *);
extern void mtx43_to_n64_scaled(f32 *, void *, s32);
extern f32 sqrtf(f32);
extern void re2_memset(void *, s32, s32);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern s16 gte_ratan2(s32, s32);
extern s32 gte_sqrt_q12(s32);
extern void gte_mtx_transpose(MATRIX *, MATRIX *);
extern void gte_mtx_orthonormalize_y(MATRIX *, MATRIX *);
extern void gte_apply_matrix_asm(MATRIX *, SVECTOR *, Vec3i *);
extern void gte_apply_matrix_lv_asm(MATRIX *, void *, s32 *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void *gte_mtx_mul_inplace(void *, void *);
extern void main_queue_video_mode(s32);
extern void main_set_room_camera_cut(s32);
extern void gfx_cam_set_projection(s32);
extern void bg_mask_rasterize_zbuf(s32);
extern void se_bank_update_3d_listener(void *, void *);
extern void main_queue_bg_image(u16);
extern void main_request_bg_zbuf_clear(void);
void camutil_switch_camera_cut(s32 cam_id);
void *camutil_find_zone_list_for_cam(s32 cam_id);
s32 geom2d_point_in_quad(Vec32 *pt, Quad16 *quad);
s32 camutil_calc_lod_budget(void);

void camutil_clear_framebuffers(void) {
    s32 *p;
    u32 n;

    p = F5_PTR_GET(g_gfx_bg_color_buf_0, s32);
    n = (g_gfx_fb_width * g_gfx_fb_height) >> 1;
    while (n--) {
        *p++ = 0;
    }
    if (F5_PTR_GET(g_gfx_bg_color_buf_1, s32) != 0) {
        p = F5_PTR_GET(g_gfx_bg_color_buf_1, s32);
        n = (g_gfx_fb_width * g_gfx_fb_height) >> 1;
        while (n--) {
            *p++ = 0;
        }
    }
}

void camutil_byte_copy(u8 *dst, u8 *src, s32 len) {
    u32 end_addr;
    u8 *dst_cur;
    u8 *src_cur;

    dst_cur = dst;
    src_cur = src;
    end_addr = F5_PTR_ADDR(dst_cur + len);
    do {
        *dst_cur = *src_cur;
        dst_cur += 1;
        src_cur += 1;
    } while (F5_PTR_ADDR(dst_cur) < end_addr);
}

void camutil_zero_words(u32 *dst, u32 count) {
    do {
        *dst++ = 0;
    } while (--count != 0);
}

void camutil_vram_sync_noop(void) {

}

void mdlutil_fixup_model_ptrs(MdlFileHeader *hdr) {
    MdlObjectEntry *ent;
    MdlPrimGroup *sub;
    F5_PTR_CELL(void) *pp;
    s32 i, j;

    if (hdr->flag == 0) {
        F5_PTR_SET(hdr->entries, MdlObjectEntry, (MdlObjectEntry *)((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(hdr->entries, MdlObjectEntry))));
        if (hdr->ver >= MDL_VER_EXT_TEX) {
            F5_PTR_SET(hdr->extra_ptr, void, F5_PTR_GET(hdr->extra_ptr, void) ? ((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(hdr->extra_ptr, void))) : NULL);
            F5_PTR_SET(hdr->tex_list, F5_PTR_CELL(void), F5_PTR_GET(hdr->tex_list, F5_PTR_CELL(void)) ? (F5_PTR_CELL(void) *)((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(hdr->tex_list, F5_PTR_CELL(void)))) : NULL);
            pp = F5_PTR_GET(hdr->tex_list, F5_PTR_CELL(void));
            i = hdr->tex_count;
            if (pp != NULL) {
                while (--i != -1) {
                    F5_PTR_SET(*pp, void, (u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(*pp, void)));
                    pp++;
                }
            }
        }
        ent = F5_PTR_GET(hdr->entries, MdlObjectEntry);
        i = hdr->count;
        for (;;) {
            i--;
            if (i == -1) {
                goto done;
            }
            if (hdr->ver >= MDL_VER_OBJ_EXTRA) {
                F5_PTR_SET(ent->extra_data, void, F5_PTR_GET(ent->extra_data, void) ? ((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(ent->extra_data, void))) : NULL);
            }
            F5_PTR_SET(ent->prim_groups, MdlPrimGroup, (MdlPrimGroup *)((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(ent->prim_groups, MdlPrimGroup))));
            sub = F5_PTR_GET(ent->prim_groups, MdlPrimGroup);
            j = ent->count;
            while (--j != -1) {
                F5_PTR_SET(sub->vtx_ptr, void, F5_PTR_GET(sub->vtx_ptr, void) ? ((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(sub->vtx_ptr, void))) : NULL);
                F5_PTR_SET(sub->nrm_ptr, void, F5_PTR_GET(sub->nrm_ptr, void) ? ((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(sub->nrm_ptr, void))) : NULL);
                F5_PTR_SET(sub->prim_ptr, void, F5_PTR_GET(sub->prim_ptr, void) ? ((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(sub->prim_ptr, void))) : NULL);
                sub++;
            }
            if (F5_PTR_GET(ent->alt_prim_groups, MdlPrimGroup) != NULL) {
                F5_PTR_SET(ent->alt_prim_groups, MdlPrimGroup, (MdlPrimGroup *)((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(ent->alt_prim_groups, MdlPrimGroup))));
                sub = F5_PTR_GET(ent->alt_prim_groups, MdlPrimGroup);
                j = ent->count;
                while (--j != -1) {
                    F5_PTR_SET(sub->vtx_ptr, void, F5_PTR_GET(sub->vtx_ptr, void) ? ((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(sub->vtx_ptr, void))) : NULL);
                    F5_PTR_SET(sub->nrm_ptr, void, F5_PTR_GET(sub->nrm_ptr, void) ? ((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(sub->nrm_ptr, void))) : NULL);
                    F5_PTR_SET(sub->prim_ptr, void, F5_PTR_GET(sub->prim_ptr, void) ? ((u8 *)hdr + F5_PTR_ADDR(F5_PTR_GET(sub->prim_ptr, void))) : NULL);
                    sub++;
                }
            }
            ent++;
        }
    }
    return;
done:
    hdr->flag = 1;
}

void *mdlutil_clone_model_instance(MdlCloneInstance *src, MdlCloneInstance *dst, void *buf_ptr) {
    u32 buf_addr = F5_PTR_ADDR(buf_ptr);
    MdlCloneFileHdr *hdr;
    MdlCloneObjEntry *entry;
    s32 cnt;
    s32 found;

    dst->mesh_a = src->mesh_a;
    dst->mesh_b = src->mesh_b;
    dst->param_a = src->param_a;
    dst->param_b = src->param_b;
    dst->param_d = src->param_d;
    dst->param_c = src->param_c;

    hdr = F5_PTR_GET(src->mdl_hdr, MdlCloneFileHdr);
    cnt = hdr->cnt;
    entry = F5_PTR_GET(hdr->entries, MdlCloneObjEntry);
    found = 0;
    for (cnt--; cnt != -1; cnt--) {
        if (entry->dynamic_flag != 0) {
            do { found++; } while (0);
        }
        entry++;
    }
    if (found == 0) {
        F5_PTR_SET(dst->mdl_hdr, MdlCloneFileHdr, F5_PTR_GET(src->mdl_hdr, MdlCloneFileHdr));
        return em_mgr_alloc_mesh_vtx_buf(dst->vtx_work, F5_PTR(void, buf_addr));
    } {
        MdlCloneFileHdr *new_hdr;
        MdlCloneObjEntry *new_entries;
        MdlCloneObjEntry *src_entries;

        MDLUTIL_CLONE_SCHED_GUARD(buf_addr, entry)
        buf_addr = (buf_addr + 7) & ~7;
        new_hdr = F5_PTR(MdlCloneFileHdr, buf_addr);
        src_entries = F5_PTR_GET(hdr->entries, MdlCloneObjEntry);
        *new_hdr = *hdr;
        buf_addr = (F5_PTR_ADDR(new_hdr + 1) + 7) & ~7;
        new_entries = F5_PTR(MdlCloneObjEntry, buf_addr);
        memcpy(new_entries, src_entries, hdr->cnt * MDL_OBJ_ENTRY_BYTES);
        cnt = new_hdr->cnt;
        buf_addr += hdr->cnt * MDL_OBJ_ENTRY_BYTES;
        F5_PTR_SET(new_hdr->entries, MdlCloneObjEntry, new_entries);
        while (1) {
            cnt--;
            if (cnt == -1) break;
            if (new_entries->dynamic_flag != 0) {
                MdlCloneMeshPart *sub;
                s32 sub_cnt;
                void *src_sub;

                buf_addr = (buf_addr + 7) & ~7;
                sub = F5_PTR(MdlCloneMeshPart, buf_addr);
                sub_cnt = new_entries->sub_count;
                src_sub = F5_PTR_GET(new_entries->subs, MdlCloneMeshPart);
                F5_PTR_SET(new_entries->subs, MdlCloneMeshPart, sub);
                buf_addr += sub_cnt * MDL_MESH_PART_BYTES;
                memcpy(sub, src_sub, sub_cnt * MDL_MESH_PART_BYTES);
                for (sub_cnt--; sub_cnt != -1; sub_cnt--) {
                    buf_addr = (buf_addr + 7) & ~7;
                    memcpy(F5_PTR(void, buf_addr), F5_PTR_GET(sub->vtx_data, void), sub->vtx_count * MDL_VTX_ENTRY_BYTES);
                    F5_PTR_SET(sub->vtx_data, void, F5_PTR(void, buf_addr));
                    buf_addr += sub->vtx_count * MDL_VTX_ENTRY_BYTES;
                    sub++;
                }
            }
            new_entries++;
            if (((u32)buf_addr << 1) & 1U) return F5_PTR(void, buf_addr + (buf_addr ^ 1));
        }
        F5_PTR_SET(dst->mdl_hdr, MdlCloneFileHdr, new_hdr);
    }
    return em_mgr_alloc_mesh_vtx_buf(dst->vtx_work, F5_PTR(void, buf_addr));
}

void camutil_noop_a(void) {

}

void camutil_noop_b(void) {

}

void camutil_noop_c(void) {

}

void camutil_set_lookat_matrix(VEC *eye, VEC *target) {
    f32 mf[12];
    MATRIX mat;
    VEC neg;
    f32 unused[16];
    f32 *mf_ptr = mf;
    s32 dist, dist_xz;
    s32 dx, dy, dz;
    s32 dx2, dy2, dz2;
    s32 sin_x, cos_x;

    ((GfxCameraLookAtState *)g_gfx_camera_state)->eye.x = eye->x;
    ((GfxCameraLookAtState *)g_gfx_camera_state)->eye.y = eye->y;
    ((GfxCameraLookAtState *)g_gfx_camera_state)->eye.z = eye->z;
    ((GfxCameraLookAtState *)g_gfx_camera_state)->target.x = target->x;
    ((GfxCameraLookAtState *)g_gfx_camera_state)->target.y = target->y;
    ((GfxCameraLookAtState *)g_gfx_camera_state)->target.z = target->z;

    g_cam_view_mtx = k_gte_identity_mtx;

    dx = target->x - eye->x;
    dy = target->y - eye->y;
    dz = target->z - eye->z;
    dx2 = dx * dx;
    dy2 = dy * dy;
    dz2 = dz * dz;

    dist = gte_sqrt_u32(dx2 + dy2 + dz2);
    sin_x = (dy << 12) / dist;
    g_camutil_lookat_dist = dist;
    dist_xz = gte_sqrt_u32(dx2 + dz2);
    cos_x = (dist_xz << 12) / dist;

    mat = k_gte_identity_mtx;
    mat.m[1][1] = cos_x;
    mat.m[2][2] = cos_x;
    mat.m[1][2] = -sin_x;
    mat.m[2][1] = sin_x;
    gte_mul_matrix_asm(&g_cam_view_mtx, &mat);

    if (dist_xz != 0) {
        s32 cos_y = (dz << 12) / dist_xz;
        s32 sin_y = (dx << 12) / dist_xz;
        mat = k_gte_identity_mtx;
        mat.m[0][0] = cos_y;
        mat.m[2][2] = cos_y;
        mat.m[0][2] = -sin_y;
        mat.m[2][0] = sin_y;
        gte_mul_matrix_asm(&g_cam_view_mtx, &mat);
    }

    neg.x = -eye->x;
    neg.y = -eye->y;
    neg.z = -eye->z;
    gte_apply_matrix_lv_asm(&g_cam_view_mtx, &neg, g_cam_view_mtx.t);

    mf[0] = g_cam_view_mtx.m[0][0] * (1.0 / 4096.0);
    mf[1] = -g_cam_view_mtx.m[1][0] * (1.0 / 4096.0);
    mf[2] = -g_cam_view_mtx.m[2][0] * (1.0 / 4096.0);
    mf[3] = g_cam_view_mtx.m[0][1] * (1.0 / 4096.0);
    mf[4] = -g_cam_view_mtx.m[1][1] * (1.0 / 4096.0);
    mf[5] = -g_cam_view_mtx.m[2][1] * (1.0 / 4096.0);
    mf[6] = g_cam_view_mtx.m[0][2] * (1.0 / 4096.0);
    mf[7] = -g_cam_view_mtx.m[1][2] * (1.0 / 4096.0);
    mf[8] = -g_cam_view_mtx.m[2][2] * (1.0 / 4096.0);
    mf[9] = g_cam_view_mtx.t[0];
    mf[10] = -g_cam_view_mtx.t[1];
    mf[11] = -g_cam_view_mtx.t[2];

    mtx43_to_n64_scaled(mf_ptr, ((GfxCameraLookAtState *)g_gfx_camera_state)->n64_view_mtx, 1);
}

void camutil_get_eye_and_target(s32 *out_eye, s32 *out_target) {
    out_eye[0] = ((GfxCameraEyeTarget *)g_gfx_camera_state)->a[0];
    out_eye[1] = ((GfxCameraEyeTarget *)g_gfx_camera_state)->a[1];
    out_eye[2] = ((GfxCameraEyeTarget *)g_gfx_camera_state)->a[2];
    out_target[0] = ((GfxCameraEyeTarget *)g_gfx_camera_state)->b[0];
    out_target[1] = ((GfxCameraEyeTarget *)g_gfx_camera_state)->b[1];
    out_target[2] = ((GfxCameraEyeTarget *)g_gfx_camera_state)->b[2];
}

void camutil_set_mirror_matrix(VECTOR *eye, VECTOR *target) {
    f32 mtxf[12];
    MATRIX m;
    VECTOR v;
    s32 unused[16];
    s32 dx, dy, dz;
    s32 dx2, dz2;
    s32 dist, dist_xz;
    s32 sin_x, cos_x;

    g_cam_mirror_view_mtx = k_gte_identity_mtx;
    dx = target->x - eye->x;
    dx2 = dx * dx;
    dy = target->y - eye->y;
    dz = target->z - eye->z;
    dz2 = dz * dz;
    dist = gte_sqrt_u32(dx2 + dy * dy + dz2);
    sin_x = (dy << 12) / dist;
    g_camutil_lookat_dist = dist;
    dist_xz = gte_sqrt_u32(dx2 + dz2);
    cos_x = (dist_xz << 12) / dist;

    m = k_gte_identity_mtx;
    m.m[1][1] = cos_x;
    m.m[2][2] = cos_x;
    m.m[1][2] = -sin_x;
    m.m[2][1] = sin_x;
    gte_mul_matrix_asm(&g_cam_mirror_view_mtx, &m);

    if (dist_xz != 0) {
        s32 cos_y = (dz << 12) / dist_xz;
        s32 sin_y = (dx << 12) / dist_xz;
        m = k_gte_identity_mtx;
        m.m[0][0] = cos_y;
        m.m[2][2] = cos_y;
        m.m[0][2] = -sin_y;
        m.m[2][0] = sin_y;
        gte_mul_matrix_asm(&g_cam_mirror_view_mtx, &m);
    }

    v.x = -eye->x;
    v.y = -eye->y;
    v.z = -eye->z;
    gte_apply_matrix_lv_asm(&g_cam_mirror_view_mtx, &v, g_cam_mirror_view_mtx.t);

    if (((GameStateMirror *)g_game_state)->mirror_axis_mode != 2) {
        g_cam_mirror_view_mtx.m[0][0] *= -1;
        g_cam_mirror_view_mtx.m[0][1] *= -1;
        g_cam_mirror_view_mtx.m[0][2] *= -1;
        g_cam_mirror_view_mtx.t[0] = -g_cam_mirror_view_mtx.t[0];
    } else {
        g_cam_mirror_view_mtx.m[1][0] *= -1;
        g_cam_mirror_view_mtx.m[1][1] *= -1;
        g_cam_mirror_view_mtx.m[1][2] *= -1;
        g_cam_mirror_view_mtx.t[1] = -g_cam_mirror_view_mtx.t[1];
    }

    mtxf[0] = (f32)(g_cam_mirror_view_mtx.m[0][0] / 4096.0);
    mtxf[1] = (f32)(-g_cam_mirror_view_mtx.m[1][0] / 4096.0);
    mtxf[2] = (f32)(-g_cam_mirror_view_mtx.m[2][0] / 4096.0);
    mtxf[3] = (f32)(g_cam_mirror_view_mtx.m[0][1] / 4096.0);
    mtxf[4] = (f32)(-g_cam_mirror_view_mtx.m[1][1] / 4096.0);
    mtxf[5] = (f32)(-g_cam_mirror_view_mtx.m[2][1] / 4096.0);
    mtxf[6] = (f32)(g_cam_mirror_view_mtx.m[0][2] / 4096.0);
    mtxf[7] = (f32)(-g_cam_mirror_view_mtx.m[1][2] / 4096.0);
    mtxf[8] = (f32)(-g_cam_mirror_view_mtx.m[2][2] / 4096.0);
    mtxf[9] = (f32)g_cam_mirror_view_mtx.t[0];
    mtxf[10] = (f32)(-g_cam_mirror_view_mtx.t[1]);
    mtxf[11] = (f32)(-g_cam_mirror_view_mtx.t[2]);
    mtx43_to_n64_scaled(mtxf, &g_gfx_mirror_view_mtx, 1);
}

void camutil_calc_actor_lights(LightOut *out_lights, VECTOR *actor_pos) {
    s32 d[3];
    u8 tmpc[4];
    LightRoom *lr;
    s32 i, j, k;
    s32 cnt;

    lr = &F5_PTR_GET(F5_PTR_GET(((GameStateLights *)g_game_state)->rdt_hdr, RdtLightHeader)->lights, LightRoom)[((GameStateLights *)g_game_state)->cam_id];
    cnt = 0;

    i = 0;
    while (1) {
        f32 fx, fy, fz, len, scale;
        if (i >= 3) {
            break;
        }
        if (lr->type[i] == 0) {
            s32 dist, rad, att;
            d[0] = (actor_pos->x - lr->pos[i][0]) >> 4;
            d[1] = (actor_pos->y - lr->pos[i][1]) >> 4;
            d[2] = (actor_pos->z - lr->pos[i][2]) >> 4;
            dist = gte_sqrt_u32(d[0] * d[0] + d[2] * d[2]);
            rad = lr->rad[i] >> 4;
            att = rad - dist;
            if (att < 0) {
                att = 0;
            }
            if (rad != 0) {
                tmpc[0] = (lr->col[i][0] * att) / rad;
                tmpc[1] = (lr->col[i][1] * att) / (lr->rad[i] >> 4);
                tmpc[2] = (lr->col[i][2] * att) / (lr->rad[i] >> 4);
                for (j = 0; j < 3; j++) {
                    out_lights->l[cnt].col1[j] = (lr->col[i][j] * att) / (lr->rad[i] >> 4);
                    out_lights->l[cnt].col2[j] = (lr->col[i][j] * att) / (lr->rad[i] >> 4);
                }
                out_lights->l[cnt].dir[0] = (-d[0]) >> 4;
                out_lights->l[cnt].dir[1] = (-d[1]) >> 4;
                out_lights->l[cnt].dir[2] = (-d[2]) >> 4;
                fx = (f32)(-d[0]);
                fy = (f32)(-d[1]);
                fz = (f32)(-d[2]);
                len = sqrtf(fx * fx + fy * fy + fz * fz);
                if (len > 1.0f) {
                    len = LIGHT_DIR_SCALE_F / len;
                } else {
                    len = 0.0f;
                }
                out_lights->l[cnt].dir[0] = (s8)(len * fx);
                out_lights->l[cnt].dir[1] = (s8)(len * fy);
                out_lights->l[cnt].dir[2] = (s8)(len * fz);
                cnt++;
            } else {
                *(u32 *)tmpc = 0;
            }
        } else {
            for (j = 0; j < 3; j++) {
                out_lights->l[cnt].col1[j] = lr->col[i][j];
                out_lights->l[cnt].col2[j] = lr->col[i][j];
            }
            fx = (f32)(-lr->pos[i][0]);
            fy = (f32)(-lr->pos[i][1]);
            fz = (f32)(-lr->pos[i][2]);
            len = sqrtf(fx * fx + fy * fy + fz * fz);
            if (len > 1.0f) {
                len = LIGHT_DIR_SCALE_F / len;
            } else {
                len = 0.0f;
            }
            out_lights->l[cnt].dir[0] = (s8)(len * fx);
            out_lights->l[cnt].dir[1] = (s8)(len * fy);
            out_lights->l[cnt].dir[2] = (s8)(len * fz);
            cnt++;
        }
        i++;
    }

    for (k = 0; k < 3; k++) {
        out_lights->amb1[k] = lr->amb[k];
        out_lights->amb2[k] = lr->amb[k];
    }
    if (cnt == 0) {
        for (j = 0; j < 3; j++) {
            out_lights->l[cnt].col1[j] = 0;
            out_lights->l[cnt].col2[j] = 0;
        }
        out_lights->l[cnt].dir[0] = 0;
        out_lights->l[cnt].dir[1] = 0;
        out_lights->l[cnt].dir[2] = 0;
        cnt++;
    }
    out_lights->num = cnt;
}

void camutil_noop_d(void *light_mtx) {
    (void)light_mtx;
}

void camutil_noop_e(void) {

}

void bitflag_set(void *bitset_addr, u32 bit_idx) {
    ((s32 *)bitset_addr)[bit_idx >> 5] |= S32_SIGN_BIT_U >> (bit_idx & BIT_MASK_5);
}

void bitflag_clear(void *bitset_addr, u32 bit_idx) {
    ((s32 *)bitset_addr)[bit_idx >> 5] &= ~(S32_SIGN_BIT_U >> (bit_idx & BIT_MASK_5));
}

s32 bitflag_test(void *bitset_addr, u32 bit_idx) {
    return (*(s32 *)((u8 *)bitset_addr + ((bit_idx >> 5) * 4))) & (S32_SIGN_BIT_U >> (bit_idx & BIT_MASK_5));
}

void camutil_rotate_vec_y(s16 yaw, void *in_vec, void *out_vec) {
    RotYVec rot;
    u8 rot_mtx[32];

    re2_memset(&rot, 0, 8);
    rot.ry = yaw;
    gte_rot_matrix_yxz(&rot, rot_mtx);
    gte_apply_matrix_sv_asm(rot_mtx, in_vec, out_vec);
}

void camutil_rotate_vec_y_mtx(s32 yaw, void *base_mtx, void *in_vec, void *out_vec) {
    RotYMtxVec rot;
    s32 rot_mtx[8];

    re2_memset(&rot, 0, sizeof(rot));
    rot.ry = yaw;
    gte_rot_matrix_yxz(&rot, rot_mtx);
    gte_mtx_mul_inplace(base_mtx, rot_mtx);
    gte_apply_matrix_sv_asm(rot_mtx, in_vec, out_vec);
}

void camutil_extract_euler_angles(Vec3i *origin, SVECTOR *out_euler, MATRIX *world_mtx, SVECTOR *rot_ofs) {
    MATRIX m1;
    MATRIX m2;
    SVECTOR sv;
    Vec3i v;
    s16 a, b, c;
    s32 d;

    m1.t[0] = origin->vx;
    m1.t[1] = origin->vy;
    m1.t[2] = origin->vz;
    gte_rot_matrix_yxz(rot_ofs, &m1);
    gte_mtx_mul_inplace(&m1, world_mtx);
    gte_mtx_orthonormalize_y(world_mtx, world_mtx);
    a = world_mtx->m[0][2];
    b = world_mtx->m[1][2];
    c = world_mtx->m[2][2];
    d = a * a;
    d += b * b;
    d += c * c;
    d = (a << FX_SHIFT) / (d / FX_ONE);
    out_euler->vx = gte_ratan2(-b, c);
    out_euler->vy = gte_ratan2(d, gte_sqrt_q12(FX_ONE - (d * d) / FX_ONE));
    out_euler->vz = 0;
    m1.t[0] = 0;
    m1.t[1] = 0;
    m1.t[2] = 0;
    gte_rot_matrix_yxz(out_euler, &m1);
    gte_mtx_transpose(&m1, &m2);
    sv.vx = world_mtx->m[0][0];
    sv.vy = world_mtx->m[1][0];
    sv.vz = world_mtx->m[2][0];
    gte_apply_matrix_asm(&m2, &sv, &v);
    out_euler->vz = gte_ratan2(v.vy, v.vx);
}

void camutil_calc_actor_probe_pos(ActorProbeWork *actor) {
    Vec3s v;

    v.x = (s32)(actor->probe_radius * CAM_PROBE_RADIUS_SCALE) >> 7;
    v.z = 0;
    camutil_rotate_vec_y(actor->yaw, &v, &v);
    actor->probe_x = actor->pos_x_lo + v.x;
    actor->probe_z = actor->pos_z_lo + v.z;
}

void camutil_prof_noop_a(void) {

}

void camutil_prof_noop_b(void) {

}

void camutil_prof_noop_c(void) {

}

void camutil_prof_noop_d(void) {

}

void camutil_prof_noop_e(void) {

}

void camutil_prof_noop_f(void) {

}

void camutil_prof_noop_g(void) {

}

s32 camutil_check_camera_zones(s32 force_switch) {
    GameStateCamZones *g = (GameStateCamZones *)g_game_state;
    CamEntry *p = F5_PTR_GET(g->cam_zone_ptr, CamEntry) + 1;

    while (p->from_cam_id == g->cam_id) {
        if (p->active_flag != 0) {
            if (p->floor_id == INVALID_IDX_U8 || p->floor_id == g->player_floor) {
                if (geom2d_point_in_quad((Vec32 *)&g->player_pos_x, (Quad16 *)p) != 0) {
                    camutil_switch_camera_cut(p->to_cam_id);
                    return 1;
                }
            }
        }
        p++;
    }
    if (force_switch != 0) {
        camutil_switch_camera_cut(g->cam_id);
        return 1;
    }
    return 0;
}

void camutil_switch_camera_cut(s32 cam_id) {
    GameStateCamSwitch *g = (GameStateCamSwitch *)g_game_state;

    main_set_room_camera_cut(cam_id);
    g->cam_zone_ptr = (s32)F5_PTR_ADDR(camutil_find_zone_list_for_cam(cam_id));
    if (F5_PTR_GET(g->rdt_hdr, RdtCamCutHeader) != NULL) {
        camutil_set_lookat_matrix((VEC *)F5_PTR_GET(F5_PTR_GET(g->rdt_hdr, RdtCamCutHeader)->cam_cuts, RdtCamCutParam)[g->cam_id].eye_pos, (VEC *)F5_PTR_GET(F5_PTR_GET(g->rdt_hdr, RdtCamCutHeader)->cam_cuts, RdtCamCutParam)[g->cam_id].target_pos);
        se_bank_update_3d_listener(F5_PTR_GET(F5_PTR_GET(g->rdt_hdr, RdtCamCutHeader)->cam_cuts, RdtCamCutParam)[g->cam_id].eye_pos, F5_PTR_GET(F5_PTR_GET(g->rdt_hdr, RdtCamCutHeader)->cam_cuts, RdtCamCutParam)[g->cam_id].target_pos);
        gfx_cam_set_projection(F5_PTR_GET(F5_PTR_GET(g->rdt_hdr, RdtCamCutHeader)->cam_cuts, RdtCamCutParam)[g->cam_id].fov_raw >> 7);
    }
    main_queue_video_mode(camutil_calc_lod_budget());
    bg_mask_rasterize_zbuf(0);
}

void *camutil_find_zone_list_for_cam(s32 cam_id) {
    u8 *zone_ptr;

    zone_ptr = (u8 *)F5_PTR_GET(F5_PTR_GET(((GameStateZoneLookup *)g_game_state)->rdt_hdr, RdtCamZoneHeader)->cam_zones, void);
    while (zone_ptr[2] != cam_id) {
        zone_ptr += CAM_ZONE_ENTRY_SIZE;
    }
    return zone_ptr;
}

s32 geom2d_point_in_quad(Vec32 *pt, Quad16 *quad) {
    s32 x0, dz, e1x, dx, e1z, e3x, e3z, z0, e2z, e2x;

    x0 = quad->x0;
    z0 = quad->z0;
    dz = pt->z - z0;
    e1x = quad->x1 - x0;
    dx = pt->x - x0;
    e1z = quad->z1 - z0;
    e3x = quad->x3 - x0;
    e3z = quad->z3 - z0;
    if (e1x * dz > e1z * dx || e3x * dz < e3z * dx) {
        return 0;
    }
    e2z = quad->z2 - z0;
    e2x = quad->x2 - x0;
    dz -= e2z;
    e1x -= e2x;
    dx -= e2x;
    e1z -= e2z;
    e3x -= e2x;
    e3z -= e2z;
    if (e1x * dz < e1z * dx || e3x * dz > e3z * dx) {
        return 0;
    }
    return 1;
}

s32 geom2d_point_in_rect(Vec32 *pt, Rect16 *rect) {
    if ((rect->w < (u32)(pt->x - rect->x)) || (rect->h < (u32)(pt->z - rect->z))) {
        return 0;
    }
    return 1;
}

f32 geom2d_dist_sq(f32 x1, f32 y1, f32 x2, f32 y2) {
    f32 dy;
    f32 dx;

    dx = x2 - x1;
    dy = y2 - y1;
    return (dx * dx) + (dy * dy);
}

f32 geom2d_point_to_seg_dist_sq(f32 x1, f32 y1, f32 x2, f32 y2, f32 px, f32 py) {
    f32 dx = x2 - x1;
    f32 dy = y2 - y1;
    f32 t = (px - x1) * dx + (py - y1) * dy;

    if (t == 0.0f) {
        if (px == x1) {
            return geom2d_dist_sq(px, py, x1, y1);
        } else {
            return geom2d_dist_sq(px, py, x2, y2);
        }
    }
    t = t / (dx * dx + dy * dy);
    if (t < 0.0f) {
        return geom2d_dist_sq(px, py, x1, y1);
    }
    if (t > 1.0f) {
        return geom2d_dist_sq(px, py, x2, y2);
    }
    return geom2d_dist_sq(x1, y1, x1 + t * dx, y1 + t * dy);
}

s32 camutil_calc_lod_budget(void) {
    GameStateLodBudget *g = (GameStateLodBudget *)g_game_state;
    s32 i;
    f32 sum = 0.0f;
    f32 min_d = -1.0f;
    F5_PTR_CELL(EnemyPtr) *ep;
    f32 ratio;
    f32 factor;
    s32 score;
    s8 *tbl;

    i = 0;
    while (1) {
        s32 next;
        QuadArea *q;
        f32 d;
        if (i >= 4) {
            break;
        }
        next = (i == 3) ? 0 : i + 1;
        q = F5_PTR_GET(g_game_state_hi.cur_cam_quad, QuadArea);
        d = geom2d_point_to_seg_dist_sq(
            (f32)q->pts[i].x, (f32)q->pts[i].z,
            (f32)q->pts[next].x, (f32)q->pts[next].z,
            (f32)((GfxCameraCoords *)g_gfx_camera_state)->eye_x, (f32)((GfxCameraCoords *)g_gfx_camera_state)->eye_z);
        if (min_d == -1.0f || d < min_d) {
            min_d = d;
        }
        i++;
    }

    min_d /= 1000000.0f;

    ep = g->enemy_list;
    while (1) {
        EnemyPtr *e;
        u8 id;
        s32 idx;
        if (ep == F5_PTR_GET(g->enemy_list_end, F5_PTR_CELL(EnemyPtr))) {
            break;
        }
        e = F5_PTR_GET(*ep, EnemyPtr);
        id = e->enemy_id;
        if (id != 0) {
            if (id < EM_ID_ZOMBIE_BRAD) {
                idx = 0;
            } else if (id < CAM_LOD_EM_ID_MAX) {
                idx = e->enemy_id - EM_ID_ZOMBIE_COP;
            } else {
                idx = 0;
            }
            if (e->flags & 2) {
                sum += k_camutil_em_lod_weight_table[idx].alt_weight;
            } else {
                sum += k_camutil_em_lod_weight_table[idx].base_weight;
            }
        }
        ep++;
    }

    {
        u32 dy, dx, dz;
        dy = ((GfxCameraCoords *)g_gfx_camera_state)->target_y - ((GfxCameraCoords *)g_gfx_camera_state)->eye_y;
        dy *= dy;
        dx = ((GfxCameraCoords *)g_gfx_camera_state)->target_x - ((GfxCameraCoords *)g_gfx_camera_state)->eye_x;
        dx *= dx;
        dz = ((GfxCameraCoords *)g_gfx_camera_state)->target_z - ((GfxCameraCoords *)g_gfx_camera_state)->eye_z;
        dz *= dz;
        ratio = ((f32)dy / ((f32)dx + (f32)dz)) * 1000.0f;
    }

    if (ratio < 2.25f) {
        factor = 0.9f;
    } else if (ratio < 16.0f) {
        factor = 0.75f;
    } else if (ratio < 100.0f) {
        factor = 0.55f;
    } else {
        factor = 0.45f;
    }

    if (((GfxCameraCoords *)g_gfx_camera_state)->target_y < ((GfxCameraCoords *)g_gfx_camera_state)->eye_y) {
        factor *= 1.25f;
    }

    if (min_d < 1.25f) {
        factor += 0.35f;
    } else if (min_d < 2.5f) {
        factor += 0.3f;
    } else if (min_d < 4.0f) {
        factor += 0.25f;
    } else if (min_d < 9.0f) {
        factor += 0.2f;
    } else if (min_d < 64.0f) {
        factor += 0.15f;
    } else if (min_d < 144.0f) {
        factor += 0.1f;
    }

    score = CAM_LOD_MAX_SCORE;
    {
        s32 sub = (s32)(factor * sum);
        tbl = F5_PTR_GET(F5_PTR_GET(k_camutil_room_lod_bias_ptrs[g->stage_id], F5_PTR_CELL(s8))[g->room_id], s8);
        score -= sub;
    }
    if (tbl != NULL) {
        score -= tbl[g->cam_id];
    }

    if (((GameStateLodBudget *)g_game_state)->game_flags & GAME_FLG_LOD_PENALTY_HI) {
        score -= 5;
    }
    if (((GameStateLodBudget *)g_game_state)->sys_flags & SYS_FLG_LOD_PENALTY) {
        score -= 5;
    }
    if (((GameStateLodBudget *)g_game_state)->game_flags & GAME_FLG_LOD_PENALTY_WPN) {
        score -= 6;
    } else {
        score -= k_camutil_wpn_lod_penalty_table[g_stat_work_equipped_wpn_id];
    }

    if (score <= 0) {
        score = 1;
    } else if (score > CAM_LOD_MAX_SCORE) {
        score = CAM_LOD_MAX_SCORE;
    }

    return score;
}

void camutil_load_room_bg_image(void) {
    GameStateBgLoad *g = (GameStateBgLoad *)g_game_state;

    if (g_cam_cut_pending_flag != 2) {
        if (g->sys_flags & SYS_FLG_SKIP_BG_LOAD) {
            g->sys_flags &= ~SYS_FLG_SKIP_BG_LOAD;
            return;
        }
        main_queue_bg_image(F5_PTR_GET(F5_PTR_GET(k_camutil_room_bg_rom_id_ptrs[g->stage_id], F5_PTR_CELL(u16))[g->room_id], u16)[g->cam_id]);
        main_request_bg_zbuf_clear();
    }
}

s32 camutil_bswap16(s32 val) {
    return ((val & BYTE_MASK) << 8) | ((u32) (val << BSWAP_SHIFT_16) >> BSWAP_SHIFT_24);
}

s32 camutil_bswap32(u32 val) {
    return (val << BSWAP_SHIFT_24) | ((val & BSWAP_MID_BYTE_MASK) << 8) | ((val >> 8) & BSWAP_MID_BYTE_MASK) | (val >> BSWAP_SHIFT_24);
}
