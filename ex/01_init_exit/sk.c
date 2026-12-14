#include <linux/module.h>
#include <linux/init.h>

static int __init sk_init(void)
{
    pr_info("sk: module loaded\n"); 
    return 0;
}

static void __exit sk_exit(void)
{
    pr_info("sk: module unloaded\n");
}

module_init(sk_init);
module_exit(sk_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("sk");
MODULE_DESCRIPTION("sk: Skeleton Driver - Device Register/Unregister Example");
