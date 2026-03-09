#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include "../driver/ioctl_commands.h"

int main()
{
    int fd;
    char write_buf[] = "Hello Kernel Driver";
    char read_buf[100];
    int config = 50;

    fd = open("/dev/example_char_device", O_RDWR);

    if(fd < 0)
    {
        perror("open");
        return -1;
    }

    write(fd, write_buf, sizeof(write_buf));

    read(fd, read_buf, sizeof(read_buf));

    printf("Driver returned: %s\n", read_buf);

    ioctl(fd, IOCTL_SET_CONFIG, &config);

    config = 0;

    ioctl(fd, IOCTL_GET_CONFIG, &config);

    printf("Device Config: %d\n", config);

    close(fd);

    return 0;
}
