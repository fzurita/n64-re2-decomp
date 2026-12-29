/* pc_compat_prefix.h — force-included into every matched RE2 TU (CMake).
 *
 * All 313 retail TUs in decomp/src/ are ILP32==LP64/LLP64 layout-identical
 * and include types.h directly. This prefix declares only libm helpers and
 * host-runtime HLE hooks used by matched TUs or minimal compat overlays. */
#pragma once
#ifndef __ASSEMBLER__
float fabsf(float x);
double fabs(double x);
float sqrtf(float x);
float powf(float x, float y);
/* Per-host-thread guest identity for os_running_thread reads (pc_hle_os.c). */
unsigned int pc_hle_running_thread(void);
/* Host-atomic queue lock (pc_hle_os.c). */
void pc_queue_lock(void);
void pc_queue_unlock(void);
/* Cooperative yield helper for cross-thread spin-waits under PC_PORT. */
void pc_hle_spin_yield(void);
#endif
