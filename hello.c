#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/cdev.h>

static dev_t dev_num;
static struct class *paradise_class;
static struct cdev paradise_cdev;

static int paradise_open(struct inode *i, struct file *f) { return 0; }
static int paradise_release(struct inode *i, struct file *f) { return 0; }
static ssize_t paradise_read(struct file *f, char __user *buf, size_t len, loff_t *off) { return 0; }
static ssize_t paradise_write(struct file *f, const char __user *buf, size_t len, loff_t *off) { return len; }
static long paradise_ioctl(struct file *f, unsigned int cmd, unsigned long arg) { return 0; }

static struct file_operations fops = {
    .owner = THIS_MODULE,
    .open = paradise_open,
    .release = paradise_release,
    .read = paradise_read,
    .write = paradise_write,
    .unlocked_ioctl = paradise_ioctl,
};

static int __init hello_init(void) {
    alloc_chrdev_region(&dev_num, 0, 1, "paradise");
    cdev_init(&paradise_cdev, &fops);
    cdev_add(&paradise_cdev, dev_num, 1);
    paradise_class = class_create(THIS_MODULE, "paradise");
    device_create(paradise_class, NULL, dev_num, NULL, "paradise");
    printk(KERN_INFO "paradise: node /dev/paradise created!\n");
    return 0;
}

static void __exit hello_exit(void) {
    device_destroy(paradise_class, dev_num);
    class_destroy(paradise_class);
    cdev_del(&paradise_cdev);
    unregister_chrdev_region(dev_num, 1);
    printk(KERN_INFO "paradise: bye!\n");
}

module_init(hello_init);
module_exit(hello_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Gilver");
MODULE_DESCRIPTION("Paradise dummy");
