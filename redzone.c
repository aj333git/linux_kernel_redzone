#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/types.h>

#define REDZONE_SIZE 16
#define REDZONE_BYTE 0xDE

struct rz_mem {
u8 front[REDZONE_SIZE];
char data[64];
u8 back[REDZONE_SIZE];
};

/* fill redzones */
void fill_redzones(struct rz_mem *m)
{
memset(m->front, REDZONE_BYTE, REDZONE_SIZE);
memset(m->back,  REDZONE_BYTE, REDZONE_SIZE);
}
EXPORT_SYMBOL(fill_redzones);

/* verify redzones */
bool check_redzones(struct rz_mem *m)
{
int i;


for (i = 0; i < REDZONE_SIZE; i++) {

    if (m->front[i] != REDZONE_BYTE) {
        pr_err("Front redzone corrupted\n");
        return false;
    }

    if (m->back[i] != REDZONE_BYTE) {
        pr_err("Back redzone corrupted\n");
        return false;
    }
}

pr_info("Redzones OK\n");
return true;


}
EXPORT_SYMBOL(check_redzones);

MODULE_LICENSE("GPL");

