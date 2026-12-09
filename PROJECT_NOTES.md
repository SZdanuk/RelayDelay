# RelayDelay - notatki projektu (stan na 2026-12-09)

Uniwersalny przekaźnik czasowy, ATmega8, wewnętrzny RC 1 MHz, avr-gcc. Autor: Sebastian Zdanuk.
Oryginał (stary, nieukończony) był w RelayDelay-main.zip; kod w src/ to wersja po refaktoryzacji i dokończeniu.

## Założenia funkcjonalne (potwierdzone przez autora)
- Czas liczony od włączenia zasilania lub od zmiany nastaw (nastawy muszą być stabilne 300 ms).
- Przełącznik A: 1-9. Przełącznik B: 1-9 (1-3 s, 4-6 min, 7-9 h; x1/x10/x100). Zakres 1 s do 900 h.
- Zworki, dokładnie jedna: 1 = ON po starcie, OFF po czasie; 2 = OFF, ON po czasie; 3 = przełączanie obu przekaźników co czas.
- Po zakończeniu trybu 1/2 urządzenie zostaje w stanie DONE do zmiany nastaw.
- Błędy konfiguracji znikają po poprawieniu nastaw.
- Start odliczania (RESET, zmiana nastaw, usunięcie błędu): wszystkie 4 diody świecą razem 0,5 s.
- Status podczas odliczania: błysk przy każdej odliczonej sekundzie (liczba błysków = sekundy), ciągle = tryb 1/2 zakończony.
- Błędy na diodach: 1 mignięcie = przełącznik > 9; 3 mignięcia = zła liczba zworek; linijka na diodach trybu = A lub B na 0.

## Mapa pinów (z oryginału, część to założenie!)
- Przekaźniki: PB0, PD4. Diody trybu: PC0, PC4, PB2. Dioda statusu: PC5. Punkty testowe PB1, PB6 (nieużywane, stan niski).
- Zworki PC1..PC3 (do masy). Przełącznik A: PD0..PD3. Przełącznik B: PB7, PD5, PD6, PD7. Wszystko aktywne stanem niskim.
- UWAGA: odczyt przełączników był w oryginale zakomentowany, więc przypisanie A/B do pinów to założenie.
- PB3..PB5 (MOSI/MISO/SCK) zrobione wejściami z pull-up (w oryginale wyjścia).

## Stan prac
- Kompiluje się bez ostrzeżeń: 1534 B flash. 1466 kontroli w testach na PC (make test).
- 2026-12-09: sygnalizacja z commita 21acda5 (błysk startu, status zsynchronizowany z sekundami)
  sprawdzona na płytce; RelayDelay_Release_v1.0.1.hex w repo to ta wersja (wersja w pliku VERSION).
- 2026-12-09: przetestowane na płytce (wersja 85e554b). Wszystkie 3 tryby i błąd zworek
  działają zgodnie z założeniami. Czas trzeba mierzyć od RESET albo od ostatniej zmiany nastaw
  (odliczanie startuje 0,3 s po zmianie, nie od późniejszej akcji użytkownika).
- Mapa pinów potwierdzona schematem PCB (KiCad) i programem tools/switch_diag.c: odczyt A, B i zworek poprawny.

## Płytka (z projektu PCB)
- Zworki w kolumnie przy prawej krawędzi, nad RESET: J6 „ON->OFF” = tryb 1 (PC1, dioda D5/PC0),
  J4 „OFF->ON” = tryb 2 (PC2, D6/PC4), J5 „ON&OFF” = tryb 3 (PC3, D7/PB2).
- D4 = STATUS (PC5), D3 = POWER (stale z +5V). SW1 = przełącznik A, SW2 = B.
- Płytka musi mieć własne zasilanie, USBasp jej nie zasila.

## Programy testowe (tools/)
- led_test.c: diody PC5, PC0, PC4, PB2 zapalają się po kolei.
- switch_diag.c: D5 mruga A razy, D6 mruga B razy, D7 numer zworki; status świeci cały cykl przy niestabilnym odczycie.
- Kompilacja: avr-gcc -mmcu=atmega8 -Os -o x.elf tools/plik.c && avr-objcopy -O ihex -R .eeprom x.elf x.hex
- Fusy (make fuses): lfuse 0xE1 (RC 1 MHz), hfuse 0xD9. Oryginał miał hfuse 0x99, czyli zaprogramowany WDTON.
  Kod działa z obiema wartościami (hal_init ustawia watchdog 1 s).

## Znane ograniczenia / do zrobienia
- Dokładność czasu: wewnętrzny RC ma kilka procent błędu (kalibracja OSCCAL albo kryształ 32,768 kHz na Timerze 2).
- Punkty testowe PB1/PB6: rola nieznana.
- Pierwszy test na sprzęcie: odłączone obciążenie, krótki czas (A=2, B=1), zworka trybu 1.

## Programowanie (usbasp, Windows)
    avrdude -c usbasp -p m8 -B 1500 -v                                   # sygnatura (ATmega8 = 1E 93 07)
    avrdude -c usbasp -p m8 -B 1500 -U lfuse:r:-:h -U hfuse:r:-:h        # odczyt fusów
    avrdude -c usbasp -p m8 -B 1500 -U flash:w:RelayDelay_Release_v1.0.1.hex:i   # wgranie
Stan na 2026-12-09: działa. avrdude 6.3 jest w C:\avrdude (nie ma go w PATH), USBasp ze sterownikiem libusbK.
Sygnatura 1E 93 07, fusy na płytce: L=0xC1 H=0xD9 E=0xFF (make fuses zmieniłby L na 0xE1, różnica tylko w czasie startu SUT).
Wgrywać z -B 1500: przy -B 32 zdarzył się błąd weryfikacji.
avr-gcc: toolchain Atmel Studio 7 (C:\Program Files (x86)\Atmel\Studio\7.0\toolchain\avr8\avr8-gnu-toolchain\bin), też nie w PATH.

## Pomoc przy pracy z Claude
- Środowisko Claude w chmurze nie ma dostępu do programatora; avrdude uruchamia autor lokalnie i wkleja wynik.
- Kompilacja po stronie Claude: make all (wymaga gcc-avr, avr-libc). HEX wydania: RelayDelay_Release_v<VERSION>.hex w katalogu głównym (make release).
