#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sched.h>
#include <sys/wait.h>
#include <sys/mount.h>

#define STACK_SIZE (1024 * 1024)

static int child_func(void *arg) {
    char **args = (char **)arg;

    char *rootfs = args[0];
    char *cmd = args[1];

    if (chroot(rootfs) != 0) {
        perror("chroot failed");
        exit(1);
    }

    if (chdir("/") != 0) {
        perror("chdir failed");
    }

    if (mount("proc", "/proc", "proc", 0, NULL) != 0) {
        perror("mount failed");
    }

    execlp(cmd, cmd, NULL);

    perror("exec failed");
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage:\n");
        printf("./engine start <id> <rootfs> <command>\n");
        return 1;
    }

    if (strcmp(argv[1], "start") == 0) {
        if (argc < 5) {
            printf("Usage: ./engine start <id> <rootfs> <command>\n");
            return 1;
        }

        char *id = argv[2];
        char *rootfs = argv[3];
        char *cmd = argv[4];

        char *child_args[] = {rootfs, cmd, NULL};

        void *stack = malloc(STACK_SIZE);
        if (!stack) {
            perror("malloc failed");
            return 1;
        }

        pid_t pid = clone(child_func,
                          stack + STACK_SIZE,
                          CLONE_NEWPID | CLONE_NEWUTS | CLONE_NEWNS | SIGCHLD,
                          child_args);

        if (pid < 0) {
            perror("clone failed");
            return 1;
        }

        printf("Container %s started with PID %d\n", id, pid);
        return 0;
    }

    printf("Invalid command\n");
    return 1;
}
