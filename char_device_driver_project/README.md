# Linux Character Device Driver

## Overview
This project implements a Linux Kernel Character Device Driver that enables communication
between user space and kernel space through the /dev interface.

## Features
- Character device registration
- File operations (open, read, write, ioctl, release)
- IOCTL-based configuration interface
- Wait queue for event-driven communication
- Kernel synchronization using mutex
- User–kernel data transfer using copy_to_user() and copy_from_user()

## Build Driver
cd driver
make

## Insert Driver
sudo insmod char_device.ko

## Verify Device
ls /dev/example_char_device

## Compile User Application
cd ../user_app
gcc user_test.c -o user_test

## Run
sudo ./user_test

## Check Kernel Logs
dmesg
