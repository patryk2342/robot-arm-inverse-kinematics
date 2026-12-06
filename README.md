# robot-arm-inverse-kinematics

Kinematyka odwrotna ramienia 2R (dwa człony, płaszczyzna XY) na ESP32.
Dla zadanego punktu (x, y) program liczy kąt barku i kąt łokcia w stopniach.

## Jak to działa

- `sprawdzanie_zasiengu` sprawdza, czy punkt mieści się w zasięgu ramienia: odległość od barku musi być
  między |L1 - L2| a L1 + L2 (z marginesem błędu).
- `wyznaczanie_x_y` liczy kąty z twierdzenia cosinusów. Zwraca `true` albo `false` (czy punkt jest osiągalny),
  a kąty oddaje przez referencje.
- Kąt barku jest liczony względem osi X. Kąt łokcia jest względny (ujemny).

## Konfiguracja

W kodzie ustawiasz stałe:

- `dlugosc_ramienia_1`, `dlugosc_ramienia_2` - długości członów (obecnie 5 i 5),
- `margines_bledu` - tolerancja przy sprawdzaniu zasięgu (obecnie 0.1).

## Użycie

```cpp
float bark, lokiec;
if (wyznaczanie_x_y(5, 5, margines_bledu, bark, lokiec)) {
  Serial.printf("kat w barku: %.2f  kat w lokciu: %.2f\n", bark, lokiec);
}
```

Dla punktu (5, 5) wynik to: bark 90.00, łokieć -90.00.

## Wymagania

- ESP32 i Arduino IDE,
- biblioteka ESP32Servo.

## Plan

- sterowanie serwami na podstawie wyliczonych kątów,
- oś Z.

## Ściągawka git

```
# Codziennie
git status                    # co się zmieniło od ostatniego zapisu
git add .                     # oznacza wszystkie zmiany do zapisania
git commit -m "opis zmiany"   # zapisuje wersję lokalnie
git push                      # wysyła zapisane wersje na GitHub

# Podgląd
git diff                      # pokazuje zmienione linie kodu
git log --oneline             # lista zapisanych wersji
git remote -v                 # adres repozytorium na GitHubie

# Cofanie
git restore plik.ino          # wraca do ostatniej zapisanej wersji pliku (kasuje niezapisane zmiany!)
git restore --staged plik.ino # cofa "git add"
git commit --amend -m "opis"  # poprawia opis ostatniej wersji (tylko przed pushem)
git revert KOD_WERSJI         # tworzy nową wersję, która cofa wskazaną

# Pobieranie
git clone ADRES               # pobiera repozytorium na nowy komputer
git pull                      # ściąga zmiany z GitHuba

# Gałęzie
git switch -c nazwa           # tworzy gałąź i przełącza się na nią
git switch main               # wraca na główną gałąź
git branch                    # lista gałęzi
```
