#include "types.h"
#include "re2_debug.h"

typedef struct FileEntry {
    s32 off;
    s32 size;
} FileEntry;

extern u32 D_800128a8;
extern FileEntry *D_80012874;
extern void *D_8010b6f8;

extern void func_800044f0(void *);
extern void func_80004594(void *, s32);
extern void func_800888ec(u32, void *, s32);
extern s32 func_80004fb4(void *, void *);
extern s32 func_80005074(void *, void *);
extern s32 func_80005134(void *, void *);
extern s32 func_800045dc(void *, u32, void *, s32);

s32 func_80004cfc(s32 arg0, void *arg1) {
    u8 ctx[0x58];
    u16 hdr[4];
    s32 size;
    s32 off;
    u32 base;

    func_800044f0(ctx);
    if (arg0 == 0xFFFF || arg0 == -1 || (size = D_80012874[arg0].size) == 0) {
        func_80004594(ctx, 2);
        return 0;
    }
    off = D_80012874[arg0].off;
    base = D_800128a8;
    if (off < 0) {
        RE2_BREAK0();
    }
    base += off;
    if (size & 1) {
        size++;
    }
    func_800888ec(base + size, hdr, 8);
    switch ((s16)(hdr[0] - 1)) {
        case 0:
            func_800888ec(base, arg1, size);
            size = D_80012874[arg0].size;
            break;
        case 1:
            func_800888ec(base, D_8010b6f8, size);
            size = func_80004fb4(arg1, D_8010b6f8);
            break;
        case 3:
            func_800888ec(base, D_8010b6f8, size);
            size = func_80005074(arg1, D_8010b6f8);
            break;
        case 7:
            func_800888ec(base, D_8010b6f8, size);
            size = func_80005134(arg1, D_8010b6f8);
            break;
        case 15:
            size = func_800045dc(ctx, base, arg1, D_80012874[arg0].size);
            break;
    }
    func_80004594(ctx, 2);
    return size;
}
