#ifndef RE2_DEBUG_H
#define RE2_DEBUG_H

/*
 * Retail N64 debug-assert trap macros (Exception K1-B).
 *
 * GCC 2.8.1 has no __builtin_trap(); Capcom/Factor 5 emitted MIPS `break`
 * instructions for rmon debug assertions (`break 0` = 0x0000000d,
 * `break 1, 7` = 0x000101cd). On PC/host builds these map to abort().
 */
#ifdef RE2_HOST_PC
#include <stdlib.h>
#define RE2_BREAK0() abort()
#define RE2_BREAK(code1, code2) abort()
#else
#define RE2_BREAK0() __asm__ volatile("break 0")
#define RE2_BREAK(code1, code2) __asm__ volatile("break " #code1 ", " #code2)
#endif

#endif /* RE2_DEBUG_H */
