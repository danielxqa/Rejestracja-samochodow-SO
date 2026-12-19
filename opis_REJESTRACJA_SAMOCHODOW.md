# Opis projektu: Temat 13 – Rejestracja samochodów

- **Autor:** Daniel Gramatyka
- **Repozytorium GitHub**

## 1. Założenia projektu
Projekt symuluje działanie wydziału komunikacji urzędu miasta zajmującego się rejestracją pojazdów kategorii **M, N, L, O oraz T, C, R**. Urząd jest czynny w godzinach od $T_p$ do $T_k$, a w budynku może przebywać jednocześnie maksymalnie $N$ petentów.

### Stanowiska i limity
- **Kategoria M:** 3 urzędników ze wspólną kolejką (ok. 60% petentów, limit $X_1$ na osobę).
- **Kategorie N, L, O, TCR:** po 1 urzędniku z indywidualnymi kolejkami (po ok. 10% petentów, limity $X_2, X_3, X_4, X_5$).
- **Przerwy:** co losowy czas każdy pracownik ma 10-minutową przerwę, przy czym na przerwie może być jednocześnie maksymalnie 1 z 7 pracowników.
- **Automaty biletowe:** 3 automaty (zawsze działa min. 1; 2. uruchamia się przy kolejce $\ge N/3$, 3. przy kolejce $\ge 2N/3$).
- **Pojazdy niepodlegające rejestracji:** rowery, hulajnogi elektryczne, pojazdy wolnobieżne, wozy konne – petenci są odsyłani.
- **Skierowania i kasa:** urzędnicy M mogą skierować ok. 40% petentów do innych kategorii, a wszyscy urzędnicy ok. 70% petentów do kasy (po opłacie powrót bez kolejki).
- **VIP:** osoby uprawnione (np. policja, straż pożarna) podchodzą do stanowiska bez kolejki.

### Obsługa sygnałów od Dyrektora
- **Sygnał 1 (`SIGUSR1`):** wskazany urzędnik kończy obsługę bieżącego petenta i kończy pracę przed zamknięciem urzędu; nieprzyjęci petenci zapisywani są do raportu.
- **Sygnał 2 (`SIGUSR2`):** natychmiastowa ewakuacja – wszyscy petenci opuszczają budynek.

## 2. Planowane moduły programu
1. `dyrektor` – proces główny, inicjalizacja i sprzątanie IPC, uruchamianie procesów przez `fork()`/`exec()`, wysyłanie sygnałów.
2. `rejestracja` – obsługa kolejki wejściowej i dynamicznego uruchamiania automatów biletowych.
3. `urzednik` – obsługa stanowisk M/N/L/O/TCR, przerw, limitów przyjęć i skierowań.
4. `petent` – symulacja przyjścia petenta, pobrania biletu, wizyty u urzędnika oraz ewentualnej opłaty w kasie.
5. Moduł wspólny (`common.h`, `ipc.c`, `logger.c`) – struktury danych, obsługa błędów (`perror`/`errno`), synchronizacja i zapis logów.

## 3. Planowane testy funkcjonalne
1. **Test limitów pojemności i kolejek:** uruchomienie dużej liczby petentów naraz i sprawdzenie, czy w budynku nie przebywa więcej niż $N$ osób oraz czy 2. i 3. automat biletowy uruchamiają się/zamykają zgodnie z progami $N/3$ i $2N/3$.
2. **Test wyczerpania limitów przyjęć:** ustawienie niskich wartości $X_1\text{–}X_5$ i weryfikacja, czy po wyczerpaniu limitów petenci nie pobierają biletów, a przy wyczerpaniu wszystkich limitów nie są wpuszczani do budynku.
3. **Test wyłączności przerwy pracowników:** weryfikacja na podstawie logów, że w żadnym momencie na przerwie nie przebywa więcej niż 1 z 7 urzędników jednocześnie.
4. **Test sygnałów (wcześniejsze zamknięcie stanowiska i ewakuacja):** wysłanie `SIGUSR1` do urzędnika w trakcie obsługi (powinien dokończyć bieżącego petenta i zapisać nieprzyjętych w raporcie) oraz `SIGUSR2` (natychmiastowe wyjście petentów i poprawne usunięcie struktur IPC).