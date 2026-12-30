#include <cstdio>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int src = open("source.txt", O_RDONLY);
    if (src == -1) { perror("source.txt"); return 1; }

    int dst = open("backup.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst == -1) { perror("backup.txt"); close(src); return 1; }

    char buf[32];
    ssize_t n;
    while ((n = read(src, buf, sizeof(buf))) > 0) {
        ssize_t done = 0;
        while (done < n) {                      // handle partial writes
            ssize_t w = write(dst, buf + done, n - done);
            if (w == -1) { perror("write"); return 1; }
            done += w;
        }
    }
    if (n == -1) { perror("read"); return 1; }

    close(src);
    close(dst);
    return 0;
}
