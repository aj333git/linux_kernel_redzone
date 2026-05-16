#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/string.h>

struct rz_mem {
u8 front[16];
char data[64];
u8 back[16];
};

extern void fill_redzones(struct rz_mem *m);
extern bool check_redzones(struct rz_mem *m);

static struct rz_mem *obj;

static int __init test_init(void)
{
obj = kmalloc(sizeof(*obj), GFP_KERNEL);
if (!obj)
return -ENOMEM;


fill_redzones(obj);

strcpy(obj->data, "hello kernel");

memset(obj->data, 'A', 80); // overflow

check_redzones(obj);

return 0;


}

static void __exit test_exit(void)
{
kfree(obj);
}

MODULE_LICENSE("GPL");
module_init(test_init);
module_exit(test_exit);

