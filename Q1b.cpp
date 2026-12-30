#include <cstdio>
#include <cstring>
#include <iostream>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd = open("msg_fifo", O_WRONLY);
    if (fd == -1) { perror("open"); return 1; }

    const char *msg = "Hello OS";
    if (write(fd, msg, strlen(msg)) == -1) { perror("write"); close(fd); return 1; }
    std::cout << "Message sent" << std::endl;

    close(fd);
    return 0;
}
