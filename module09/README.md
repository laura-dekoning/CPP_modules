# CPP Module 09 – STL

Drie programma's die elk een andere STL-container inzetten:

| Oefening | Programma | Container(s) |
|---|---|---|
| `ex00/` | `btc` | `std::map` |
| `ex01/` | `RPN` | `std::stack` met `std::list` |
| `ex02/` | `PmergeMe` | `std::vector` en `std::deque` |

Alles is geschreven in C++98 en compileert met `c++ -Wall -Wextra -Werror -std=c++98`.

---

## Containerkeuze

Het subject stelt één harde regel: **een container die in een oefening is gebruikt, mag in de volgende oefeningen niet meer gebruikt worden.** Ex02 heeft er bovendien twee nodig. De verdeling is daarom zo gekozen dat elke oefening de container krijgt die het best bij het probleem past.

### ex00 – `std::map<std::string, float>`

- De database koppelt een **datum** aan een **koers**: een key-value-paar, precies waar een map voor is.
- Een `std::map` is **altijd gesorteerd op key**. Datums in het formaat `YYYY-MM-DD` sorteren als string vanzelf chronologisch (`"2011-01-03" < "2011-01-09"`).
- Het subject vraagt om bij een onbekende datum de **dichtstbijzijnde lagere** datum te nemen. Met `lower_bound()` vind je in O(log n) de eerste datum ≥ de gezochte datum. Eén stap terug geeft de lagere datum.

### ex01 – `std::stack<long, std::list<long> >`

- Reverse Polish Notation is een klassiek **stack-algoritme**: getallen erop, bij een operator de bovenste twee eraf en het resultaat er weer op (LIFO).
- `std::stack` is geen echte container maar een **container adaptor**: een laag om een andere container die alleen `push`, `pop` en `top` doorlaat.
- Standaard gebruikt `std::stack` een **`std::deque`** als onderliggende container. Omdat `deque` in ex02 nodig is, wordt hier **expliciet `std::list`** als onderliggende container gekozen. Zo wordt `deque` in ex01 niet gebruikt.
- `std::list` voldoet prima: een stack werkt alleen aan het einde (`push_back`, `pop_back`, `back`), en dat is bij een list O(1).

### ex02 – `std::vector<int>` en `std::deque<int>`

- Het Ford-Johnson-algoritme voegt elementen in met **binary search**. Dat vraagt om **random access** (`container[i]`) om snel naar het midden te springen.
- Alleen `vector` en `deque` bieden random access. `list` niet, en `set`/`map` sorteren zichzelf (dan wordt het algoritme niet echt uitgevoerd) en `map` is al gebruikt.
- Beide hebben vrijwel dezelfde interface (`push_back`, `insert`, `[]`, iterators), maar een **verschillende geheugenindeling**:
  - `vector`: één aaneengesloten blok geheugen.
  - `deque`: meerdere vaste blokken met een indextabel.
- Daardoor is het tijdsverschil tussen de twee containers zichtbaar en zinvol om te vergelijken.

---

## ex00 – Bitcoin Exchange (`btc`)

Berekent de waarde van een hoeveelheid bitcoin op een bepaalde datum.

### Gebruik

```bash
cd ex00
make
./btc input.txt
```

`data.csv` (de meegeleverde database) moet in dezelfde map staan als waar het programma wordt gestart.

### Bestanden

| Bestand | Formaat | Voorbeeld |
|---|---|---|
| `data.csv` (database) | `date,exchange_rate` | `2011-01-03,0.3` |
| inputbestand | `date \| value` | `2011-01-03 \| 3` |

### Werking

1. **`loadDatabase()`** leest `data.csv` regel voor regel, splitst op de komma en zet elke datum met koers in de `std::map`. Een ontbrekende of ongeldige database (verkeerde header, kapotte regel, ongeldige datum, negatieve koers) is fataal: het programma stopt met een foutmelding.
2. **`processInput()`** leest het inputbestand regel voor regel en controleert per regel:
   - bevat de regel het scheidingsteken `" | "`?
   - is de datum geldig?
   - is de value een getal (geen rommel erachter, geen `nan`)?
   - ligt de value tussen 0 en 1000?
3. **`getRate()`** zoekt de koers op met `std::map::lower_bound()`:
   - exacte datum gevonden → die koers;
   - datum bestaat niet → één stap terug naar de dichtstbijzijnde **lagere** datum;
   - datum ligt vóór de eerste datum in de database → fout.
4. De uitkomst `value × koers` wordt geprint op stdout. Een foute regel geeft een foutmelding op stderr, waarna de volgende regel wordt verwerkt.

### Datumvalidatie (`isValidDate()`)

- Precies 10 tekens, `-` op positie 4 en 7, verder alleen cijfers.
- Maand 1–12, dag minimaal 1 en maximaal het aantal dagen van die maand.
- Schrikkeljaren: februari heeft 29 dagen als het jaar deelbaar is door 4 en niet door 100, of deelbaar is door 400.

### Foutmeldingen

| Situatie | Melding |
|---|---|
| Geen argument / bestand niet te openen | `Error: could not open file.` |
| Verkeerd formaat of ongeldige datum | `Error: bad input => <regel>` |
| Negatieve value | `Error: not a positive number.` |
| Value groter dan 1000 | `Error: too large a number.` |
| Datum vóór de eerste datum in de database | `Error: bad input => <regel>` |

### Voorbeeld

```
$> ./btc input.txt
2011-01-03 => 3 = 0.9
2011-01-03 => 1.2 = 0.36
Error: not a positive number.
Error: bad input => 2001-42-42
Error: too large a number.
```

---

## ex01 – Reverse Polish Notation (`RPN`)

Rekent een expressie in omgekeerde Poolse notatie uit. In RPN staat de operator **na** de getallen: `3 4 +` betekent `3 + 4`. Haakjes zijn niet nodig.

### Gebruik

```bash
cd ex01
make
./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
42
```

### Werking

De expressie wordt met `std::istringstream` in tokens gesplitst (op spaties). Per token:

| Token | Actie |
|---|---|
| Eén cijfer `0`–`9` | Push op de stack |
| `+` `-` `*` `/` | Pop twee waarden, reken uit, push het resultaat |
| Iets anders | Fout |

Bij een operator wordt eerst de **rechter** operand (`b`) gepopt en daarna de **linker** (`a`), zodat `9 8 -` correct `9 - 8 = 1` geeft.

Na de laatste token moet er **precies één** waarde op de stack staan: het resultaat.

### Voorbeeld stap voor stap: `7 7 * 7 -`

| Token | Stack (onder → boven) |
|---|---|
| `7` | 7 |
| `7` | 7 7 |
| `*` | 49 |
| `7` | 49 7 |
| `-` | **42** |

### Fouten

Alle fouten geven `Error` op stderr (via de exception `RPN::InvalidExpression`):

- token van meer dan één teken (`12`, `4+`, `-1`, `1.5`);
- ongeldig teken (`(`, `a`, `%`);
- operator met minder dan twee waarden op de stack;
- deling door nul;
- aan het einde niet precies één waarde over (lege expressie, of te weinig operators);
- verkeerd aantal argumenten.

Tussenresultaten en het eindresultaat mogen groter zijn dan 9; daarom wordt met `long` gerekend.

### Testen

```bash
./test.sh
```

Draait 33 testgevallen en toont per test de verwachte uitkomst en de berekening. Er wordt ook gecontroleerd dat resultaten op stdout en fouten op stderr staan.

---

## ex02 – PmergeMe (`PmergeMe`)

Sorteert een rij positieve integers met het **Ford-Johnson-algoritme** (merge-insertion sort), één keer met `std::vector` en één keer met `std::deque`, en meet hoe lang elk duurt.

### Gebruik

```bash
cd ex02
make
./PmergeMe 3 5 9 7 4
./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "`
```

### Output

```
Before: 3 5 9 7 4
After:  3 4 5 7 9
Time to process a range of 5 elements with std::vector : ... us
Time to process a range of 5 elements with std::deque  : ... us
```

De gemeten tijd omvat zowel het inlezen van de getallen in de container als het sorteren.

### Input

- Alleen strikt positieve gehele getallen (`1` t/m `INT_MAX`) worden geaccepteerd.
- `Error` op stderr bij: geen argumenten, `0`, negatieve getallen, `+3`, `1.5`, `abc`, of een getal groter dan `INT_MAX`.
- Alle argumenten worden eerst gecontroleerd, pas daarna wordt er iets geprint.
- **Duplicaten zijn toegestaan.** Het algoritme kan ermee omgaan (zie "Indexen" hieronder).

---

### Het algoritme in het kort

Ford-Johnson probeert met **zo min mogelijk vergelijkingen** te sorteren.

1. **Paren maken:** neem steeds twee buren en vergelijk ze. De grootste is `a`, de kleinste `b`. Bij een oneven aantal blijft er één over (de *straggler*).
2. **Recursie:** sorteer alle `a`'s met **hetzelfde algoritme**. Zo ontstaat de gesorteerde **main chain** `a1 < a2 < a3 < ...`.
3. **`b1` vooraan:** `b1 < a1` en `a1` is het kleinste in de chain, dus `b1` gaat zonder vergelijking vooraan.
4. **Overige `b`'s invoegen** met binary search, in **Jacobsthal-volgorde**: `b3, b2, b5, b4, b11, b10, ..., b6, b21, ...`
5. **Begrensd zoeken:** omdat `b_i < a_i`, wordt `b_i` alleen gezocht in het deel van de chain **vóór `a_i`**.
6. De straggler wordt als laatste "b zonder a" meegenomen en zoekt in de hele chain.

**Waarom de Jacobsthal-volgorde?** Binary search is het efficiëntst als het zoekgebied `2^k − 1` groot is (1, 3, 7, 15, ...): dan zijn precies `k` vergelijkingen genoeg. De volgorde zorgt dat elk zoekgebied binnen zo'n grootte valt. In gewone volgorde (b2, b3, b4, ...) is het gebied vaak net één te groot en kost elke invoeging een extra vergelijking.

---

### Indexen in plaats van waarden

Het lastigste van Ford-Johnson: **na de recursie is de volgorde van de `a`'s veranderd**, maar je moet nog weten welke `b` bij welke `a` hoorde.

De oplossing: het algoritme sorteert **niet de getallen zelf, maar hun indexen** ("nummertjes"):

```
index:   #0  #1  #2  #3
waarde:   7   3   9   1
```

- Er wordt **geschoven met nummertjes** (`size_t`).
- Er wordt **vergeleken op waarde**: `values[nummer]`.
- Elk nummertje is **uniek**, ook als twee waarden gelijk zijn. Daardoor werkt `partnerOf` ook met duplicaten.
- Het type blijft op elk recursieniveau `std::vector<size_t>`. Met `std::pair` zou het type per niveau groeien (paren van paren van paren), wat recursie onmogelijk maakt.

Helemaal aan het einde zet `sortVector` de gesorteerde nummertjes weer om naar getallen.

---

### De functies

| Functie | Wat het doet |
|---|---|
| `parseNumber` | Controleert één argument en zet het om naar `int` |
| `sortVector` | Ingang: maakt de nummertjes `[0..n-1]`, laat ze sorteren, zet ze terug om naar getallen |
| `_vecMergeInsert` | Het recursieve algoritme (paren, recursie, invoegen) |
| `_vecInsertionOrder` | Bepaalt de Jacobsthal-volgorde: welke `b` als volgende wordt ingevoegd |
| `_vecBinarySearch` | Binary search in `[0, end)`, geeft de invoegpositie terug |
| `_less` | Vergelijkt twee waarden en telt het aantal vergelijkingen |

De `deque`-versie heeft dezelfde functies met `_deq` in plaats van `_vec`.

**Belangrijke variabelen in `_vecMergeInsert`:**

| Variabele | Betekenis |
|---|---|
| `values` | De originele getallen (verandert nooit) |
| `idx` | De nummertjes die op dit niveau gesorteerd moeten worden |
| `bigs` | De nummertjes van de grootste uit elk paar (`a`'s) |
| `partnerOf[a]` | Het nummertje van de kleine partner (`b`) van `a` |
| `sortedBigs` | De `a`'s, gesorteerd door de recursie |
| `pend` | De `b`'s in de volgorde `b1, b2, b3, ...` (+ straggler) |
| `chain` | De main chain waarin alles wordt ingevoegd |
| `posA[i]` | De huidige positie van `a_i` in de chain (schuift op bij elke invoeging) |

---

### Voorbeeld stap voor stap: `7 3 9 1 8 2 6 5`

```
index:   #0  #1  #2  #3  #4  #5  #6  #7
waarde:   7   3   9   1   8   2   6   5
```

#### Niveau 1 – paren maken

```cpp
for (size_t i = 0; i < pairCount; i++)
{
	size_t	x = idx[2 * i];
	size_t	y = idx[2 * i + 1];

	if (_less(values[y], values[x]))   // vergelijk de WAARDEN
	{
		bigs.push_back(x);
		partnerOf[x] = y;
	}
	else
	{
		bigs.push_back(y);
		partnerOf[y] = x;
	}
}
```

| Paar | Vergelijking | Groot (`a`) | `partnerOf` |
|---|---|---|---|
| #0, #1 | 3 < 7 → ja | #0 (7) | `partnerOf[#0] = #1` |
| #2, #3 | 1 < 9 → ja | #2 (9) | `partnerOf[#2] = #3` |
| #4, #5 | 2 < 8 → ja | #4 (8) | `partnerOf[#4] = #5` |
| #6, #7 | 5 < 6 → ja | #6 (6) | `partnerOf[#6] = #7` |

`bigs = [#0, #2, #4, #6]` — **4 vergelijkingen**.

#### Niveau 1 – recursie

```cpp
std::vector<size_t>	sortedBigs = _vecMergeInsert(values, bigs);
```

Dezelfde functie wordt aangeroepen met alleen `[#0, #2, #4, #6]` (waarden 7, 9, 8, 6).

> **Niveau 2 – paren maken** (zelfde `for`-loop)
>
> | Paar | Vergelijking | Groot | `partnerOf` |
> |---|---|---|---|
> | #0, #2 | 9 < 7 → nee | #2 (9) | `partnerOf[#2] = #0` |
> | #4, #6 | 6 < 8 → ja | #4 (8) | `partnerOf[#4] = #6` |
>
> `bigs = [#2, #4]` — **2 vergelijkingen** (totaal 6). Recursie ↓
>
> > **Niveau 3** — paar (#2, #4): 8 < 9 → ja, #2 groot, `partnerOf[#2] = #4` — **1 vergelijking** (totaal 7).
> > Recursie op `[#2]`:
> >
> > ```cpp
> > if (n == 1)
> > 	return std::vector<size_t>(1, idx[0]);   // base case: recursie stopt
> > ```
> >
> > Terug op niveau 3: `b1 = partnerOf[#2] = #4` gaat vooraan → `[#4, #2]` (8, 9). Geen vergelijking.
>
> **Terug op niveau 2.** `sortedBigs = [#4, #2]`. Partners opzoeken:
>
> ```cpp
> for (size_t i = 0; i < pairCount; i++)
> 	pend.push_back(partnerOf[sortedBigs[i]]);
> ```
>
> `pend = [#6, #0]` → `b1 = #6` (6), `b2 = #0` (7).
>
> ```cpp
> chain.push_back(pend[0]);                                           // b1 vooraan
> chain.insert(chain.end(), sortedBigs.begin(), sortedBigs.end());    // a1, a2
> for (size_t i = 0; i < pairCount; i++)
> 	posA[i] = i + 1;
> ```
>
> `chain = [#6, #4, #2]` (6, 8, 9), `posA = [1, 2]`.
>
> `b2 = #0` (7) invoegen, zoeken vóór `a2` (positie 2), dus in `[6, 8]`:
> 7 < 8? ja → 7 < 6? nee → positie 1 — **2 vergelijkingen** (totaal 9).
>
> `chain = [#6, #0, #4, #2]` (6, 7, 8, 9) → terug naar niveau 1.

#### Niveau 1 – partners opzoeken

`sortedBigs = [#6, #0, #4, #2]` (6, 7, 8, 9). Via `partnerOf` van niveau 1:

| | a | b = `partnerOf[a]` |
|---|---|---|
| 1 | #6 (6) | #7 (5) |
| 2 | #0 (7) | #1 (3) |
| 3 | #4 (8) | #5 (2) |
| 4 | #2 (9) | #3 (1) |

Opzoeken kost **geen** vergelijking.

#### Niveau 1 – chain beginnen

```
chain = [b1, a1, a2, a3, a4] = [#7, #6, #0, #4, #2]   →   5 6 7 8 9
posA  = [1, 2, 3, 4]
```

#### Niveau 1 – Jacobsthal-volgorde bepalen

```cpp
std::vector<size_t>	order = _vecInsertionOrder(pend.size());
```

Voor 4 `b`'s: **`b3, b2, b4`** (als indexen in `pend`: `[2, 1, 3]`).

#### Niveau 1 – invoegen met begrensd zoeken

```cpp
size_t	k = order[o];
size_t	end = (k < pairCount) ? posA[k] : chain.size();      // alleen vóór a_k zoeken
size_t	pos = _vecBinarySearch(values, chain, end, pend[k]);

chain.insert(chain.begin() + pos, pend[k]);
for (size_t j = 0; j < pairCount; j++)
	if (posA[j] >= pos)
		++posA[j];                                           // a's erachter schuiven op
```

| Invoegen | `end` (positie van zijn `a`) | Zoekgebied | Vergelijkingen | Positie | Chain daarna | `posA` daarna |
|---|---|---|---|---|---|---|
| `b3` = #5 (2) | `posA[2]` = 3 | 5 6 7 | 2 < 6 ja, 2 < 5 ja → **2** | 0 | 2 5 6 7 8 9 | [2, 3, 4, 5] |
| `b2` = #1 (3) | `posA[1]` = 3 | 2 5 6 | 3 < 5 ja, 3 < 2 nee → **2** | 1 | 2 3 5 6 7 8 9 | [3, 4, 5, 6] |
| `b4` = #3 (1) | `posA[3]` = 6 | 2 3 5 6 7 8 | 1 < 6, 1 < 3, 1 < 2 → **3** | 0 | 1 2 3 5 6 7 8 9 | [4, 5, 6, 7] |

Let op: de zoekgebieden zijn 3, 3 en 6 groot — allemaal binnen `2^k − 1` (3 en 7). Dat is precies wat de Jacobsthal-volgorde garandeert.

#### Terug naar getallen

```cpp
for (size_t i = 0; i < sorted.size(); i++)
	result.push_back(vec[sorted[i]]);
```

`[#3, #5, #1, #7, #6, #0, #4, #2]` → **`1 2 3 5 6 7 8 9`**

#### Totaal

| Stap | Vergelijkingen |
|---|---|
| Niveau 1 paren | 4 |
| Niveau 2 paren | 2 |
| Niveau 3 paar | 1 |
| Niveau 2 invoegen | 2 |
| Niveau 1 invoegen | 2 + 2 + 3 = 7 |
| **Totaal** | **16** |

16 is precies het theoretische minimum voor 8 elementen bij Ford-Johnson.

---

### Bewijs dat het echt Ford-Johnson is

Elke vergelijking loopt via `_less()`, die een teller ophoogt. Getest tegen het bekende maximum van Ford-Johnson, `F(n) = Σ ⌈log₂(3k/4)⌉` voor k = 1..n:

| n | Max. vergelijkingen (alle permutaties) | F(n) |
|---|---|---|
| 5 | 7 | 7 |
| 8 | 16 | 16 |
| 9 | 19 | 19 |
| 21 | 66 | 66 |
| 3000 | ≤ 30546 | 30546 |

Voor n ≤ 9 zijn **alle** mogelijke volgordes getest; het slechtste geval komt exact uit op F(n).

---

### Spiekbrief voor de evaluatie

**"Waarom recursie?"**
Stap 2 van Ford-Johnson is: sorteer de grote elementen met hetzelfde algoritme. Elke aanroep halveert de input (3000 → 1500 → 750 → ... → 1), tot er één element over is (base case).

**"Waarom sorteer je indexen en geen waarden?"**
Na de recursie is de volgorde van de `a`'s veranderd. Met unieke nummertjes kan ik via `partnerOf` de partner terugvinden, ook bij duplicaten. En het type blijft op elk niveau `std::vector<size_t>`.

**"Waarom zoek je alleen vóór `a_i`?"**
Omdat `b_i < a_i`. Alles vanaf `a_i` is groter dan `b_i`, dus daar hoeft niet gezocht te worden. Dat bespaart vergelijkingen.

**"Wat doet `posA`?"**
Het houdt bij waar elke `a` op dit moment in de chain staat. Na elke invoeging schuiven de `a`'s die erachter staan één plek op.

**"Waarom die Jacobsthal-volgorde?"**
Binary search is het zuinigst bij zoekgebieden van 1, 3, 7, 15, ... elementen. De volgorde `b3, b2, b5, b4, b11..b6, ...` zorgt dat elk zoekgebied binnen zo'n grootte valt.

**"Hoe weet je dat het klopt?"**
Elke vergelijking wordt geteld via `_less()`. Het aantal komt overeen met het theoretische minimum F(n).

**"Waarom twee aparte implementaties?"**
Het subject raadt dat sterk aan, en zo is het verschil tussen de containers direct zichtbaar in de code.

**"Waarom is `vector` sneller dan `deque`?"**
`vector` staat in één aaneengesloten blok geheugen, wat de CPU-cache goed benut. `deque` bestaat uit losse blokken met een indextabel, dus elke `[i]` kost een extra stap.

---

## Algemene opbouw

- Elke klasse volgt de **Orthodox Canonical Form** (default constructor, copy constructor, copy assignment operator, destructor).
- Geen implementaties in headers; elke header heeft include guards.
- Elke Makefile heeft de regels `$(NAME)`, `all`, `clean`, `fclean` en `re`, en relinkt niet.