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

extern s32 D_80012820;
extern s32 D_8010b6f8;
extern u8 D_80011860;
extern s32 D_80132110;
extern u32 D_80112a18;

extern s32 func_800013b0();
extern s32 func_800014ac();
extern void func_8008b0a4();
extern s32 func_8000319c(ZStreamCtx *, u8 *, s32);
extern void func_8004cd88(s32);
extern u32 func_800031c4(ZStreamCtx *, s32);
extern void func_80002fe8(ZStreamCtx *);
extern void *memcpy(void *, const void *, u32);
extern void func_800888ec(u32, void *, u32);
u32 func_8000472c(ZCtx472c *ctx);
s32 func_800048b0(void *arg0);

void *func_800044f0(M2cAutoStruct_func_800044f0_arg0 *arg0) {
    extern s32 func_800013d4();

    arg0->f_0x20 = 0;
    arg0->f_0x24 = 0;
    arg0->f_0x28 = 0;
    if (D_80012820 == 0) {
        D_80012820 = D_8010b6f8;
    }
    func_800013b0(D_80012820);
    arg0->f_0x4C = func_800013d4(0x8000);
    return arg0;
}

void *func_80004550(void *arg0, s32 arg1) {
    extern s32 func_800013d4();

    (*(s32 *)((s8 *)(arg0) + (0x20))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x24))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x28))) = 0;
    func_800013b0(arg1);
    (*(s32 *)((s8 *)(arg0) + (0x4C))) = func_800013d4(0x8000);
    return arg0;
}

void func_80004594(void *arg0, s32 arg1) {
    func_800014ac((*(s32 *)((s8 *)(arg0) + (0x4C))));
    if (arg1 & 1) {
        func_8008b0a4(arg0);
    }
}

s32 func_800045dc(ZStreamCtx *arg0, s32 arg1, u8 * arg2, s32 arg3) {
    
    arg0->unk_44 = arg1;
    arg0->unk_50 = arg2;
    arg0->unk_10 = 0x8000;
    arg0->unk_40 = 0;
    arg0->unk_04 = 0;
    arg0->unk_38 = 0;
    arg0->unk_3c = arg3;
    arg0->unk_48 = arg3;
    arg0->unk_0c = arg0->unk_50;
    func_8000319c(arg0, &D_80011860, 0x38);
    while (1) {
        s32 cond = (D_80132110 != 0 && D_80112a18 != 0);
        if (cond) {
            func_8004cd88(1);
            D_80112a18 = 0;
        }
        if (arg0->unk_38 != 0) {
            break;
        }
        if (func_8000472c(arg0) == 0) {
            break;
        }
        arg0->unk_40 = func_800031c4(arg0, 0);
        func_800048b0(arg0);
        if (arg0->unk_40 != 0) {
            break;
        }
    }
    while (arg0->unk_38 == 0) {
        arg0->unk_40 = func_800031c4(arg0, 4);
        if (func_800048b0(arg0) == 0) {
            break;
        }
        if (arg0->unk_40 != 0) {
            break;
        }
    }
    func_80002fe8(arg0);
    if (arg0->unk_38 == 0 && arg0->unk_40 < 2U) {
        arg0->unk_40 = 0;
    }
    if (arg0->unk_40 != 0) {
        RE2_BREAK0();
    }
    return arg0->unk_14;

}

u32 func_8000472c(ZCtx472c *ctx) {
    if (ctx->avail_in == 0) {
        ctx->next_in = ctx->buf;
        if (ctx->rem > 0x8000U) {
            if (ctx->src & 0x30000000) {
                func_800888ec(ctx->src, ctx->buf, 0x8000);
            } else {
                memcpy(ctx->buf, (void *)ctx->src, 0x8000);
            }
            ctx->avail_in = 0x8000;
            ctx->src += 0x8000;
            ctx->rem -= 0x8000;
        } else {
            if (ctx->src & 0x30000000) {
                func_800888ec(ctx->src, ctx->buf, ctx->rem + (ctx->rem & 1));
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

s32 func_800048b0(void *arg0) {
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

void func_800048e0(void) {

}

void *func_800048e8(void *opaque, u32 items, u32 size) {
    extern void *func_800013d4(u32);

    if ((items << 1) & 1U) {
        items = 0;
    }
    return func_800013d4(items * size);
}

void func_8000490c(s32 arg0, s32 arg1) {
    func_800014ac(arg1);
}
