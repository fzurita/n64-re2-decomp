#include "types.h"
#include "re2_debug.h"

typedef struct FileEntry {
    s32 off;
    s32 size;
} FileEntry;

extern u32 D_800128a8;
extern FileEntry *D_80012874;
extern void func_800888ec(u32, void *, s32);

s32 func_80004ee0(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    u32 base;
    s32 size;

    if (arg0 == 0xFFFF || arg0 == -1) {
        return 0;
    }
    base = D_800128a8;
    size = D_80012874[arg0].size;
    if (D_80012874[arg0].off < 0 || size == 0) {
        RE2_BREAK0();
    }
    base += D_80012874[arg0].off + arg2;
    if (size & 1) {
        size++;
    }
    func_800888ec(base, arg1, arg3);
    return size;
}
