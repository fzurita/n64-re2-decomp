#include "types.h"

extern u16 *D_8001289c;
extern u32 D_800128a0;
extern s32 D_800128a4;

void func_800053f4(u16 *arg0) {
    D_8001289c = arg0;
    D_800128a0 = *D_8001289c++;
    D_800128a0 |= (*D_8001289c++) << 16;
    D_800128a4 = 32;
}
