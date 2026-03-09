#ifndef DEVICE_BUFFER_H
#define DEVICE_BUFFER_H

#include <linux/wait.h>
#include <linux/mutex.h>

extern char device_buffer[];
extern int data_ready;
extern int device_config;

extern wait_queue_head_t read_queue;
extern struct mutex device_mutex;

#endif
