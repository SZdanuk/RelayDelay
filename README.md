# RelayDelay - przekaźnik czasowy na ATmega8

Uniwersalny przekaźnik czasowy zasilany z 230 V AC. Po ustawionym czasie (od 1 s do 900 h)
załącza, wyłącza albo cyklicznie przełącza napięcie 230 V na wyjściu. Czas ustawia się dwoma
przełącznikami obrotowymi, a tryb pracy zworką.

## Podłączenie

- **IN** (J1): zasilanie 230 V AC. Zacisk 1 = L, zacisk 3 = N. Środkowy zacisk nie jest podłączony.
- **OUT** (J2): wyjście 230 V do odbiornika. Zacisk 1 = L, zacisk 3 = N. Środkowy zacisk nie jest podłączony.
- Dwa przekaźniki (K1, K3) rozłączają oba przewody, L i N. Zawsze pracują razem.
- Zasilacz HLK-PM01 robi z 230 V napięcie 5 V dla elektroniki.

> Na płytce jest 230 V. Nastawy zmieniaj i zworki przekładaj tylko przy odłączonym zasilaniu
> albo narzędziem izolowanym.

## Ustawianie czasu

Czas = **A × zakres z B**.

- **Przełącznik A** (SW1, opis „A”): mnożnik 1-9.
- **Przełącznik B** (SW2, opis „B”): zakres.

| B | zakres | B | zakres | B | zakres |
|---|--------|---|--------|---|--------|
| 1 | 1 s    | 4 | 1 min  | 7 | 1 h    |
| 2 | 10 s   | 5 | 10 min | 8 | 10 h   |
| 3 | 100 s  | 6 | 100 min| 9 | 100 h  |

Przykłady: A=5, B=1 daje 5 s. A=3, B=2 daje 30 s. A=1, B=4 daje 1 min. A=9, B=9 daje 900 h (37,5 doby).

Pozycja 0 na A albo na B jest błędem (patrz „Błędy”).

## Tryby pracy (zworki)

Zworki są w kolumnie przy prawej krawędzi płytki, nad przyciskiem RESET. Załóż **dokładnie jedną**.

| Zworka | Opis na płytce | Dioda | Działanie |
|--------|----------------|-------|-----------|
| J6 (górna)    | ON->OFF | D5 | Wyjście załącza się od razu, po czasie wyłącza się i tak zostaje. |
| J4 (środkowa) | OFF->ON | D6 | Wyjście jest wyłączone, po czasie załącza się i tak zostaje. |
| J5 (dolna)    | ON&OFF  | D7 | Wyjście przełącza się co ustawiony czas (czas włączenia = czas wyłączenia), bez końca. |

## Kiedy zaczyna się odliczanie

- Po włączeniu zasilania albo po naciśnięciu **RESET**.
- Po każdej zmianie przełącznika A, B albo zworki. Nowe nastawy są przyjmowane, gdy przez 0,3 s
  się nie zmieniają. Odliczanie startuje wtedy od zera, a w trybie ON->OFF wyjście od razu się załącza.
- Po poprawieniu błędnych nastaw.

Krótkie zakłócenia odczytu (poniżej 0,3 s) są ignorowane i nie przerywają odliczania.

Żeby powtórzyć zakończony tryb ON->OFF albo OFF->ON, naciśnij RESET albo zmień nastawy.
Czas najlepiej mierzyć od puszczenia RESET. Każde przestawienie przełącznika w trakcie odliczania
zaczyna je od nowa.

## Diody

- **POWER (D3)**: świeci zawsze, gdy jest zasilanie.
- **Diody trybu (D5, D6, D7)**: świeci dioda wybranego trybu.
- **STATUS (D4)**:
  - Start odliczania: wszystkie cztery diody (STATUS, D5, D6, D7) świecą razem przez 0,5 s.
  - Odliczanie: krótki błysk przy każdej odliczonej sekundzie. Liczba błysków = liczba sekund od startu.
  - Świeci ciągle: tryb ON->OFF albo OFF->ON zakończony.

### Błędy

Przy błędzie wyjście jest wyłączone. Błąd znika sam po poprawieniu nastaw, a odliczanie startuje od nowa.

| Sygnał | Przyczyna |
|--------|-----------|
| STATUS miga 3 razy, potem 2 s przerwy | brak zworki albo założona więcej niż jedna |
| D5, D6, D7 zapalają się i gasną po kolei („linijka”) | A albo B ustawiony na 0 |
| STATUS miga 1 raz, potem 2 s przerwy | odczyt przełącznika większy niż 9 |

## Programowanie

Programator USBasp na złączu ISP (J3). Płytka musi mieć własne zasilanie, bo USBasp jej nie zasila.
Wgrywaj z wolnym zegarem `-B 1500`, bo przy szybszym zdarzały się błędy weryfikacji.

    avrdude -p m8 -c usbasp -P usb -B 1500 -n                            # test połączenia, sygnatura 1E 93 07
    avrdude -p m8 -c usbasp -P usb -B 1500 -U flash:w:RelayDelay_Release_v1.0.1.hex:i   # wgranie programu

Fuse: wewnętrzny oscylator RC 1 MHz. Na płytce testowej jest L=0xC1, H=0xD9. `make fuses` ustawia
L=0xE1, H=0xD9, a różnica dotyczy tylko czasu startu oscylatora.

`RelayDelay_Release_v<wersja>.hex` w katalogu głównym to wydanie sprawdzone na płytce.

## Wersja

Numer wersji jest w jednym miejscu: w pliku `VERSION`. Czytają go Atmel Studio i Makefile.
Przy nowym wydaniu zmień tylko ten plik.

## Budowanie

Atmel Studio: otwórz `RelayDelay.atsln`, wybierz konfigurację **Release** na pasku narzędzi
(lista obok przycisku Start, domyślnie jest Debug) i zbuduj (F7). Wynik:
`Release\RelayDelay_Release_v<wersja>.hex`. Konfiguracja Debug daje `Debug\RelayDelay.hex`,
większy i bez optymalizacji rozmiaru, tylko do debugowania.

Makefile:

    make                # build/relaydelay.hex + rozmiar
    make release        # kopiuje go jako RelayDelay_Release_v<wersja>.hex do katalogu głównego
    make test           # testy logiki na PC (gcc)
    make flash          # wgranie build/relaydelay.hex (avrdude, usbasp)
    make flash-release  # wgranie RelayDelay_Release_v<wersja>.hex
    make fuses          # lfuse 0xE1, hfuse 0xD9

avr-gcc i avrdude muszą być w PATH.

## Struktura

- src/logic.[ch]  - automat stanów i przeliczanie czasu (bez sprzętu)
- src/status.[ch] - zestawienie wyjść i wzorce diod (bez sprzętu)
- src/hal.[ch]    - jedyny plik dotykający rejestrów (mapa pinów w komentarzu na początku)
- src/main.c      - pętla: tick 100 ms -> odczyt -> logika -> wyjścia
- tests/          - testy logiki na PC
- tools/          - programy testowe płytki: led_test.c (diody po kolei), switch_diag.c (odczyt A, B i zworek na diodach)
