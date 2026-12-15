# AtraisBudzets

Personīgo finanšu uzskaites lietotne ar grafisko saskarni, kas ļauj ātri pievienot izdevumus un redzēt, cik naudas vēl atlicis.

> **Statuss:** izstrādē. Projekta pamats un Qt logs ir izveidoti, funkcionalitāte tiek pievienota pakāpeniski.

## Tehnoloģijas

- C++17
- Qt 6 (Widgets)
- CMake
- MSYS2 (UCRT64) kompilators GCC

## Būvēšana un palaišana

Nepieciešams uzstādīts Qt 6, CMake, Ninja un GCC (piemēram, caur MSYS2 UCRT64).

```
cmake -B build
cmake -- build build
```

Pēc tam palaid izveidoto programmu mapē `build`.

## Projekta struktūra

| Mape / fails | Apraksts |
|---|---|
| `include/` | Galvenes faili (`.h`) |
| `src/` | Pirmkods (`.cpp`) |
| `ui/` | Qt saskarnes forma (`MainWindow.ui`) |
| `data/` | Programmas dati |
| `tests/` | Testi |
| `CMakeLists.txt` | Būvēšanas konfigurācija |

## MI izmantošana

MI rīks CLaude tika izmantots kā mācību un konsultāciju palīgs:
- Qt 6 un CMake sākotnējai uzstādīšanai (kompilatora izvēle, `CMakeLists.txt` pamats, Qt loga šablons);
- README struktūras ieteikumiem.

Projekta pamatloģiku (klases, darbs ar datiem) autors raksta patstāvīgi.

## Iedvesma

README struktūras idejas: [awesome-readme](https://github.com/matiassingers/awesome-readme).