#ifndef _REDZONE_H
#define _REDZONE_H

#include <linux/types.h>

#define REDZONE_SIZE 16
#define REDZONE_BYTE 0xDE

struct rz_mem {
u8 front[REDZONE_SIZE];
char data[64];
u8 back[REDZONE_SIZE];
};

void fill_redzones(struct rz_mem *m);
bool check_redzones(struct rz_mem *m);

#endif

