/* PC compat overlay for boot/app/zlib_stream.c
 *
 * Bridges RE2's 32-bit guest Re2ZlibStream struct (0x38 B) to the compiled
 * retail zlib 1.0.4 z_stream (which is 112 B on 64-bit Linux LP64 / 96 B on
 * Win64 LLP64) without modifying decomp/src/boot/app/zlib_stream.c.
 */
#include "types.h"
#include "re2_constants.h"
#include "re2_types.h"
#include "re2_debug.h"

#include <stdlib.h>
#include <string.h>

#define MAX_WBITS 14
#include "zlib.h"

#define ZLIB_IN_BUF_SIZE_U   0x8000U
#define ZLIB_ROM_ADDR_MASK   0x30000000
#define ZLIB_STATUS_OK_LIMIT 2U

extern s32 g_zlib_heap_base;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern s32 g_doortrans_active_flag;
extern u32 g_n64_sched_si_poll_pending;

extern void zlib_alloc_init(s32);
extern void *zlib_alloc_block(u32);
extern void zlib_free_block(void *);
extern void arena_free_intsafe(void *);
extern void task_sleep(s32);
extern void romdma_read_sync_swapped_args(u32, void *, u32);

u32 zlib_refill_input(Re2ZlibStream *ctx);
s32 zlib_advance_output(Re2ZlibStream *ctx);

static void *pc_zstream_alloc(void *opaque, unsigned int items, unsigned int size) {
    (void)opaque;
    return calloc((size_t)items, (size_t)size);
}

static void pc_zstream_free(void *opaque, void *addr) {
    (void)opaque;
    free(addr);
}

void *zlib_stream_open_default(Re2ZlibStream *stream) {
    RE2_PTR_SET(stream->zalloc, void, NULL);
    RE2_PTR_SET(stream->zfree, void, NULL);
    RE2_PTR_SET(stream->opaque, void, NULL);
    if (g_zlib_heap_base == 0) {
        g_zlib_heap_base = g_gfx_bg_zbuf_scratch_addr;
    }
    zlib_alloc_init(g_zlib_heap_base);
    RE2_PTR_SET(stream->in_buf, void, zlib_alloc_block(ZLIB_IN_BUF_SIZE));
    return stream;
}

void *zlib_stream_open_at(Re2ZlibStream *stream, s32 heap_base) {
    RE2_PTR_SET(stream->zalloc, void, NULL);
    RE2_PTR_SET(stream->zfree, void, NULL);
    RE2_PTR_SET(stream->opaque, void, NULL);
    zlib_alloc_init(heap_base);
    RE2_PTR_SET(stream->in_buf, void, zlib_alloc_block(ZLIB_IN_BUF_SIZE));
    return stream;
}

void zlib_stream_close(Re2ZlibStream *stream, s32 free_self) {
    zlib_free_block(RE2_PTR_GET(stream->in_buf, void));
    if (free_self & 1) {
        arena_free_intsafe(stream);
    }
}

s32 zlib_inflate_buffer(Re2ZlibStream *ctx, u32 src_addr, u8 *dst_buf, s32 src_len) {
    z_stream strm;
    int rc;

    ctx->src_addr = src_addr;
    RE2_PTR_SET(ctx->out_cursor, u8, dst_buf);
    ctx->avail_out = ZLIB_IN_BUF_SIZE;
    ctx->z_status = 0;
    ctx->avail_in = 0;
    ctx->eof_flag = 0;
    ctx->total_src_len = src_len;
    ctx->src_rem = src_len;
    RE2_PTR_SET(ctx->next_out, u8, dst_buf);

    memset(&strm, 0, sizeof(strm));
    strm.zalloc = pc_zstream_alloc;
    strm.zfree = pc_zstream_free;
    strm.next_out = (Bytef *)dst_buf;
    strm.avail_out = ZLIB_IN_BUF_SIZE;

    rc = inflateInit2_(&strm, 14, ZLIB_VERSION, (int)sizeof(z_stream));
    ctx->z_status = rc;
    while (rc == Z_OK) {
        s32 cond = (g_doortrans_active_flag != 0 && g_n64_sched_si_poll_pending != 0);
        if (cond) {
            task_sleep(1);
            g_n64_sched_si_poll_pending = 0;
        }
        if (ctx->eof_flag != 0) {
            break;
        }
        if (strm.avail_in == 0) {
            ctx->avail_in = 0;
            if (zlib_refill_input(ctx) == 0) {
                break;
            }
            strm.next_in = (Bytef *)RE2_PTR_GET(ctx->next_in, u8);
            strm.avail_in = (uInt)ctx->avail_in;
        }
        rc = inflate(&strm, Z_NO_FLUSH);
        ctx->z_status = rc;
        ctx->avail_in = (u32)strm.avail_in;
        RE2_PTR_SET(ctx->next_in, u8, strm.next_in);
        ctx->avail_out = (u32)strm.avail_out;
        zlib_advance_output(ctx);
        strm.next_out = (Bytef *)RE2_PTR_GET(ctx->next_out, u8);
        strm.avail_out = (uInt)ctx->avail_out;
        if (rc != Z_OK) {
            break;
        }
    }
    while (ctx->eof_flag == 0 && rc == Z_OK) {
        rc = inflate(&strm, Z_FINISH);
        ctx->z_status = rc;
        ctx->avail_out = (u32)strm.avail_out;
        if (zlib_advance_output(ctx) == 0) {
            break;
        }
        strm.next_out = (Bytef *)RE2_PTR_GET(ctx->next_out, u8);
        strm.avail_out = (uInt)ctx->avail_out;
        if (rc != Z_OK) {
            break;
        }
    }
    inflateEnd(&strm);
    ctx->total_out = (u32)strm.total_out;
    if (ctx->eof_flag == 0 && (u32)ctx->z_status < ZLIB_STATUS_OK_LIMIT) {
        ctx->z_status = 0;
    }
    if (ctx->z_status != 0) {
        RE2_BREAK0();
    }
    return (s32)ctx->total_out;
}

u32 zlib_refill_input(Re2ZlibStream *ctx) {
    if (ctx->avail_in == 0) {
        RE2_PTR_SET(ctx->next_in, u8, RE2_PTR_GET(ctx->in_buf, void));
        if (ctx->src_rem > ZLIB_IN_BUF_SIZE_U) {
            if (ctx->src_addr & ZLIB_ROM_ADDR_MASK) {
                romdma_read_sync_swapped_args(ctx->src_addr, RE2_PTR_GET(ctx->in_buf, void), ZLIB_IN_BUF_SIZE);
            } else {
                memcpy(RE2_PTR_GET(ctx->in_buf, void), RE2_PTR(void, ctx->src_addr), ZLIB_IN_BUF_SIZE);
            }
            ctx->avail_in = ZLIB_IN_BUF_SIZE;
            ctx->src_addr += ZLIB_IN_BUF_SIZE;
            ctx->src_rem -= ZLIB_IN_BUF_SIZE;
        } else {
            if (ctx->src_addr & ZLIB_ROM_ADDR_MASK) {
                romdma_read_sync_swapped_args(ctx->src_addr, RE2_PTR_GET(ctx->in_buf, void), ctx->src_rem + (ctx->src_rem & 1));
            } else {
                memcpy(RE2_PTR_GET(ctx->in_buf, void), RE2_PTR(void, ctx->src_addr), ctx->src_rem + (ctx->src_rem & 1));
            }
            ctx->avail_in = ctx->src_rem;
            ctx->src_addr += ctx->src_rem;
            ctx->src_rem = 0;
        }
    }
    return ctx->avail_in;
}

s32 zlib_advance_output(Re2ZlibStream *ctx) {
    u8 *next_pos;
    s32 written;

    written = ZLIB_IN_BUF_SIZE - ctx->avail_out;
    if (written != 0) {
        ctx->avail_out = ZLIB_IN_BUF_SIZE;
        next_pos = RE2_PTR_GET(ctx->out_cursor, u8) + written;
        RE2_PTR_SET(ctx->out_cursor, u8, next_pos);
        RE2_PTR_SET(ctx->next_out, u8, next_pos);
    }
    return written;
}

void zlib_stream_noop(void) {
}

void *zlib_zcalloc(void *opaque, u32 items, u32 size) {
    (void)opaque;
    if ((items << 1) & 1U) {
        items = 0;
    }
    return zlib_alloc_block(items * size);
}

void zlib_zcfree(void *opaque, void *ptr) {
    (void)opaque;
    zlib_free_block(ptr);
}
