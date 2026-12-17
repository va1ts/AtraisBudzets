# AtraisBudzets

Personīgo finanšu uzskaites lietotne ar grafisko saskarni, kas ļauj ātri pievienot izdevumus un redzēt, cik naudas vēl atlicis.

> **Statuss:** izstrādē. Pamata loģika (darījumi, budžets, saglabāšana failā) ir uzrakstīta, tiek veidota grafiskā saskarne.

## Tehnoloģijas

- C++17
- Qt 6 (Widgets)
- CMake
- MSYS2 (UCRT64) kompilators GCC

## Būvēšana un palaišana

Nepieciešams uzstādīts Qt 6, CMake, Ninja un GCC (piemēram, caur MSYS2 UCRT64).

```
cmake -B build
cmake --build build
```

Pēc tam palaid izveidoto programmu mapē `build`.

```
.\build\AtraisBudzets.exe
```

```
mingw32-make run
mingw32-make test
```

## Izstrādes progress

- [x] Projekta struktūra un būvēšanas konfigurācija (CMake, Qt 6)
- [x] Darījumu loģika (ienākuma vai izdevuma ieraksts)
- [x] Budžeta loģika (ienākumu, izdevumu un atlikuma aprēķins)
- [x] Datu saglabāšana un ielāde (teksta fails ar bojātu rindu apstrādi)
- [x] Qt galvenais logs (tukšs logs atveras)
- [] Grafiskā saskarne (ievades lauki, pogas, atlikuma attēlojums)
- [] Kategoriju loģika
- [] Testēšana

## Projekta struktūra

| Mape / fails | Apraksts |
|---|---|
| `include/` | Galvenes faili (`.h`) |
| `src/` | Pirmkods (`.cpp`) |
| `ui/` | Qt saskarnes forma (`MainWindow.ui`) |
| `data/` | Programmas dati (lietotāja dati netiek glabāti repozitorijā) |
| `tests/` | Testi |
| `CMakeLists.txt` | Būvēšanas konfigurācija |

## MI izmantošana

MI rīks CLaude tika izmantots kā mācību un konsultāciju palīgs:
- Qt 6 un CMake sākotnējai uzstādīšanai (kompilatora izvēle, `CMakeLists.txt` pamats, Qt loga šablons);
- Makefile uzstādīšana.
- Git commit konvenciju un README struktūras ieteikumi.
- autora uzrakstīto klašu pārskatīšana: Claude norādīja un kļūdām, labojumus veica autors. 
- jēdzienu skaidrojumi ar piemēriem uz citām klasēm: iekapsulēšana, atsauces (`const &`), darbs ar failiem, `try/catch`;

Projekta pamatloģiku (klases, darbs ar datiem) autors raksta patstāvīgi.

## Iedvesma

README struktūras idejas: [awesome-readme](https://github.com/matiassingers/awesome-readme).