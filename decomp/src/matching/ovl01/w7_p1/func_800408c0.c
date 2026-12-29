typedef int s32;

extern s32 D_800eec30[];

s32 func_800408c0(s32 arg0) {
    arg0 &= 0xFFF;
    if (arg0 < 0x400) {
        return D_800eec30[arg0 & 0x3FF];
    } else if (arg0 < 0x800) {
        return -D_800eec30[0x400 - (arg0 & 0x3FF)];
    } else if (arg0 < 0xC00) {
        return -D_800eec30[arg0 & 0x3FF];
    } else {
        return D_800eec30[0x400 - (arg0 & 0x3FF)];
    }
}
