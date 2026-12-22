# Pendulum game
Autor: Jan Macugowski
Laboratorium informatyki 2026/27

Gra 2D w C++ i SFML 3.1 – projekt zaliczeniowy z informatyki (2026/27).

## Cel gry

Gracz steruje wózkiem tak, aby odwrócone wahadło się nie przewróciło, i końcem wahadła zbiera pojawiające się punkty. Gra kończy się, gdy wahadło upadnie. Wynik (punkty i czas) można zapisać do pliku `wyniki.txt`.

## Sterowanie

| Klawisz | Działanie |
|---|---|
| ← / → | jazda wózkiem |
| R | restart (w trakcie gry i po przegranej) |
| Esc | powrót do menu (z gry, z ekranu wyników i po przegranej) |
| ↑ / ↓, Enter | wybór opcji w menu |
| T / N | po przegranej: zapis wyniku i powrót do menu / powrót do menu bez zapisu |

## Uruchomienie (Windows)

1. Umieść folder projektu obok folderów `mingw64` i `SFML-3.1.0`:
2. Uruchom `run.bat`, który skompiluje program do `sfml-app.exe`.
3. Uruchom `sfml-app.exe` z folderu projektu. Obok niego muszą leżeć plik `arial.ttf` oraz pliki `.dll` z `SFML-3.1.0/bin` i `mingw64/bin`.

## Budowa programu

- `Game` – okno, pętla gry i stany (menu, gra, wyniki, przegrana)
- `Cart` – ruch wózka
- `Pendulum` – fizyka wahadła
- `Collectible` – punkty do zebrania
- `Hud` – wynik i czas w trakcie gry
- `MenuScreen`, `ScreenScores`, `GameOverScreen` – pozostałe ekrany
- `config.h` – wspólne stałe
- `ScoreManager` – zapis i odczyt wyników z pliku
- `Collision` – wykrywanie kolizji (koniec wahadła z punktem)
- `TimeFormat` – formatowanie czasu
- `tests/` – testy jednostkowe (doctest), uruchamiane przez `run_tests.bat`
