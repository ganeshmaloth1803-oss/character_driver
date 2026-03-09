#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>

#include "char_device.h"
#include "ioctl_commands.h"
#include "device_buffer.h"

static dev_t dev_number;
static struct cdev char_cdev;
static struct class *char_class;
static struct device *char_device;

char device_buffer[BUFFER_SIZE];
int data_ready = 0;
int device_config = 0;

wait_queue_head_t read_queue;
struct mutex device_mutex;

int device_open(struct inode *inode, struct file *file)
{
    pr_info("char_device: device opened\n");
    return 0;
}

int device_release(struct inode *inode, struct file *file)
{
    pr_info("char_device: device closed\n");
    return 0;
}

ssize_t device_read(struct file *file,
                    char __user *user_buffer,
                    size_t len,
                    loff_t *offset)
{
    if(wait_event_interruptible(read_queue, data_ready != 0))
        return -ERESTARTSYS;

    mutex_lock(&device_mutex);

    if(copy_to_user(user_buffer, device_buffer, len))
    {
        mutex_unlock(&device_mutex);
        return -EFAULT;
    }

    data_ready = 0;

    mutex_unlock(&device_mutex);

    pr_info("char_device: data read\n");

    return len;
}

ssize_t device_write(struct file *file,
                     const char __user *user_buffer,
                     size_t len,
                     loff_t *offset)
{
    mutex_lock(&device_mutex);

    if(copy_from_user(device_buffer, user_buffer, len))
    {
        mutex_unlock(&device_mutex);
        return -EFAULT;
    }

    data_ready = 1;

    wake_up_interruptible(&read_queue);

    mutex_unlock(&device_mutex);

    pr_info("char_device: data written\n");

    return len;
}

long device_ioctl(struct file *file,
                  unsigned int cmd,
                  unsigned long arg)
{
    switch(cmd)
    {
        case IOCTL_SET_CONFIG:

            if(copy_from_user(&device_config, (int *)arg, sizeof(device_config)))
                return -EFAULT;

            pr_info("char_device: config set = %d\n", device_config);
            break;

        case IOCTL_GET_CONFIG:

            if(copy_to_user((int *)arg, &device_config, sizeof(device_config)))
                return -EFAULT;

            pr_info("char_device: config read\n");
            break;

        default:
            return -EINVAL;
    }

    return 0;
}

static struct file_operations fops =
{
    .owner = THIS_MODULE,
    .open = device_open,
    .read = device_read,
    .write = device_write,
    .unlocked_ioctl = device_ioctl,
    .release = device_release
};

static int __init char_driver_init(void)
{
    alloc_chrdev_region(&dev_number, 0, 1, DEVICE_NAME);

    cdev_init(&char_cdev, &fops);
    cdev_add(&char_cdev, dev_number, 1);

    char_class = class_create(THIS_MODULE, CLASS_NAME);
    char_device = device_create(char_class, NULL, dev_number, NULL, DEVICE_NAME);

    init_waitqueue_head(&read_queue);
    mutex_init(&device_mutex);

    pr_info("char_device: driver loaded\n");

    return 0;
}

static void __exit char_driver_exit(void)
{
    device_destroy(char_class, dev_number);
    class_destroy(char_class);

    cdev_del(&char_cdev);

    unregister_chrdev_region(dev_number, 1);

    pr_info("char_device: driver unloaded\n");
}

module_init(char_driver_init);
module_exit(char_driver_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Embedded Linux Developer");
MODULE_DESCRIPTION("Character Device Driver with IOCTL, Wait Queue and Synchronization");
