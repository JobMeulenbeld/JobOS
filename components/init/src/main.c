// SPDX-License-Identifier: GPL-2.0-only
// Copyright (C) 2026 Job Meulenbeld

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <unistd.h>

static int mount_filesystem(const char *source, const char *target, const char *filesystem, unsigned long flags)
{
    if (mount(source, target, filesystem, flags, NULL) == -1) {
        fprintf(
            stderr,
            "[init] Failed to mount %s: %s\n",
            target,
            strerror(errno)
        );

        return -1;
    }

    printf("[init] Mounted %s\n", target);

    return 0;
}

static void run_shell(void)
{
    if (setsid() == -1) {
        perror("[init] setsid");
        _exit(EXIT_FAILURE);
    }

    int tty = open("/dev/ttyS0", O_RDWR);

    if (tty == -1) {
        perror("[init] open terminal");
        _exit(EXIT_FAILURE);
    }

    if (ioctl(tty, TIOCSCTTY, 0) == -1) {
        perror("[init] acquire controlling terminal");
        _exit(EXIT_FAILURE);
    }

    if (dup2(tty, STDIN_FILENO) == -1 ||
        dup2(tty, STDOUT_FILENO) == -1 ||
        dup2(tty, STDERR_FILENO) == -1) {
        perror("[init] redirect terminal");
        _exit(EXIT_FAILURE);
    }

    if (tty > STDERR_FILENO) {
        close(tty);
    }

    char *const args[] = {
        "/bin/bash",
        "--noprofile",
        "--norc",
        "-i",
        NULL
    };

    char *const env[] = {
        "PATH=/bin:/usr/bin:/sbin:/usr/sbin",
        "HOME=/",
        "TERM=vt100",
        "USER=root",
        "LOGNAME=root",
        "SHELL=/bin/bash",
        "PS1=JobOS:\\w# ",
        NULL
    };

    execve(args[0], args, env);

    perror("[init] execve");
    _exit(EXIT_FAILURE);
}

static void supervise_shell(void)
{
    for (;;) {
        printf("[init] Starting shell...\n");

        pid_t shell = fork();

        if (shell == -1) {
            perror("[init] fork");
            sleep(1);
            continue;
        }

        if (shell == 0) {
            run_shell();
        }

        for (;;) {
            int status;
            pid_t child = waitpid(-1, &status, 0);

            if (child == -1) {
                if (errno == EINTR) {
                    continue;
                }

                perror("[init] waitpid");
                break;
            }

            if (child == shell) {
                if (WIFEXITED(status)) {
                    printf("[init] Shell exited with status %d.\n",
                           WEXITSTATUS(status));
                } else if (WIFSIGNALED(status)) {
                    printf("[init] Shell terminated by signal %d.\n",
                           WTERMSIG(status));
                }

                break;
            }
        }

        sleep(1);
    }
}

int main(void)
{
    if (getpid() != 1) {
        fprintf(stderr, "[init] Must run as PID 1.\n");
        return EXIT_FAILURE;
    }

    setvbuf(stdout, NULL, _IONBF, 0);

    printf("\n");
    printf("Welcome to JobOS!\n");
    printf("Easy to use. Rewarding to master.\n");
    printf("\n");

    printf("[init] Initializing system...\n");

    int failures = 0;

    failures += mount_filesystem(
        "proc",
        "/proc",
        "proc",
        MS_NOSUID | MS_NODEV | MS_NOEXEC
    ) != 0;

    failures += mount_filesystem(
        "sysfs",
        "/sys",
        "sysfs",
        MS_NOSUID | MS_NODEV | MS_NOEXEC
    ) != 0;

    failures += mount_filesystem(
        "devtmpfs",
        "/dev",
        "devtmpfs",
        MS_NOSUID
    ) != 0;

    failures += mount_filesystem(
        "tmpfs",
        "/run",
        "tmpfs",
        MS_NOSUID | MS_NODEV
    ) != 0;

    if (failures == 0) {
        printf("[init] System initialization complete.\n");
    } else {
        fprintf(
            stderr,
            "[init] Initialization completed with %d errors.\n",
            failures
        );
    }

    supervise_shell();

    return EXIT_SUCCESS;
}