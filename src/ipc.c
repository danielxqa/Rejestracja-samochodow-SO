#include <stdio.h>
#include <sys/shm.h>
#include "ipc.h"

/* Tworzenie segmentu pamieci dzielonej */
int utworz_pamiec(void)
{
    key_t klucz = ftok(FTOK_PATH, FTOK_ID_SHM);

    if (klucz == (key_t)-1) {
        perror("ftok");
        return -1;
    }

    int id = shmget(klucz, sizeof(StanUrzedu),
                    IPC_CREAT | IPC_EXCL | IPC_PERMS);

    if (id == -1)
        perror("shmget");

    return id;
}

/* Dolaczenie pamieci do procesu */
StanUrzedu *dolacz_pamiec(int id)
{
    void *adres = shmat(id, NULL, 0);

    if (adres == (void *)-1) {
        perror("shmat");
        return NULL;
    }

    return adres;
}

/* Odlaczenie pamieci od procesu */
int odlacz_pamiec(StanUrzedu *stan)
{
    if (shmdt(stan) == -1) {
        perror("shmdt");
        return -1;
    }

    return 0;
}

/* Usuniecie segmentu pamieci */
int usun_pamiec(int id)
{
    if (shmctl(id, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        return -1;
    }

    return 0;
}
