#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include "logger.h"

int zapisz_log(const char *tekst)
{
    int fd = open("logs/symulacja.log",
                  O_WRONLY | O_CREAT | O_APPEND, 0600);

    if (fd == -1) {
        perror("open log");
        return -1;
    }

    size_t pozostalo = strlen(tekst);

    while (pozostalo > 0) {
        ssize_t zapisano = write(fd, tekst, pozostalo);

        if (zapisano == -1 && errno == EINTR)
            continue;

        if (zapisano <= 0) {
            if (zapisano == 0)
                errno = EIO;

            perror("write log");

            if (close(fd) == -1)
                perror("close log");

            return -1;
        }

        tekst += zapisano;
        pozostalo -= (size_t)zapisano;
    }

    if (close(fd) == -1) {
        perror("close log");
        return -1;
    }

    return 0;
}
