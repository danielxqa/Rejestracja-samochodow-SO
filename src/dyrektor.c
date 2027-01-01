#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include "common.h"
#include "logger.h"

int main(void)
{
    printf("Dyrektor: start symulacji\n");
    if (zapisz_log("Dyrektor: start symulacji\n") == -1)
    return 1;

    printf("Limit petentow: %d\n",
           MAX_KLIENTOW_BUDYNEK);

    printf("Liczba urzednikow: %d\n",
           LICZBA_URZEDNIKOW);

    printf("Liczba biletomatow: %d\n",
           LICZBA_BILETOMATOW);

    fflush(stdout);

    /* Utworzenie procesu petenta */
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    }

    /* Proces potomny */
    if (pid == 0) {
        execl("./bin/petent", "petent", (char *)NULL);

        perror("execl");
        _exit(1);
    }

    /* Proces macierzysty czeka na petenta */
    int status;
    pid_t wynik;

    do {
        wynik = waitpid(pid, &status, 0);
    } while (wynik == -1 && errno == EINTR);

    if (wynik == -1) {
        perror("waitpid");
        return 1;
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        fprintf(stderr, "Petent zakonczyl sie bledem\n");
        return 1;
    }

    printf("Dyrektor: petent zakonczyl prace\n");
    if (zapisz_log("Dyrektor: petent zakonczyl prace\n") == -1)
    return 1;

    return 0;
}
