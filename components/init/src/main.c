// SPDX-License-Identifier: GPL-2.0-only
// Copyright (C) 2026 Job Meulenbeld

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/types.h>
#include <sys/wait.h>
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

static void reap_children(void)
{
    for (;;) {
        pid_t pid = waitpid(-1, NULL, WNOHANG);

        if (pid > 0) {
            continue;
        }

        if (pid == -1 && errno == EINTR) {
            continue;
        }

        break;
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

    printf("[init] Entering idle loop.\n");

    for (;;) {
        reap_children();
        sleep(1);
    }
}