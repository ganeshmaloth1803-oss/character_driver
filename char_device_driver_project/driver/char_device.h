#ifndef CHAR_DEVICE_H
#define CHAR_DEVICE_H

#include <linux/fs.h>

#define DEVICE_NAME "example_char_device"
#define CLASS_NAME  "example_class"

#define BUFFER_SIZE 1024

int device_open(struct inode *inode, struct file *file);
int device_release(struct inode *inode, struct file *file);

ssize_t device_read(struct file *file,
                    char __user *user_buffer,
                    size_t len,
                    loff_t *offset);

ssize_t device_write(struct file *file,
                     const char __user *user_buffer,
                     size_t len,
                     loff_t *offset);

long device_ioctl(struct file *file,
                  unsigned int cmd,
                  unsigned long arg);

#endif
