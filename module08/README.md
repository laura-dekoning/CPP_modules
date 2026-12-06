# CPP Module 08: Templated containers, iterators, algorithms

Deze module gaat over de **STL** (Standard Template Library): containers, iterators en algoritmes, en hoe die drie samenwerken.

> **Containers** bewaren de data. **Iterators** zijn de brug ernaartoe. **Algoritmes** werken via die brug, zonder te weten welke container erachter zit.

| oefening | wat je leert |
|---|---|
| **ex00: easyfind** | iterators **gebruiken**: `std::find` geeft een iterator terug, `end()` betekent "niet gevonden" |
| **ex01: Span** | **algoritmes** gebruiken (`sort`, `min_element`, `adjacent_difference`) en een **range van iterators** accepteren |
| **ex02: MutantStack** | iterators **beschikbaar maken** voor een container die ze niet heeft (`std::stack`) |

---

## Compileren en draaien

Elke oefening heeft een eigen Makefile en compileert met:

```
c++ -Wall -Wextra -Werror -std=c++98
```

```bash
cd ex00 && make && ./easyfind
cd ex01 && make && ./span
cd ex02 && make && ./mutantstack
```

Regels: `make`, `make clean`, `make fclean` en `make re`.

**Waarom `-std=c++98`?** Het subject verbiedt C++11 en later. Met deze vlag vangt de compiler dat zelf af: `auto`, `nullptr`, `std::to_string`, `std::minmax_element`, `cbegin()`, `{1, 2, 3}`-initialisatie en `>>` tussen twee template-haken geven dan een fout.

---

## Achtergrond

### Wat is een container?

Een **container** is een object dat een verzameling andere objecten bewaart, de C++-versie van "een lijstje met dingen". In C had je alleen een array met een vaste grootte. STL-containers regelen hun eigen geheugen.

#### `std::vector`

```
[ 3 | 5 | 9 | 12 ]     ← één aaneengesloten blok
```

- **Eén aaneengesloten blok** geheugen, net als een array.
- Snel op index (`v[5]`).
- Snel **achteraan** toevoegen (`push_back`).
- Vooraan of in het midden toevoegen is traag, want alles moet een plek opschuiven.

#### `std::list`

```
[3] ──→ [5] ──→ [9] ──→ [12]     ← losse vakjes die naar elkaar wijzen
```

- **Losse vakjes die naar elkaar wijzen** (een doubly linked list).
- Snel ergens **in het midden** toevoegen of verwijderen: je verandert alleen een paar pijlen.
- **Geen** index: `lst[2]` bestaat niet. Je moet er stap voor stap naartoe lopen.

#### `std::deque`

**Deque** (uitspraak: "dek") staat voor **D**ouble-**E**nded **QUE**ue: een rij die aan **beide uiteinden** open is.

```
push_front ←  [ 3 | 5 | 9 | 12 ]  → push_back
pop_front  →                      ← pop_back
```

- Snel **vooraan én achteraan** toevoegen en verwijderen.
- Wél op index (`d[2]`), net als een vector.
- Heeft gewoon iterators (`begin()` en `end()`).

**Het verschil met een vector:** een vector is één groot blok geheugen. Vooraan iets toevoegen betekent dat alles één plek moet opschuiven, en dat is traag. Een deque bestaat intern uit **meerdere kleinere blokken**. Hij kan vooraan gewoon een nieuw blok ervoor zetten, dus vooraan toevoegen is snel.

```cpp
std::deque<int>	d;
d.push_back(5);		// [ 5 ]
d.push_back(9);		// [ 5 | 9 ]
d.push_front(3);	// [ 3 | 5 | 9 ]
std::cout << d[1];	// 5
d.pop_back();		// [ 3 | 5 ]
```

#### Overzicht

| container | hoe het eruitziet | goed in |
|---|---|---|
| `std::vector` | één aaneengesloten blok, net als een array | snel op index (`v[5]`), snel achteraan toevoegen |
| `std::list` | losse vakjes die naar elkaar wijzen (linked list) | snel ergens in het midden toevoegen of verwijderen |
| `std::deque` | blokken, aan twee kanten uitbreidbaar | snel vooraan én achteraan toevoegen |

### `std::stack`

Een stack is een **stapel**, zoals een stapel borden:

```
   push(0)  ↓   ↑ pop()
          ┌────┐
          │ 0  │  ← top(): je ziet alleen de bovenste
          ├────┤
          │737 │
          ├────┤
          │ 5  │
          ├────┤
          │ 3  │
          └────┘
```

De regel is **LIFO**: *Last In, First Out*. Wat je het laatst erop legt, haal je er het eerst weer af. Je mag alleen:

| functie | wat het doet |
|---|---|
| `push(x)` | `x` bovenop leggen |
| `pop()` | het bovenste weghalen (geeft **niets** terug!) |
| `top()` | het bovenste bekijken |
| `size()` | hoeveel er op de stapel liggen |
| `empty()` | is de stapel leeg? |

Daarnaast heeft `std::stack` de vergelijkingsoperatoren (`==`, `!=`, `<`, `<=`, `>`, `>=`) en de typedefs `value_type`, `size_type` en `container_type`.

Er is **geen** `begin()`/`end()`, **geen** iterator en **geen** `operator[]`. Dat is expres: een stapel is bedoeld om alleen bovenop te werken.

#### Een stack is een *container adapter*

`std::stack` slaat zelf **niets** op. Het is een jasje om een andere container heen, standaard een `std::deque`:

```cpp
template <typename T, typename Container = std::deque<T> >
class stack
{
	protected:
		Container	c;		// de echte container

	public:
		void	push(T const& x)	{ c.push_back(x); }
		void	pop(void)			{ c.pop_back(); }
		T&		top(void)			{ return c.back(); }
		size_t	size(void) const	{ return c.size(); }
		bool	empty(void) const	{ return c.empty(); }
};
```

```
┌──────────── std::stack ────────────┐
│  push(x) → c.push_back(x)           │
│  pop()   → c.pop_back()             │
│  top()   → c.back()                 │
│                                     │
│   protected:                        │
│   ┌────── c (std::deque) ──────┐    │
│   │ [ 3 | 5 | 737 | 0 ]        │    │
│   └────────────────────────────┘    │
└─────────────────────────────────────┘
```

De stack **beperkt** wat je met de deque mag doen. De deque binnenin kan alles nog steeds, ook itereren, maar je kunt er van buitenaf niet bij. Omdat `c` **`protected`** is (en niet `private`), kan een class die van `std::stack` erft er wél bij. Daar draait ex02 om.

### Wat is een iterator?

Een **iterator** is een **wijzer naar een plek in een container**, net als een pointer in C:

| | pointer (C) | iterator (C++) |
|---|---|---|
| waarde ophalen | `*p` | `*it` |
| volgende | `p++` | `++it` |
| vorige | `p--` | `--it` |
| vergelijken | `p != end` | `it != end` |

**Waarom niet gewoon pointers?** Een pointer werkt alleen als alles naast elkaar in het geheugen staat. Bij een `std::list` staan de vakjes verspreid. Een iterator **weet hoe zijn container in elkaar zit**: bij een list volgt `++it` de pijl naar het volgende vakje, bij een vector schuift hij gewoon op. Voor jou ziet het er hetzelfde uit. Zo heb je **één manier van doorlopen voor alle containers.**

#### `begin()` en `end()`

```
        [ 3 | 5 | 9 ]
          ↑           ↑
       begin()      end()   ← hier staat niks! nooit *end() doen
```

- `begin()` wijst naar het **eerste** element.
- `end()` wijst naar de plek **één voorbij het laatste** element. Het is een stopbord: je loopt door zolang `it != end()`.

#### Soorten iterators

| type | betekenis |
|---|---|
| `iterator` | vooruit, je mag de waarde aanpassen |
| `const_iterator` | vooruit, alleen lezen (voor een `const` container) |
| `reverse_iterator` | achteruit (`rbegin()` → `rend()`), aanpassen mag |
| `const_reverse_iterator` | achteruit, alleen lezen |

#### Gebruiken

```cpp
// doorlopen (werkt bij vector, list en deque)
for (std::list<int>::iterator it = lst.begin(); it != lst.end(); ++it)
	std::cout << *it << std::endl;

// aanpassen via een iterator
for (std::list<int>::iterator it = lst.begin(); it != lst.end(); ++it)
	*it *= 2;

// met STL-algoritmes: altijd een begin- en een eind-iterator
std::find(lst.begin(), lst.end(), 5);
std::sort(v.begin(), v.end());
*std::max_element(v.begin(), v.end());
v.insert(v.end(), lst.begin(), lst.end());
```

#### `std::distance` en een span zijn niet hetzelfde

- `std::distance(first, last)` is het **aantal stappen** tussen twee iterators, dus tussen twee **posities**.
- Een **span** (ex01) is het verschil tussen twee **waarden**.

```cpp
std::vector<int> v;		// [ 3, 100, 7 ]
std::distance(v.begin(), v.end());	// 3  → drie vakjes
v[1] - v[0];						// 97 → het verschil tussen de waarden
```

### Templates: waar moet de code staan?

Een template is een **recept**. De compiler maakt pas code als je hem gebruikt met een concreet type (`MutantStack<int>`), en daarvoor moet hij **de volledige implementatie zien**.

In een aparte `.cpp` gaat dat mis. Die wordt los gecompileerd, niemand gebruikt daar `MutantStack<int>`, dus er wordt niets gemaakt. Bij het linken krijg je dan:

```
undefined reference to `MutantStack<int, std::deque<int> >::begin()'
```

De oplossing is de implementatie via de header bereikbaar maken, direct of via een **`.tpp`**-bestand dat onderaan de header wordt ge-include:

```cpp
// MutantStack.hpp
template <...>
class MutantStack { /* declaraties */ };

#include "MutantStack.tpp"		// implementatie wordt hier "geplakt"
```

- `.tpp` is alleen een afspraak. De compiler doet niets speciaals met die extensie.
- De `.tpp` staat **niet** in `SRC_FILES` in de Makefile, want hij wordt nooit los gecompileerd.
- De `#include "MutantStack.hpp"` bovenaan de `.tpp` is alleen voor de editor (IntelliSense). De include guard maakt hem onschuldig.

**Vuistregel:** staat er `template <...>` boven, dan moet de code via de header bereikbaar zijn. Staat er geen `template` boven, dan hoort de code in een `.cpp`.

| | template? | waar de code staat |
|---|---|---|
| `easyfind` (ex00) | function template | `.hpp` |
| `Span` (ex01) | gewone class | `.hpp` + `.cpp` |
| `Span::addRange` (ex01) | member function template | `.hpp` |
| `MutantStack` (ex02) | class template | `.hpp` + `.tpp` |

**Let op:** bij templates controleert de compiler een functie pas echt als je hem **gebruikt**. "Het compileert" bewijst dus pas iets als je elke functie ook echt aanroept in je tests.

---

## ex00: easyfind

### Opdracht

Een function template `easyfind` die een container met `int`s (`T`) en een `int` krijgt, en de **eerste** plek zoekt waar dat getal voorkomt. Wordt hij niet gevonden, dan gooi je een exception of geef je een foutwaarde terug.

### Implementatie

```cpp
template <typename T>
typename T::iterator	easyfind(T& container, int value)
{
	typename T::iterator	it = std::find(container.begin(), container.end(), value);

	if (it == container.end())
		throw std::out_of_range("value not found");
	return (it);
}
```

### Uitleg

- **`std::find`**: de evalsheet eist een STL-algoritme. Zelf met een loop door de container gaan telt als fout.
- **Een iterator teruggeven**: zo werken de STL-containers ook (de hint in het subject). De aanroeper kan de waarde lezen, de index berekenen of de waarde aanpassen.
- **`typename T::iterator`**: `T::iterator` hangt af van de template-parameter. Zonder `typename` weet de compiler niet dat het een type is.
- **`T&` en niet `T`**: by value zou je zoeken in een kopie die verdwijnt zodra de functie klaar is. De teruggegeven iterator zou dan naar geheugen wijzen dat niet meer bestaat (een *dangling iterator*).
- **Exception bij niet gevonden**: dat is duidelijker in de tests dan `end()` teruggeven.
- **Includes**: `<algorithm>` voor `std::find` en `<stdexcept>` voor de exception. Geen `<iostream>`, want de header print zelf niets.

### Tests

vector, list en deque · eerste, middelste en laatste element · negatieve getallen · niet gevonden · duplicaten (geeft de **eerste** terug) · lege container · één element · `INT_MIN`/`INT_MAX` · aanpassen en verwijderen via de teruggegeven iterator · 100.000 elementen · de exception opvangen als `std::exception`.

Bij een `std::list` werkt `it - begin()` niet. Gebruik `std::distance(begin, it)` voor de index.

---

## ex01: Span

### Opdracht

Een class die maximaal **N** `int`s bewaart:

- `Span(unsigned int N)`
- `addNumber(int)`: gooit een exception als de Span vol is
- `shortestSpan()` en `longestSpan()`: het kleinste en het grootste verschil tussen twee getallen. Gooien een exception bij 0 of 1 getal.
- een functie om **in één keer een range van iterators** toe te voegen
- Orthodox Canonical Form

### Opslag

```cpp
unsigned int		_maxSize;
std::vector<int>	_numbers;
```

`std::vector` regelt zijn eigen geheugen. De copy constructor en `operator=` kopiëren gewoon beide members, en de vector maakt zelf een diepe kopie.

### `longestSpan`

```cpp
long	max = *std::max_element(_numbers.begin(), _numbers.end());
long	min = *std::min_element(_numbers.begin(), _numbers.end());
return (static_cast<unsigned int>(max - min));
```

Het grootste verschil zit altijd tussen het grootste en het kleinste getal. `max_element` en `min_element` geven een iterator terug, en `*` haalt de waarde op. Dit is O(n).

### `shortestSpan`

**Het idee:** na het sorteren zit het kleinste verschil altijd tussen **twee buren**.

```cpp
std::vector<long>	sorted(_numbers.begin(), _numbers.end());
std::sort(sorted.begin(), sorted.end());

std::vector<long>	diffs(sorted.size());
std::adjacent_difference(sorted.begin(), sorted.end(), diffs.begin());

return (static_cast<unsigned int>(*std::min_element(diffs.begin() + 1, diffs.end())));
```

Met het voorbeeld uit het subject, `[6, 3, 17, 9, 11]`:

| index | sorted | diffs |
|---|---|---|
| 0 | 3 | **3** (een kopie van het eerste getal, geen verschil) |
| 1 | 6 | 6 - 3 = 3 |
| 2 | 9 | 9 - 6 = 3 |
| 3 | 11 | 11 - 9 = **2** |
| 4 | 17 | 17 - 11 = 6 |

- **Op een kopie**: de functie is `const`, en de volgorde van de gebruiker blijft zo intact.
- **`diffs.begin() + 1`**: `diffs[0]` is geen verschil. Neem je hem mee, dan gaat het mis:
  - `[1, 50, 100]` → `diffs = [1, 49, 50]` → zonder `+ 1` krijg je `1` (fout), met `+ 1` krijg je `49` (goed)
  - `[-5, -2, 10]` → `diffs = [-5, 3, 12]` → zonder `+ 1` krijg je `-5`, en als `unsigned` wordt dat `4294967291` (helemaal fout)
- **Niet de twee laagste getallen van elkaar aftrekken** (de evalsheet waarschuwt hiervoor): in het voorbeeld zou dat `6 - 3 = 3` geven, maar het goede antwoord is `2`.
- O(n log n) door het sorteren, in plaats van O(n²) als je alle paren vergelijkt.

### Overflow

`INT_MAX - INT_MIN` ≈ 4,29 miljard past niet in een `int`. Daarom reken ik met **`long`** en geef ik **`unsigned int`** terug. Een span is nooit negatief, en de grootst mogelijke span (`4294967295`) past daar precies in.

### `addRange`: een range van iterators

```cpp
template <typename InputIt>
void	addRange(InputIt first, InputIt last)
{
	if (static_cast<unsigned long>(std::distance(first, last)) > _maxSize - _numbers.size())
		throw std::length_error("Span: not enough space for range");
	_numbers.insert(_numbers.end(), first, last);
}
```

- Een **template**, zodat hij met elke soort iterator werkt:
  ```cpp
  sp.addRange(v.begin(), v.end());        // vector
  sp.addRange(lst.begin(), lst.end());    // list
  sp.addRange(v.begin(), v.begin() + 5);  // een deel
  sp.addRange(arr, arr + 3);              // een gewone array (pointers zijn ook iterators)
  ```
- Hij staat **in de header**, omdat het een template is. De rest van Span staat in `Span.cpp`.
- **`vector::insert`** accepteert zelf al een range: dat is de hint in het subject.
- `std::distance` telt **hoeveel** getallen er binnenkomen.
- `> _maxSize - size()` in plaats van `size() + n > _maxSize`: zo kan de optelling niet overflowen.
- De exception wordt **doorgegooid** naar de aanroeper en niet in de functie zelf opgevangen.

**Waarom niet `addNumbers(std::vector<int>)`?** Dat werkt alleen met een complete vector en kopieert die (by value). Met een range van iterators werkt het met elke container, een array of een deel ervan, zonder extra kopie.

### Getallen bekijken

`getNumbers()` geeft een `const&` naar de vector terug, en `getMaxSize()` de maximale grootte. De `operator<<` buiten de class gebruikt die getters, dus hij hoeft geen `friend` te zijn (`friend` is verboden).

```cpp
std::cout << sp << std::endl;   // (5/5): [ 6 3 17 9 11 ]
```

### Tests

het voorbeeld uit het subject (`2` en `14`) · 0 of 1 getal · een volle Span · `Span(0)` en de default constructor · duplicaten (kortste span `0`) · negatieve getallen · `INT_MIN`/`INT_MAX` · `addRange` met vector, list, deque, array, een deel, samen met `addNumber`, een te grote range en een lege range · een diepe kopie · 20.000 en 15.000 getallen.

---

## ex02: MutantStack

### Opdracht

Een class `MutantStack` die *"implemented in terms of a `std::stack`"* is, **alle** member functions van `std::stack` aanbiedt, **plus iterators**.

### Het idee

1. **Erf van `std::stack`**: daarmee krijg je `push`, `pop`, `top`, `size`, `empty` en de vergelijkingsoperatoren gratis.
2. **De verborgen container `c` is `protected`**: als afgeleide class kun je erbij.
3. **Geef de iterators van `c` door naar buiten.**

```
┌──────────────── MutantStack ────────────────┐
│                                              │
│  ZELF GESCHREVEN:                            │
│   - constructors, operator=, destructor      │
│   - typedefs: iterator, const_iterator, ...  │
│   - begin(), end(), rbegin(), rend()         │
│       └─→ return this->c.begin() enz.        │
│                                              │
│  ┌──────── GEËRFD van std::stack ────────┐   │
│  │  push, pop, top, size, empty           │   │
│  │  ==, !=, <, ...                        │   │
│  │                                        │   │
│  │  protected:                            │   │
│  │    Container c;  (std::deque)          │   │
│  └────────────────────────────────────────┘   │
└──────────────────────────────────────────────┘
```

### Header

```cpp
template <typename T, typename Container = std::deque<T> >
class MutantStack : public std::stack<T, Container>
{
public:
	MutantStack();
	MutantStack(Container const& cont);
	MutantStack(MutantStack const& other);
	MutantStack& operator=(MutantStack const& other);
	~MutantStack();

	typedef typename Container::iterator				iterator;
	typedef typename Container::const_iterator			const_iterator;
	typedef typename Container::reverse_iterator		reverse_iterator;
	typedef typename Container::const_reverse_iterator	const_reverse_iterator;

	iterator				begin();
	iterator				end();
	const_iterator			begin() const;
	const_iterator			end() const;
	reverse_iterator		rbegin();
	reverse_iterator		rend();
	const_reverse_iterator	rbegin() const;
	const_reverse_iterator	rend() const;
};

#include "MutantStack.tpp"
```

### Uitleg per onderdeel

- **`typename Container = std::deque<T>`**: dezelfde standaard als `std::stack`. `MutantStack<int, std::vector<int> >` en `MutantStack<int, std::list<int> >` werken ook.
- **`> >` met een spatie**: in C++98 is `>>` de shift-operator, en zonder spatie krijg je een fout.
- **`public std::stack<T, Container>`**: public overerving, zodat alle stack-functies public blijven. Een MutantStack **is** een `std::stack`, en daardoor werkt `std::stack<int> s(mstack);` uit het subject.
- **De OCF**: geeft alles door aan `std::stack` via de initializer list en `std::stack<T, Container>::operator=(other)`. De destructor is leeg, want `c` ruimt zichzelf op.
- **`MutantStack(Container const&)`**: constructors worden **niet geërfd**. Deze bootst de container-constructor van `std::stack` na, zodat echt alle functies beschikbaar zijn. Hij hoort niet bij de OCF.
- **De typedefs**: `typedef A B;` betekent "B is een andere naam voor A". Daarmee bestaat `MutantStack<int>::iterator`, wat het subject gebruikt. `typename` is nodig omdat `Container::iterator` afhangt van een template-parameter.
- **De `const`-versies**: de compiler kiest automatisch de `const`-versie bij een `const MutantStack`, net als bij STL-containers.

### `.tpp`: het patroon

```cpp
template <typename T, typename Container>              ← het is een template
typename MutantStack<T, Container>::iterator           ← return type: de typedef uit de class
MutantStack<T, Container>::begin()                     ← bij welke class de functie hoort
{
	return (this->c.begin());                           ← geef de iterator van de verborgen container door
}
```

**Waarom `this->c` en niet `c`?** `c` zit in een parent class die afhangt van een template-parameter. Bij templates zoekt de compiler niet automatisch in zo'n parent naar namen. Met `this->` zeg je: "`c` is een member van dit object". Zonder `this->` krijg je `'c' was not declared in this scope`.

### Volgorde: onder → boven

`push` doet `c.push_back()`. Het eerst gepushte element staat dus vooraan in `c`:

```
push(3), push(5), push(737), push(0)

        top
         ↓
c: [ 3 | 5 | 737 | 0 ]
     ↑               ↑
   begin()         end()
```

- `begin()` → `end()`: van **onder naar boven**
- `rbegin()` → `rend()`: van **boven naar onder**

### De test uit het subject

```cpp
MutantStack<int>	mstack;
mstack.push(5);
mstack.push(17);
std::cout << mstack.top() << std::endl;		// 17
mstack.pop();
std::cout << mstack.size() << std::endl;	// 1
mstack.push(3);
mstack.push(5);
mstack.push(737);
mstack.push(0);

MutantStack<int>::iterator it = mstack.begin();
MutantStack<int>::iterator ite = mstack.end();
++it;
--it;
while (it != ite)
{
	std::cout << *it << std::endl;			// 5 3 5 737 0
	++it;
}
std::stack<int> s(mstack);					// een MutantStack IS een std::stack
```

Output: `17 1 5 3 5 737 0`. Dezelfde test met een `std::list` (`push_back`, `back` en `pop_back`) geeft precies dezelfde output.

### Waarom niet gewoon een `std::deque`?

Eerlijk: in een echt project zou je dat ook doen. De oefening heet niet voor niets *"Mutated abomination"*.

**Voordelen van een MutantStack:**
- de bedoeling blijft duidelijk (`push`/`pop`/`top`, LIFO)
- hij **is** een `std::stack`, dus je kunt hem gebruiken in bestaande code die een `std::stack` verwacht, en toch de inhoud printen
- je kunt de container eronder kiezen

**Nadelen:**
- met een iterator kun je de LIFO-regel omzeilen (`*it = 42` in het midden)
- `std::stack` heeft **geen virtual destructor**, dus `delete` via een `std::stack*` is undefined behavior. Daarom erf je normaal niet van STL-classes.

**Het doel van de oefening:** leren hoe container adapters, `protected` members, erven van een template class (`this->`, `typename`) en iterator-types werken.

### Tests

De `main` gebruikt een `check()`-helper die de echte waarde vergelijkt met de verwachte en **OK** (groen) of **KO** (rood) print:

```cpp
check("top", mstack.top(), "50");
check("after 5x push", mstack, "[ 10 20 30 40 50 ] (size 5)");
```

Er zijn twee versies van `check` (overloading). De compiler kiest de meest specifieke: één voor losse waarden (`int`, `size_t`, `std::string`, enzovoort) en één voor een hele MutantStack. Die tweede krijgt de stack als `const&` en test zo meteen de `const_iterator`. De werkelijke waarde wordt met een `std::ostringstream` naar tekst omgezet.

Getest worden: de subject-test, en dezelfde test met `std::list` · de geërfde stack-functies · een lege stack (`begin() == end()`) · `++`, `--` en `*(--end()) == top()` · aanpassen via `*it` · `reverse_iterator` · `const_iterator` en `const_reverse_iterator` · een diepe kopie en self-assignment · een MutantStack ís een `std::stack` (kopiëren, `std::stack&`, `==`) · `std::vector` en `std::list` als container · de constructor vanuit een `std::deque` · `MutantStack<std::string>` · STL-algoritmes (`find`, `count`, `max_element`, `sort`) · 100.000 elementen.

---

## Evaluatie: checklist

- [ ] `c++ -Wall -Wextra -Werror -std=c++98` in **alle** Makefiles
- [ ] geen implementatie in headers, behalve templates
- [ ] geen `printf`, `malloc`, `free`, `using namespace` of `friend`
- [ ] geen C++11 (`auto`, `nullptr`, `minmax_element`, `>>` bij templates, ...)
- [ ] `make re` zonder warnings, en nog een keer `make` geeft "Nothing to be done"
- [ ] ex00 gebruikt een STL-algoritme (`std::find`)
- [ ] ex01 gebruikt STL-algoritmes, en `shortestSpan` vergelijkt alle buren na het sorteren
- [ ] ex01 heeft `addRange` met iterators
- [ ] ex02 erft van `std::stack` en heeft iterators
- [ ] elke oefening heeft een `main` met meer tests dan het subject

## Includes: waar zet je ze?

**Include iets in het bestand dat het zelf gebruikt.**

| bestand | includes |
|---|---|
| `easyfind.hpp` | `<algorithm>`, `<stdexcept>` |
| `Span.hpp` | `<vector>`, `<iterator>`, `<stdexcept>`, `<ostream>` (voor de declaratie van `operator<<`) |
| `Span.cpp` | `<algorithm>`, `<numeric>` |
| `MutantStack.hpp` | `<stack>`, `<deque>` |
| `main.cpp` | `<iostream>` en wat de tests verder nodig hebben |

Geen `<iostream>` in een header die zelf niets print. Kleurcodes (`#define GREEN ...`) horen in `main.cpp`, niet in de header van de class.