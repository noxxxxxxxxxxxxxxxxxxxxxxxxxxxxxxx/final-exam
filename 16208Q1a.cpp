#include <iostream>
#include <cerrno>
#include <cstdio>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    if (mkfifo("msg_fifo", 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        return 1;
    }
    std::cout << "Waiting for sender..." << std::endl;

    int fd = open("msg_fifo", O_RDONLY);   // blocks until a writer opens
    if (fd == -1) { perror("open"); return 1; }

    char buf[64];
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    if (n == -1) { perror("read"); close(fd); return 1; }
    buf[n] = '\0';
    std::cout << "Received: " << buf << std::endl;

    close(fd);
    unlink("msg_fifo");
    return 0;
}
