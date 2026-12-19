# System Rejestracji Samochodów (Wydział Komunikacji)

Projekt z przedmiotu **Systemy Operacyjne** 

## Autor
- **Imię i nazwisko:** Daniel Gramatyka
- **Temat:** Temat 13 – Rejestracja samochodów

## Opis ogólny
Symulacja pracy wydziału komunikacji w urzędzie miasta, realizowana jako aplikacja wieloprocesowa w języku C w środowisku Linux (uruchamiana na serwerze `torus.uck.pk.edu.pl`).

W systemie działają następujące procesy:
- **Dyrektor** – nadzoruje pracę urzędu, godziny otwarcia ($T_p$–$T_k$) oraz wysyła sygnały sterujące.
- **Rejestracja (biletomaty)** – 3 automaty biletowe uruchamiane dynamicznie w zależności od długości kolejki.
- **Urzędnicy** – 7 stanowisk (3x kategoria M, po 1x dla N, L, O oraz TCR) z dziennymi limitami przyjęć oraz mechanizmem naprzemiennych przerw.
- **Kasa** – obsługa opłat (ok. 70% petentów kierowanych przez urzędników, po opłacie powrót bez kolejki).
- **Petenci** – generowani losowo (również poza godzinami otwarcia), w tym osoby VIP oraz zgłoszenia pojazdów niepodlegających rejestracji.

## Planowane mechanizmy systemowe
- Tworzenie i synchronizacja procesów: `fork()`, `exec()`, `waitpid()`
- Mechanizmy IPC (System V): pamięć dzielona, semafory, kolejki komunikatów
- Obsługa sygnałów: `sigaction()`, `kill()` (m.in. wcześniejsze zakończenie pracy urzędnika, ewakuacja)
- Obsługa błędów: `perror()`, `errno`
- Logowanie przebiegu symulacji do pliku tekstowego

## Kompilacja i uruchomienie

