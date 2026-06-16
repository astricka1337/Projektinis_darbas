# Bibliotekos knygų apskaitos sistema

## Projekto tikslas

Šio projekto tikslas – sukurti C++ konsolinę programą, kuri taikytų struktūrinio programavimo principus: kintamuosius, sąlygos sakinius, ciklus, funkcijas, struktūrą (`struct`), duomenų kolekcijas (`vector`) ir darbą su tekstiniais failais.

## Pasirinktos temos aprašymas

Pasirinkta tema – **bibliotekos knygų apskaita**. Programa leidžia bibliotekai (ar privačiam knygų rinkiniui) tvarkyti knygų sąrašą: pridėti naujas knygas, jas redaguoti, šalinti, ieškoti pagal autorių ir rikiuoti pagal leidimo metus. Visi duomenys saugomi tekstiniame faile, todėl jie nepradingsta uždarius programą.

## Programos funkcionalumo aprašymas

Programa veikia per meniu principu sukurtą konsolinę sąsają. Paleidus programą, vartotojui rodomas meniu su šiomis galimybėmis:

| Nr. | Veiksmas | CRUD operacija |
| --- | --- | --- |
| 1 | Rodyti visas knygas | Read (visi įrašai) |
| 2 | Rodyti vieną knygą pagal ID | Read (vienas įrašas) |
| 3 | Pridėti naują knygą | Create |
| 4 | Redaguoti knygą | Update |
| 5 | Ištrinti knygą | Delete |
| 6 | Paieška pagal autorių | Papildoma funkcija |
| 7 | Rikiuoti knygas pagal leidimo metus | Papildoma funkcija |
| 0 | Išsaugoti duomenis ir baigti darbą | — |

Kiekviena knyga aprašoma struktūra `Knyga`, turinčia laukus: `id`, `pavadinimas`, `autorius`, `metai`, `kiekis`. Visos knygos programos veikimo metu laikomos `vector<Knyga>` kolekcijoje, o pasirinkus meniu punktą „0“, visas sąrašas perrašomas atgal į duomenų failą.

## Naudojamų failų aprašymas

- **`main.cpp`** – visas programos kodas (vienas failas, kad būtų paprasta skaityti ir paaiškinti).
- **`knygos.txt`** – pradinis ir nuolat naudojamas duomenų failas. Kiekviena eilutė atitinka vieną knygą, laukai atskirti kabliataškiu `;` tokia tvarka: `id;pavadinimas;autorius;metai;kiekis`. Failą programa nuskaito paleidimo metu ir perrašo, kai vartotojas pasirenka meniu punktą „0“.
- **`README.md`** – šis failas su projekto aprašymu.

## Programos paleidimo instrukcija

1. Įsitikinkite, kad turite C++ kompiliatorių (pvz., `g++`).
2. Atsisiųskite `main.cpp` ir `knygos.txt` į tą pačią aplanką.
3. Sukompiliuokite programą terminale:

   ```
   g++ -o biblioteka main.cpp
   ```

4. Paleiskite sukompiliuotą programą:

   - Linux / macOS: `./biblioteka`
   - Windows: `biblioteka.exe`

5. Programa automatiškai nuskaitys duomenis iš `knygos.txt`. Naudokitės meniu pasirinkdami norimą veiksmą skaičiumi. Baigus darbą, pasirinkite „0“ – tada visi pakeitimai bus išsaugoti faile.

## Papildomų funkcijų aprašymas

- **Paieška pagal autorių (6 punktas).** Vartotojas įveda autoriaus vardą (arba jo dalį), o programa parodo visas knygas, kurių autoriaus laukas atitinka įvestą tekstą.
- **Rikiavimas pagal leidimo metus (7 punktas).** Programa surikiuoja visą knygų sąrašą nuo seniausios iki naujausios pagal leidimo metus, naudodama paprastą rikiavimo algoritmą (du įdėti `for` ciklai, elementų sukeitimas), ir parodo atnaujintą sąrašą.
