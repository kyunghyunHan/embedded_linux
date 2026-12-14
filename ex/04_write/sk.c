#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>

#define DEVICE_NAME "sk_dev"
#define SK_DEV_COUNT 1
#define SK_BUF_SIZE 128

static dev_t sk_dev;
static struct cdev sk_cdev;

/* open/release */
static int sk_open(struct inode *inode, struct file *file) 
{
    pr_info("sk: device opened\n");
    return 0;
}

static int sk_release(struct inode *inode, struct file *file)
{
    pr_info("sk: device closed\n");
    return 0;
}

/* write */
static ssize_t sk_write(struct file *file, const char __user *buf, size_t len, loff_t *offset)
{
    char kbuf[SK_BUF_SIZE];

    if (len >= SK_BUF_SIZE)
        len = SK_BUF_SIZE - 1;

    if (copy_from_user(kbuf, buf, len))
        return -EFAULT;

    kbuf[len] = '\0';  // NULL terminate
    pr_info("sk: received from user: %s\n", kbuf);

    return len;
}

/* file_operations */
static struct file_operations sk_fops = {
    .owner = THIS_MODULE,
    .open = sk_open,
    .release = sk_release,
    .write = sk_write,
};

/* 문자 디바이스 등록 */
static int sk_register_cdev(void)
{
    int ret;

    ret = alloc_chrdev_region(&sk_dev, 0, SK_DEV_COUNT, DEVICE_NAME);
    if (ret < 0) {
        pr_err("sk: failed to allocate char device region\n");
        return ret;
    }

    cdev_init(&sk_cdev, &sk_fops);
    sk_cdev.owner = THIS_MODULE;

    ret = cdev_add(&sk_cdev, sk_dev, SK_DEV_COUNT);
    if (ret < 0) {
        pr_err("sk: failed to add cdev\n");
        unregister_chrdev_region(sk_dev, SK_DEV_COUNT);
        return ret;
    }

    pr_info("sk: device registered (major=%d minor=%d)\n", MAJOR(sk_dev), MINOR(sk_dev));
    return 0;
}

/* 문자 디바이스 해제 */
static void sk_unregister_cdev(void)
{
    cdev_del(&sk_cdev);
    unregister_chrdev_region(sk_dev, SK_DEV_COUNT);
    pr_info("sk: device unregistered\n");
}

/* 모듈 init/exit */
static int __init sk_init(void)
{
    pr_info("sk: module loaded\n");
    return sk_register_cdev();
}

static void __exit sk_exit(void)
{
    sk_unregister_cdev();
    pr_info("sk: module unloaded\n");
}

module_init(sk_init);
module_exit(sk_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("sk");
MODULE_DESCRIPTION("sk: Skeleton Driver - write() Example");
