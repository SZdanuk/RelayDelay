# RelayDelay - przekaźnik czasowy na ATmega8

ATmega8, wewnętrzny RC 1 MHz. Czas liczony od włączenia zasilania (lub od zmiany nastaw).

## Nastawy
- **Przełącznik A** (PD0..PD3): mnożnik 1-9.
- **Przełącznik B** (PB7, PD5, PD6, PD7): zakres 1-9. 1-3 = s, 4-6 = min, 7-9 = h, w grupie x1 / x10 / x100.
  Czas = A * mnożnik * jednostka, od 1 s do 900 h.
- **Zworki** (PC1..PC3, do masy): dokładnie jedna.
  1 = przekaźniki ON, po czasie OFF. 2 = OFF, po czasie ON. 3 = przełączanie obu przekaźników co czas.
- Zmiana nastaw (po 300 ms stabilnego odczytu) restartuje odliczanie.

## Diody
- Dioda trybu pokazuje aktywny tryb.
- Start odliczania (po RESET, po zmianie nastaw albo po usunięciu błędu): wszystkie diody (status + 3 diody trybu) świecą razem 0,5 s.
- Status: krótki błysk przy każdej odliczonej sekundzie (liczba błysków = liczba sekund od startu), świeci ciągle = tryb 1/2 zakończony.
- Błędy: 1 mignięcie = przełącznik > 9, 3 mignięcia = brak zworki lub więcej niż jedna,
  linijka na diodach trybu = A lub B na 0. Błąd znika po poprawieniu nastaw.

## Budowanie
    make          # build/relaydelay.hex + rozmiar
    make test     # testy logiki na PC (gcc)
    make flash    # avrdude, usbasp
    make fuses    # lfuse 0xE1, hfuse 0xD9

## Struktura
- src/logic.[ch]  - automat stanów i przeliczanie czasu (bez sprzętu)
- src/status.[ch] - zestawienie wyjść i wzorce diod (bez sprzętu)
- src/hal.[ch]    - jedyny plik dotykający rejestrów
- src/main.c      - pętla: tick 100 ms -> odczyt -> logika -> wyjścia
