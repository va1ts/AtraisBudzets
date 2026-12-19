# AtraisBudzets

Personīgo finanšu uzskaites lietotne ar grafisko saskarni, kas ļauj ātri pievienot izdevumus un redzēt, cik naudas vēl atlicis.

Kursa projekts: C++ objektorientētā programmēšana, RTU.

> **Statuss:** izstrādē. Darbojas pamata lietotne: darījumu pievienošana caur grafisko saskarni, atlikuma aprēķins, saglabāšana failā un ielāde pēc restartēšanas.

## Funkcijas

- ienākumu un izdevumu pievienošana (summa, datums, kategorija, apraksts);
- atlikuma aprēķins un darījumu saraksts;
- datu saglabāšana teksta failā un ielāde pēc programmmas restartēšanas;
- ievades pārbaude: nepareiza ievade parāda brīdinājumu, programma turpina darboties;
- bojāta faila rindas tiek izlaistas, nevis apturē programmu.

## Tehnoloģijas

- C++17
- Qt 6 (Widgets)
- Make (galvenā būvēšanas sistēma), CMake konfigurācija kā alternatīva
- MSYS2 (UCRT64) kompilators GCC

## Būvēšana un palaišana

Nepieciešams uzstādīts MSYS2 UCRT64 ar GCC, Qt 6 un `mingw32-make` (`C:\msys64\ucrt64\bin` jābūt PATH).
Komandas jāpalaiž **projekta saknes mapē**, jo dati tiek saglabāti relatīvi uz `data/`.

| Komanda | Ko dara |
|---|---|
| `mingw32-make` | sakompilē lietotni (`out/AtraisBudzets.exe`) |
| `mingw32-make run` | sakompilē un palaiž lietotni |
| `mingw32-make test` | sakompilē un palaiž vienībtestus |
| `mingw32-make clean` | izdzēš mapi `out/` |
| `mingw32-make rebuild` | `clean` un pēc tam būvē no jauna |
| `mingw32-make help` | parāda komandu sarakstu |

Alternatīva ar CMake:

```
cmake -B build
cmake --build build
.\build\AtraisBudzets.exe
```
## Arhitektūra

Klases: 

| Klase | Atbildība |
|---|---|
| `Transaction` | bāzes klase: viens darījums (id, summa, datums, kategorija, apraksts); pārveidošana uz rindu un no rindas |
| `Income` | mantotāja `Transaction`: ienākums, `getSignedAmount()` atgriež pozitīvu summu |
| `Expense` | mantotāja `Transaction`: izdevums, `getSignedAmount()` atgriež negatīvu summu |
| `Budget` | glabā darījumus (`vector<unique_ptr<Transaction>>`), aprēķina ienākumus, izdevumus un atlikumu |
| `FileManager` | nolasa un ieraksta teksta rindas failā |
| `MainWindow` | Qt galvenais logs: ievades lauki, pogas, saraksts, atlikums |

**Mantošana un polimorfisms.** `Income` un `Expense` manto `Transaction` un pārraksta
virtuālo metodi  `getSignedAmount()`. `Budget` glabā darījumus kā `unique_ptr<Transaction>`
un atlikumu aprēķina vienkārši summējot `getSignedAmount()`, nezinot konkrēto tipu.
Darījumu veido `Transaction::fromLine`, kas pēc faila rindas izvēlas `Income` vai `Expense`.

**Inkapsulācija.** Klašu lauki ir `private`, piekļuve caur `const` getteriem.

**Kļūdu apstrāde.** `try/catch` ievades pārbaudē (`MainWindow`) un fail rindu nolasīšanā (`Budget`);
nepareiza ievade programmu neaptur.

## Testi

Vienībtesti atrodas  `tests/test_main.cpp` (`mingw32-make test`), neizmanto Qt un pārbauda:
darījumu getterus, rindas nolasīšanu (arī kļūdainas rindas), budžeta aprēķinus,'
saglabāšanu un ielādi, kā arī `Income`/`Expense` polimorfismu.

## Projekta struktūra

| Mape / fails | Apraksts |
|---|---|
| `include/` | galvenes faili (`.h`) |
| `src/` | pirmkods (`.cpp`) |
| `ui/` | Qt saskarnes forma (`MainWindow.ui`) |
| `data/` | programmas dati (lietotāja dati netiek glabāti repozitorijā) |
| `tests/` | vienībtesti |
| `Makefile` | būvēšana, testi, tīrīšana |
| `CMakeLists.txt` | alternatīva būvēšanas konfigurācija |

## Izstrādes progress

- [x] Projekta struktūra un būvēšana (Makefile, CMake, Qt 6)
- [x] Darījumu klases ar mantošanu (`Transaction`, `Income`, `Expense`)
- [x] Budžeta loģika un datu saglabāšana failā
- [x] Grafiskā saskarne (ievades lauki, saraksts, atlikums)
- [x] Vienībtesti
- [ ] Pārskatāmāks darījumu attēlojums (tabula)
- [ ] Kategoriju loģika
- [ ] Koda kvalitātes pārbaude ar lintera rīku

## MI izmantošana

MI rīks CLaude tika izmantots kā mācību un konsultāciju palīgs:
- Qt 6, CMake un Makefile sākotnējai uzstādīšanai (Makefile pamatu sagatavoja Claude, autors pielāgoja, piem., atkarību izsekošana);
- Qt galvenā loga sākuma šablons;
- Git commit konvenciju un README struktūras ieteikumi.
- autora uzrakstīto klašu pārskatīšana: Claude norādīja un kļūdām, labojumus veica autors. 
- jēdzienu skaidrojumi ar piemēriem uz citām klasēm: iekapsulēšana, `const &`, darbs ar failiem, `try/catch`, mantošana, `virtual`/`override`, `unique_ptr`;
- vienībtestu struktūras paraugs.

Projekta pamatloģiku (klases, darbs ar datiem) autors raksta patstāvīgi.

## Iedvesma

README struktūras idejas: [awesome-readme](https://github.com/matiassingers/awesome-readme).