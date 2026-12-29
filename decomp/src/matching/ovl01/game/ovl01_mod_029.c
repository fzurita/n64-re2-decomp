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

typedef struct {
    u8 pad0[8];
    s32 (*read_restart_marker)(void *);
    u8 padC[0x50];
    s32 discarded_bytes;
} JpegMarker;

typedef struct {
    u8 pad0[0xC];
    s32 bits_left;
    s32 last_dc_val[4];
    s32 restarts_to_go;
    s32 next_restart_num;
} HuffEntropy;

typedef struct {
    u8 pad0[0xE8];
    s32 restart_interval;
    u8 padEC[0x2C];
    s32 comps_in_scan;
    u8 pad11C[0x58];
    JpegMarker *marker;
    HuffEntropy *entropy;
} JpegDecomp;

s32 func_80029f08(JpegDecomp *cinfo) {
    HuffEntropy *entropy = cinfo->entropy;
    s32 ci;

    cinfo->marker->discarded_bytes += entropy->bits_left / 8;
    entropy->bits_left = 0;

    if (!cinfo->marker->read_restart_marker(cinfo)) {
        return 0;
    }

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        entropy->last_dc_val[ci] = 0;
    }

    entropy->restarts_to_go = cinfo->restart_interval;
    entropy->next_restart_num = 0;
    return 1;
}
