/* Merged Pure-C TU: ovl01/game/ovl01_mod_090 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct S30b8cErr {
    void (*error_exit)(void);
    u8 pad0[0x10];
    s32 msg_code;
    u32 msg_parm;
} S30b8cErr;
typedef struct S30b8cPool {
    struct S30b8cPool *next;
    s32 bytes_used;
    s32 bytes_left;
} S30b8cPool;
typedef struct S30b8cVirt {
    u8 pad0[0x20];
    s32 open;
    struct S30b8cVirt *next;
    u8 info[8];
    void (*close_backing_store)(void *, void *);
} S30b8cVirt;
typedef struct S30b8cMem {
    u8 pad0[0x30];
    S30b8cPool *small_list[2];
    S30b8cPool *large_list[2];
    S30b8cVirt *virt_sarray_list;
    S30b8cVirt *virt_barray_list;
    s32 total_space_allocated;
} S30b8cMem;
typedef struct {
    S30b8cErr *err;
    S30b8cMem *mem;
} S30b8cCinfo;
typedef struct {
    void (*err)(void *);
    u8 pad4[0x10];
    s32 f14;
    s32 f18;
} Err_30d68;
typedef struct {
    Err_30d68 *err;
    void *f4;
} Ctx_30d68;
typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
    void *f10;
    void *f14;
    void *f18;
    void *f1C;
    void *f20;
    void *f24;
    void *f28;
    s32 f2C;
    s32 f30[2];
    s32 f38[2];
    s32 f40;
    s32 f44;
    s32 f48;
} Mem_30d68;

extern s32 func_800306a8();
extern s32 func_800307c8();
extern void func_8002fcb8(S30b8cCinfo *, S30b8cPool *, s32);
extern void *func_8002fc78(void *, s32);
extern s32 func_8002fcd8(void);
extern s32 func_8002fd38();
extern s32 func_8002fef4();
extern s32 func_8002ffec();
extern s32 func_8003011c();
extern s32 func_8003025c();
extern s32 func_80030324();
extern s32 func_800303ec();

s32 func_800308ec(void **arg0, void *arg1, u32 arg2, s32 arg3) {
    s32 var_v0;
    u32 temp_a0;

    if ((arg2 >= (u32) (*(u32 *)((s8 *)(arg1) + (4)))) || ((*(s32 *)(arg1)) == 0)) {
        (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0xF;
        (*(s32 (**)(s32 **))(*arg0))(arg0);
    }
    temp_a0 = (*(u32 *)((s8 *)(arg1) + (0x18)));
    if ((arg2 < temp_a0) || ((u32) (arg2 + (*(s32 *)((s8 *)(arg1) + (0xC)))) > (u32) (temp_a0 + (*(s32 *)((s8 *)(arg1) + (0x10)))))) {
        if ((*(s32 *)((s8 *)(arg1) + (0x20))) == 0) {
            (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0x3D;
            (*(s32 (**)(s32 **))(*arg0))(arg0);
        }
        if ((*(s32 *)((s8 *)(arg1) + (0x1C))) != 0) {
            func_800306a8(arg0, arg1, 1);
            (*(s32 *)((s8 *)(arg1) + (0x1C))) = 0;
        }
        if ((u32) (*(u32 *)((s8 *)(arg1) + (0x18))) < arg2) {
            (*(u32 *)((s8 *)(arg1) + (0x18))) = arg2;
        } else {
            var_v0 = (arg2 + (*(s32 *)((s8 *)(arg1) + (0xC)))) - (*(s32 *)((s8 *)(arg1) + (0x10)));
            if (var_v0 < 0) {
                var_v0 = 0;
            }
            (*(u32 *)((s8 *)(arg1) + (0x18))) = (u32) var_v0;
        }
        if (arg3 == 0) {
            func_800306a8(arg0, arg1, 0);
            goto block_16;
        }
        goto block_17;
    }
block_16:
    if (arg3 != 0) {
block_17:
        (*(s32 *)((s8 *)(arg1) + (0x1C))) = 1;
    }
    return (*(s32 *)(arg1)) + ((arg2 - (*(u32 *)((s8 *)(arg1) + (0x18)))) * 4);
}

s32 func_80030a3c(void **arg0, void *arg1, u32 arg2, s32 arg3) {
    s32 var_v0;
    u32 temp_a0;

    if ((arg2 >= (u32) (*(u32 *)((s8 *)(arg1) + (4)))) || ((*(s32 *)(arg1)) == 0)) {
        (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0xF;
        (*(s32 (**)(void **))(*arg0))(arg0);
    }
    temp_a0 = (*(u32 *)((s8 *)(arg1) + (0x18)));
    if ((arg2 < temp_a0) || ((u32) (arg2 + (*(s32 *)((s8 *)(arg1) + (0xC)))) > (u32) (temp_a0 + (*(s32 *)((s8 *)(arg1) + (0x10)))))) {
        if ((*(s32 *)((s8 *)(arg1) + (0x20))) == 0) {
            (*(s32 *)((s8 *)(*arg0) + (0x14))) = 0x3D;
            (*(s32 (**)(void **))(*arg0))(arg0);
        }
        if ((*(s32 *)((s8 *)(arg1) + (0x1C))) != 0) {
            func_800307c8(arg0, arg1, 1);
            (*(s32 *)((s8 *)(arg1) + (0x1C))) = 0;
        }
        if ((u32) (*(u32 *)((s8 *)(arg1) + (0x18))) < arg2) {
            (*(u32 *)((s8 *)(arg1) + (0x18))) = arg2;
        } else {
            var_v0 = (arg2 + (*(s32 *)((s8 *)(arg1) + (0xC)))) - (*(s32 *)((s8 *)(arg1) + (0x10)));
            if (var_v0 < 0) {
                var_v0 = 0;
            }
            (*(u32 *)((s8 *)(arg1) + (0x18))) = (u32) var_v0;
        }
        if (arg3 == 0) {
            func_800307c8(arg0, arg1, 0);
            goto block_16;
        }
        goto block_17;
    }
block_16:
    if (arg3 != 0) {
block_17:
        (*(s32 *)((s8 *)(arg1) + (0x1C))) = 1;
    }
    return (*(s32 *)(arg1)) + ((arg2 - (*(u32 *)((s8 *)(arg1) + (0x18)))) * 4);
}

void func_80030b8c(S30b8cCinfo *arg0, u32 arg1) {
    extern void func_8002fc94(S30b8cCinfo *, S30b8cPool *, s32);

    S30b8cMem *mem = arg0->mem;
    S30b8cPool *hdr;
    void *next;
    s32 freed;

    if (arg1 >= 2U) {
        arg0->err->msg_code = 11;
        arg0->err->msg_parm = arg1;
        arg0->err->error_exit();
    }
    if (arg1 == 1) {
        for (next = mem->virt_sarray_list; next != NULL; next = ((S30b8cVirt *)next)->next) {
            if (((S30b8cVirt *)next)->open) {
                ((S30b8cVirt *)next)->open = 0;
                ((S30b8cVirt *)next)->close_backing_store(arg0, ((S30b8cVirt *)next)->info);
            }
        }
        mem->virt_sarray_list = NULL;
        for (next = mem->virt_barray_list; next != NULL; next = ((S30b8cVirt *)next)->next) {
            if (((S30b8cVirt *)next)->open) {
                ((S30b8cVirt *)next)->open = 0;
                ((S30b8cVirt *)next)->close_backing_store(arg0, ((S30b8cVirt *)next)->info);
            }
        }
        mem->virt_barray_list = NULL;
    }
    hdr = mem->large_list[arg1];
    mem->large_list[arg1] = NULL;
loop1:
    if (hdr != NULL) {
        next = hdr->next;
        freed = hdr->bytes_used + hdr->bytes_left + 0x10;
        func_8002fcb8(arg0, hdr, freed);
        mem->total_space_allocated -= freed;
        hdr = (S30b8cPool *)next;
        goto loop1;
    }
    hdr = mem->small_list[arg1];
    mem->small_list[arg1] = NULL;
loop2:
    if (hdr != NULL) {
        next = hdr->next;
        freed = hdr->bytes_used + hdr->bytes_left + 0x10;
        func_8002fc94(arg0, hdr, freed);
        mem->total_space_allocated -= freed;
        hdr = (S30b8cPool *)next;
        goto loop2;
    }
}

void func_80030d0c(void *arg0) {
    extern void func_8002fc94();
    extern void func_8002fcec();

    s32 var_s0;

    var_s0 = 1;
    do {
        func_80030b8c(arg0, var_s0);
        var_s0 -= 1;
    } while (var_s0 >= 0);
    func_8002fc94(arg0, (*(s32 *)((s8 *)(arg0) + (4))), 0x50);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0;
    func_8002fcec(arg0);
}

void func_80030d68(Ctx_30d68 *arg0) {
    extern void func_8002fcec(void *);

    s32 max_mem;
    Mem_30d68 *mem;
    s32 i;
    arg0->f4 = NULL;
    max_mem = func_8002fcd8();
    mem = (Mem_30d68 *)func_8002fc78(arg0, 0x50);
    if (mem == NULL) {
        func_8002fcec(arg0);
        arg0->err->f14 = 0x2E;
        arg0->err->f18 = 0;
        arg0->err->err(arg0);
    }
    mem->f0 = (void *)func_8002fd38;
    mem->f4 = (void *)func_8002fef4;
    mem->f8 = (void *)func_8002ffec;
    mem->fC = (void *)func_8003011c;
    mem->f10 = (void *)func_8003025c;
    mem->f14 = (void *)func_80030324;
    mem->f18 = (void *)func_800303ec;
    mem->f1C = (void *)func_800308ec;
    mem->f20 = (void *)func_80030a3c;
    mem->f24 = (void *)func_80030b8c;
    mem->f28 = (void *)func_80030d0c;
    mem->f2C = max_mem;
    for (i = 1; i >= 0; i--) {
        mem->f30[i] = 0;
        mem->f38[i] = 0;
    }
    mem->f40 = 0;
    mem->f44 = 0;
    mem->f48 = 0x50;
    arg0->f4 = mem;
}

s32 func_80030ea0(s32 arg0, s32 arg1) {
    return (s32) ((arg0 + arg1) - 1) / arg1;
}

s32 func_80030edc(s32 arg0, s32 arg1) {
    arg0 = arg0 - 1;
    arg0 += arg1;
    return arg0 - (arg0 % arg1);
}

void func_80030f18(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 var_t0;
    s32 var_v1;
    u8 **var_a0;
    u8 **var_a2;
    u8 *var_a1;
    u8 *var_a3;
    u8 temp_v0;

    var_a0 = arg0 + (arg1 * 4);
    var_t0 = arg4;
    var_a2 = arg2 + (arg3 * 4);
    if (var_t0 > 0) {
        do {
            var_a3 = *var_a0++;
            var_a1 = *var_a2++;
            for (var_v1 = arg5; var_v1 != 0; var_v1--) {
                *var_a1++ = *var_a3++;
            }
            var_t0 -= 1;
        } while (var_t0 > 0);
    }
}

void func_80030f78(u16 *arg0, u16 *arg1, s32 arg2) {
    s32 var_a2;
    u16 *var_a0;
    u16 *var_a1;
    u16 temp_v0;

    var_a0 = arg0;
    var_a1 = arg1;
    var_a2 = arg2 << 6;
    if (var_a2 > 0) {
        do {
            temp_v0 = *var_a0;
            var_a0 += 1;
            var_a2 -= 1;
            *var_a1 = temp_v0;
            var_a1 += 1;
        } while (var_a2 > 0);
    }
}

void func_80030fa4(s8 *arg0, s32 arg1) {
    s32 var_a1;
    s8 *var_a0;

    var_a0 = arg0;
    var_a1 = arg1;
    if (var_a1 != 0) {
        do {
            *var_a0 = 0;
            var_a1 -= 1;
            var_a0 += 1;
        } while (var_a1 != 0);
    }
}
