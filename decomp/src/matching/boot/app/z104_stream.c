/* Merged Pure-C TU: boot/app/boot_app_04 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_debug.h"

typedef struct M2cAutoStruct_func_800044f0_arg0 { u8 pad_0[0x20]; s32 f_0x20; s32 f_0x24; s32 f_0x28; u8 pad_1[0x20]; s32 f_0x4C; } M2cAutoStruct_func_800044f0_arg0;
typedef struct ZStreamCtx {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 * unk_0c;
    s32 unk_10;
    s32 unk_14;
    u8 pad_18[0x20];
    s32 unk_38;
    s32 unk_3c;
    u32 unk_40;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4c;
    u8 * unk_50;
} ZStreamCtx;
typedef struct {
    void *next_in;
    u32 avail_in;
    u8 pad[0x3c];
    u32 src;
    u32 rem;
    void *buf;
} ZCtx472c;

extern s32 g_z104_heap_base;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern u8 k_z104_zlib_version_str;
extern s32 g_doortrans_active_flag;
extern u32 g_n64_sched_si_poll_pending;

extern s32 z104_alloc_init();
extern s32 z104_free_block();
extern void arena_free_intsafe();
extern s32 inflateInit_(ZStreamCtx *, u8 *, s32);
extern void task_sleep(s32);
extern u32 inflate(ZStreamCtx *, s32);
extern void inflateEnd(ZStreamCtx *);
extern void *memcpy(void *, const void *, u32);
extern void romdma_read_sync_swapped_args(u32, void *, u32);
u32 z104_refill_input(ZCtx472c *ctx);
s32 z104_advance_output(void *arg0);

void *z104_stream_open_default(M2cAutoStruct_func_800044f0_arg0 *arg0) {
    extern s32 z104_alloc_block();

    arg0->f_0x20 = 0;
    arg0->f_0x24 = 0;
    arg0->f_0x28 = 0;
    if (g_z104_heap_base == 0) {
        g_z104_heap_base = g_gfx_bg_zbuf_scratch_addr;
    }
    z104_alloc_init(g_z104_heap_base);
    arg0->f_0x4C = z104_alloc_block(0x8000);
    return arg0;
}

void *z104_stream_open_at(void *arg0, s32 arg1) {
    extern s32 z104_alloc_block();

    (*(s32 *)((s8 *)(arg0) + (0x20))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x24))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x28))) = 0;
    z104_alloc_init(arg1);
    (*(s32 *)((s8 *)(arg0) + (0x4C))) = z104_alloc_block(0x8000);
    return arg0;
}

void z104_stream_close(void *arg0, s32 arg1) {
    z104_free_block((*(s32 *)((s8 *)(arg0) + (0x4C))));
    if (arg1 & 1) {
        arena_free_intsafe(arg0);
    }
}

s32 z104_inflate_buffer(ZStreamCtx *arg0, s32 arg1, u8 * arg2, s32 arg3) {
    
    arg0->unk_44 = arg1;
    arg0->unk_50 = arg2;
    arg0->unk_10 = 0x8000;
    arg0->unk_40 = 0;
    arg0->unk_04 = 0;
    arg0->unk_38 = 0;
    arg0->unk_3c = arg3;
    arg0->unk_48 = arg3;
    arg0->unk_0c = arg0->unk_50;
    inflateInit_(arg0, &k_z104_zlib_version_str, 0x38);
    while (1) {
        s32 cond = (g_doortrans_active_flag != 0 && g_n64_sched_si_poll_pending != 0);
        if (cond) {
            task_sleep(1);
            g_n64_sched_si_poll_pending = 0;
        }
        if (arg0->unk_38 != 0) {
            break;
        }
        if (z104_refill_input(arg0) == 0) {
            break;
        }
        arg0->unk_40 = inflate(arg0, 0);
        z104_advance_output(arg0);
        if (arg0->unk_40 != 0) {
            break;
        }
    }
    while (arg0->unk_38 == 0) {
        arg0->unk_40 = inflate(arg0, 4);
        if (z104_advance_output(arg0) == 0) {
            break;
        }
        if (arg0->unk_40 != 0) {
            break;
        }
    }
    inflateEnd(arg0);
    if (arg0->unk_38 == 0 && arg0->unk_40 < 2U) {
        arg0->unk_40 = 0;
    }
    if (arg0->unk_40 != 0) {
        RE2_BREAK0();
    }
    return arg0->unk_14;

}

u32 z104_refill_input(ZCtx472c *ctx) {
    if (ctx->avail_in == 0) {
        ctx->next_in = ctx->buf;
        if (ctx->rem > 0x8000U) {
            if (ctx->src & 0x30000000) {
                romdma_read_sync_swapped_args(ctx->src, ctx->buf, 0x8000);
            } else {
                memcpy(ctx->buf, (void *)ctx->src, 0x8000);
            }
            ctx->avail_in = 0x8000;
            ctx->src += 0x8000;
            ctx->rem -= 0x8000;
        } else {
            if (ctx->src & 0x30000000) {
                romdma_read_sync_swapped_args(ctx->src, ctx->buf, ctx->rem + (ctx->rem & 1));
            } else {
                memcpy(ctx->buf, (void *)ctx->src, ctx->rem + (ctx->rem & 1));
            }
            ctx->avail_in = ctx->rem;
            ctx->src += ctx->rem;
            ctx->rem = 0;
        }
    }
    return ctx->avail_in;
}

s32 z104_advance_output(void *arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v1 = 0x8000 - (*(s32 *)((s8 *)(arg0) + (0x10)));
    if (temp_v1 != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x10))) = 0x8000;
        temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x50))) + temp_v1;
        (*(s32 *)((s8 *)(arg0) + (0x50))) = temp_v0;
        (*(s32 *)((s8 *)(arg0) + (0xC))) = temp_v0;
    }
    return temp_v1;
}

void z104_stream_noop(void) {

}

void *z104_zcalloc(void *opaque, u32 items, u32 size) {
    extern void *z104_alloc_block(u32);

    if ((items << 1) & 1U) {
        items = 0;
    }
    return z104_alloc_block(items * size);
}

void z104_zcfree(s32 arg0, s32 arg1) {
    z104_free_block(arg1);
}
