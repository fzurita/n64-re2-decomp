typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;

typedef struct {
    u8 state;
    u8 pad[7];
    u64 t_start;
    u64 t_end;
    u64 t_sum;
    u64 t_min;
    u64 t_max;
    u32 count;
    u32 pad34;
} TimerSlot;

extern u64 osGetTime(void);
extern s32 func_8006b364(u32, u32);
extern TimerSlot D_80113488[16][3];
extern u32 D_801137d0;

void func_8006b3dc(s32 arg0, s32 arg1, s32 arg2) {
    u64 dt;

    if (arg1 == 3) {
        func_8006b3dc(arg0, 1, arg2);
        func_8006b3dc(arg0, 2, arg2);
    }

    switch (arg2) {
        case 0:
            D_80113488[arg0][arg1].state = 1;
            break;
        case 1:
            if (D_80113488[arg0][arg1].state == 1) {
                D_80113488[arg0][arg1].state = 2;
            }
            D_80113488[arg0][arg1].t_start = (osGetTime() * 64ULL) / 3000ULL;
            break;
        case 2:
            D_80113488[arg0][arg1].t_end = (osGetTime() * 64ULL) / 3000ULL;
            dt = (s64)func_8006b364((u32)D_80113488[arg0][arg1].t_start, (u32)D_80113488[arg0][arg1].t_end);
            if (D_80113488[arg0][arg1].state == 2) {
                D_80113488[arg0][arg1].t_sum = dt;
                D_80113488[arg0][arg1].count = 1;
                D_80113488[arg0][arg1].t_min = dt;
                D_80113488[arg0][arg1].t_max = dt;
                D_80113488[arg0][arg1].state = 0;
            } else if (D_80113488[arg0][arg1].count < D_801137d0) {
                D_80113488[arg0][arg1].t_sum += dt;
                if (D_80113488[arg0][arg1].t_max < dt) {
                    D_80113488[arg0][arg1].t_max = dt;
                }
                if (dt < D_80113488[arg0][arg1].t_min) {
                    D_80113488[arg0][arg1].t_min = dt;
                }
                D_80113488[arg0][arg1].count++;
            }
            break;
    }
}
