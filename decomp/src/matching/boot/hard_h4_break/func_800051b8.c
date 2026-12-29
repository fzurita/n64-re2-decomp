#include "types.h"
#include "re2_debug.h"

extern u32 D_800128ac;
extern u32 func_80004c9c(u16);
extern s32 func_80004cfc(u16, u32, s32, s32);

u32 func_800051b8(u16 arg0) {
    u32 size = func_80004c9c(arg0);
    D_800128ac = (D_800128ac - size) & ~7U;
    if (func_80004cfc(arg0, D_800128ac, 0, 0) == 0) {
        RE2_BREAK0();
    }
    return size;
}
