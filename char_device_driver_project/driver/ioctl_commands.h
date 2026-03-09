#ifndef IOCTL_COMMANDS_H
#define IOCTL_COMMANDS_H

#include <linux/ioctl.h>

#define DEVICE_MAGIC 'D'

#define IOCTL_SET_CONFIG _IOW(DEVICE_MAGIC, 1, int)
#define IOCTL_GET_CONFIG _IOR(DEVICE_MAGIC, 2, int)

#endif
