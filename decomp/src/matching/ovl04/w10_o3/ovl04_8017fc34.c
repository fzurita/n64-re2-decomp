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
    s32 file_size;
    u32 company_code;
    u16 game_code;
    u8 ext_name[4];
    u8 game_name[16];
    u8 pad1E[2];
} OSPfsState;

typedef struct {
    u8 pad0[8];
    s32 err[16];
    OSPfsState states[16];
} PfsMgr;

typedef struct {
    u8 name[16];
    u8 ext[4];
    u8 pad[2];
} PfsEntry;

typedef struct {
    PfsEntry entries[15];
    u8 count;
    u8 pad14B[1];
    s32 total_size;
    s32 sizes[16];
} PfsList;

extern void func_80082224(void *, void *, s32);
extern PfsMgr ovl04_D_80180af0;

void ovl04_8017fc34(s32 arg0, PfsList *arg1, u16 arg2, u32 arg3) {
    s32 i;

    arg1->count = 0;
    arg1->total_size = 0;
    for (i = 0; i < 16; i++) {
        if (ovl04_D_80180af0.err[i] == 0 &&
            ovl04_D_80180af0.states[i].game_code == arg2 &&
            ovl04_D_80180af0.states[i].company_code == arg3) {
            func_80082224(arg1->entries[arg1->count].name, ovl04_D_80180af0.states[i].game_name, 16);
            func_80082224(arg1->entries[arg1->count].ext, ovl04_D_80180af0.states[i].ext_name, 4);
            arg1->entries[arg1->count].pad[0] = 0;
            arg1->entries[arg1->count].pad[1] = 0;
            arg1->sizes[arg1->count] = ovl04_D_80180af0.states[i].file_size;
            arg1->total_size += ovl04_D_80180af0.states[i].file_size;
            arg1->count++;
        }
    }
}
