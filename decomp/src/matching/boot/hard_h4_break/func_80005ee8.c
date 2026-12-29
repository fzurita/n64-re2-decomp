#include "types.h"
#include "re2_debug.h"

extern u8 *D_800c52d8;
extern u8 *D_800128ac;
extern u8 *func_8000521c(u16, u8 *);

u8 *func_80005ee8(u16 arg0, u8 *arg1) {
    u8 *ret;

    if (arg0 == 0xFFFF) {
        return arg1;
    }
    D_800128ac = D_800c52d8 + 0xAF800;
    ret = func_8000521c(arg0, arg1);
    if (ret > D_800128ac) {
        RE2_BREAK0();
    }
    return ret;
}
