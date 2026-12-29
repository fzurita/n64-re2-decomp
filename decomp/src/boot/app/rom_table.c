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

extern s32 k_rom_overlay_table;
void *rom_get_segment_entry(s32 segment_idx) {
    return (s32 *)((unsigned char *)&k_rom_overlay_table + (segment_idx * 0x10));
}
