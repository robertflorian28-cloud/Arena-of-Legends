# Arena of Legends

Joc de duel pe ture în terminal, scris în **C++**, pentru doi jucători la același calculator. Fiecare jucător alege unul dintre 12 personaje și decide când să atace și când să recupereze stamina.

## Compilare și rulare

Ai nevoie de un compilator cu suport pentru C++17. Jocul folosește biblioteca standard C++.

**Windows (PowerShell cu GCC)**

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic rpg.cpp -o arena.exe
.\arena.exe
```

**Linux sau macOS cu `g++` disponibil**

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic rpg.cpp -o arena
./arena
```

## Cum se joacă

1. Pentru fiecare jucător, alege o clasă și introdu ID-ul unui personaj din lista afișată. Folosește două ID-uri diferite.
2. Introdu numele celor doi jucători. Numele pot conține spații.
3. La fiecare tură, alege una dintre acțiunile de mai jos.

| Tastă | Acțiune | Efect |
| --- | --- | --- |
| `1` | Atacă | Consumă 25 stamina și aplică atacul personajului. Dacă stamina este insuficientă, alegi din nou. |
| `2` | Așteaptă | Încheie tura și recuperează 40 stamina, până la maximum 100. |

Ambii jucători încep cu 100 stamina. Atacurile au 20% șansă să provoace o lovitură critică, care dublează daunele înainte de aplicarea armurii. Terminalul afișează viața, stamina și daunele efective. Duelul se încheie când un personaj ajunge la 0 HP sau la egalitate dacă ambele personaje sunt în viață după 100 de runde. La final sunt afișate victoriile și înfrângerile fiecărui jucător din sesiunea curentă.

### Clase de personaje

| Clasă | Mecanică |
| --- | --- |
| **Războinic** | Primește un bonus la atac, iar armura reduce daunele primite. |
| **Mag** | Consumă 10 puncte de mană pentru un bonus de atac. Cu mai puțin de 10 puncte rămâne la atacul de bază. |
| **Arcaș** | Consumă o săgeată pentru un bonus de atac. Când termină săgețile, folosește atacul de bază. |

### Exemplu din terminal

```text
========== RUNDA 1 ==========
NINJA [##########] 100% (100/100 HP)
Ana Maria | Stamina: 100/100
1) Ataca (25 stamina)
2) Asteapta (+40 stamina)
Alegere: 2
Ana Maria asteapta | Stamina: 100/100
```

## Structura codului

Codul jocului se află în [`rpg.cpp`](rpg.cpp).

- **`Personaj`** este clasa abstractă de bază. `Razboinic`, `Mag` și `Arcas` suprascriu metode virtuale pentru a-și defini comportamentul în luptă.
- **`Duel`** coordonează turele, gestionează stamina fiecărui jucător și actualizează rezultatul. Apelează atacul și apărarea prin interfața `Personaj`, astfel încât implementarea apelată depinde de tipul concret al personajului.
- **`Arena`** deține personajele într-un `std::vector<std::unique_ptr<Personaj>>`, care le gestionează durata de viață.
- **`Player`** conține un obiect `Statistici` și îl actualizează la finalul duelului. Este exemplul de compoziție din proiect.
