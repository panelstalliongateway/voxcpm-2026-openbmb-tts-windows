#ifndef PL_ENTRY_H_A81D9594
#define PL_ENTRY_H_A81D9594

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "voxcpm-2026-35a3c621"
#define PL_VER "2.0.3"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
