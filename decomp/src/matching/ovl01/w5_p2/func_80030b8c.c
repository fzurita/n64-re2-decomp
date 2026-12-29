typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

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

extern void func_8002fc94(S30b8cCinfo *, S30b8cPool *, s32);
extern void func_8002fcb8(S30b8cCinfo *, S30b8cPool *, s32);

void func_80030b8c(S30b8cCinfo *arg0, u32 arg1) {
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
