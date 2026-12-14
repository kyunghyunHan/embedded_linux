#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/string.h>
#include <linux/ioctl.h>

#define DEVICE_NAME "sk_dev" 
#define SK_DEV_COUNT 1
#define SK_BUF_SIZE 128

/* ioctl magic number */
#define SK_IOCTL_MAGIC 'S'
#define SK_IOCTL_HELLO _IO(SK_IOCTL_MAGIC, 0)
#define SK_IOCTL_SET _IOW(SK_IOCTL_MAGIC, 1, char *)
#define SK_IOCTL_GET _IOR(SK_IOCTL_MAGIC, 2, char *)

static dev_t sk_dev;
static struct cdev sk_cdev;
static char sk_buffer[SK_BUF_SIZE];
static size_t sk_buf_len;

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
    if (len >= SK_BUF_SIZE)
        len = SK_BUF_SIZE - 1;

    if (copy_from_user(sk_buffer, buf, len))
        return -EFAULT;

    sk_buffer[len] = '\0';  // NULL terminate
    sk_buf_len = len;

    pr_info("sk: received from user: %s\n", sk_buffer);
    return len;
}

/* read */
static ssize_t sk_read(struct file *file, char __user *buf, size_t len, loff_t *offset)
{
    if (*offset >= sk_buf_len)
        return 0;  // EOF

    if (len > sk_buf_len - *offset)
        len = sk_buf_len - *offset;

    if (copy_to_user(buf, sk_buffer + *offset, len))
        return -EFAULT;

    *offset += len;
    pr_info("sk: sent %zu bytes to user\n", len);
    return len;
}

/* ioctl */
static long sk_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    char __user *ubuf = (char __user *)arg;

    switch (cmd) {
    case SK_IOCTL_HELLO:
        pr_info("sk: ioctl hello received\n");
        break;

    case SK_IOCTL_SET:
        if (copy_from_user(sk_buffer, ubuf, SK_BUF_SIZE - 1))
            return -EFAULT;
        sk_buffer[SK_BUF_SIZE - 1] = '\0';  // NULL terminate
        sk_buf_len = strlen(sk_buffer);
        pr_info("sk: ioctl set buffer: %s\n", sk_buffer);
        break;

    case SK_IOCTL_GET:
        if (sk_buf_len == 0) {
            pr_info("sk: ioctl get: buffer empty\n");
            return 0;
        }

        /* +1 해서 '\0'까지 같이 복사 */
        if (copy_to_user(ubuf, sk_buffer, sk_buf_len + 1))
            return -EFAULT;

        pr_info("sk: ioctl get buffer sent to user: %s\n", sk_buffer);
        break;

    default:
        return -ENOTTY;
    }

    return 0;
}

/* file_operations */
static struct file_operations sk_fops = {
    .owner = THIS_MODULE,
    .open = sk_open,
    .release = sk_release,
    .write = sk_write,
    .read = sk_read,
    .unlocked_ioctl = sk_ioctl,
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
MODULE_DESCRIPTION("sk: Skeleton Driver - write(), read(), ioctl(3) Example");
