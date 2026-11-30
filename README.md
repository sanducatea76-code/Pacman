# Pacman

Proiectul este o implementare C++ a jocului Pacman, rulată într-o fereastră
grafică Windows. Jucătorul colectează punctele din labirint și evită trei
fantome cu strategii de mișcare diferite.

## Reguli și comenzi

- Deplasează Pacman cu **W/A/S/D** sau cu tastele săgeată.
- Colectează toate punctele pentru a câștiga.
- O coliziune cu o fantomă încheie jocul.
- Apasă **R** pentru a reîncepe și **Esc** pentru a închide fereastra.

## Dependențe

- Windows 10 sau mai nou; interfața grafică folosește Win32 și GDI, incluse în
  Windows.
- CMake 3.10 sau mai nou.
- Compilator C++17 compatibil cu MinGW-w64/MSYS2 UCRT64 sau cu MSVC.
- Nu sunt necesare biblioteci externe pentru aplicație sau teste.
- Doxygen este opțional și se folosește numai pentru generarea documentației
  HTML din comentariile sursă.

## Construire și rulare

Din PowerShell, în directorul proiectului:

```powershell
cmake -S . -B build
cmake --build build
.\Pacman.exe
```

Executabilul `Pacman.exe` este plasat în directorul proiectului și pornește
jocul într-o fereastră separată.

## Teste

Testele pentru clasele de date (`Position`, `Pacman`, `Map` și clasele `Ghost`)
se construiesc împreună cu proiectul și se execută prin CTest:

```powershell
ctest --test-dir build --output-on-failure
```

Pentru a construi fără ținta de teste, configurează cu
`-DBUILD_TESTING=OFF`.

## Documentație API

Antetele publice sunt documentate cu comentarii Doxygen. Dacă Doxygen este
instalat, generează documentația HTML astfel:

```powershell
doxygen Doxyfile
```

Documentația generată apare în `docs/index.html`. Folderul `docs/` este și
sursa configurată pentru GitHub Pages pe ramura `lab06`.
