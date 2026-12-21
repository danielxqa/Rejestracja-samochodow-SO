#ifndef COMMON_H
#define COMMON_H

#include <sys/types.h>
#include <sys/ipc.h>

/* Ścieżka bazowa do generowania kluczy FTOK */
#define FTOK_PATH "."
#define FTOK_ID_SHM 'S'
#define FTOK_ID_SEM 'E'
#define FTOK_ID_MSG 'M'

/* Minimalne prawa dostępu do zasobów */
#define IPC_PERMS 0600

/* Parametry domyślne urzędu (do walidacji / nadpisania przy starcie) */
#define MAX_KLIENTOW_BUDYNEK 30
#define LICZBA_BILETOMATOW 3
#define LICZBA_URZEDNIKOW 7   /* 3x M, 1x N, 1x L, 1x O, 1x TCR */
#define LICZBA_URZEDNIKOW_M 3

/* Kategorie pojazdów obsługiwane przez wydział komunikacji */
typedef enum {
    KAT_M = 0,          /* Pojazdy do przewozu osób (3 urzędników) */
    KAT_N,              /* Pojazdy ciężarowe i dostawcze */
    KAT_L,              /* Jednoślady, trzykołowce, czterokołowce */
    KAT_O,              /* Przyczepy i naczepy */
    KAT_TCR,            /* Ciągniki i przyczepy rolnicze */
    KAT_NIEREJESTROWANE /* Rowery, hulajnogi, wolnobieżne, wozy konne */
} KategoriaPojazdu;

/* Indeksy semaforów w zbiorze System V */
enum {
    SEM_SHM_LOCK = 0,   /* Muteks na pamięć dzieloną */
    SEM_BUDYNEK,        /* Limit N petentów w budynku */
    SEM_PRZERWA,        /* Maks. 1 z 7 pracowników na przerwie */
    SEM_LOG_LOCK,       /* Synchronizacja zapisu do pliku logów */
    SEM_COUNT
};

/* Struktura stanu urzędu w pamięci dzielonej */
typedef struct {
    int urząd_otwarty;
    int ewakuacja;
    int liczba_w_budynku;
    int kolejka_biletomat;
    int aktywne_biletomaty;
    int limity_przyjec[5];       /* Pozostałe limity dla M, N, L, O, TCR */
    int przyjeci_ogolem;
    int odeslani_ogolem;
    pid_t pidy_urzednikow[LICZBA_URZEDNIKOW];
} StanUrzedu;

/* Typy komunikatów w kolejce komunikatów */
#define MSG_TYPE_BILET      1
#define MSG_TYPE_KAT_M      2
#define MSG_TYPE_KAT_N      3
#define MSG_TYPE_KAT_L      4
#define MSG_TYPE_KAT_O      5
#define MSG_TYPE_KAT_TCR    6
#define MSG_TYPE_KASA       7

/* Struktura komunikatu petenta */
typedef struct {
    long mtype;
    pid_t pid_petenta;
    int kategoria;
    int czy_vip;
    int czy_skierowanie;
    int czy_po_kasie;
} KomunikatPetenta;

#endif /* COMMON_H */
