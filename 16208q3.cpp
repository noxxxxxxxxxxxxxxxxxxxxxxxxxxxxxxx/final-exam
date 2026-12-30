#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        std::cout << "Child PID: " << getpid() << std::endl;
        exit(0);
    }
    wait(NULL);
    std::cout << "Parent PID: " << getpid() << std::endl;
    std::cout << "Child completed" << std::endl;
    return 0;
}
