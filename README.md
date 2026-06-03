# VaccineMonitor

A command-line vaccine tracking system built in C, implementing a suite of data structures from scratch: a **Bloom filter**, **skip lists**, a **hash table** with dynamic rehashing, a **BST**, and a **linked list**.

---

## Project structure

```
VaccineMonitor/
├── include/          # Header files (ADT interfaces)
├── modules/          # Implementation files
├── programs/
│   ├── vaccineMonitor.c   # Main program / REPL
│   └── Makefile
└── test_files/
    ├── testFile.sh
    ├── virusesFile
    └── countriesFile
```

---

## Building

```bash
cd programs
make
```

Requires GCC. The Bloom filter uses `<math.h>`, so `-lm` is linked automatically via the Makefile.

To clean build artefacts:

```bash
make clean
```

---

## Running

```bash
./vaccineMonitor -c <citizenFile> -b <bloomSize>
# or
./vaccineMonitor -b <bloomSize> -c <citizenFile>
```

**Arguments**

| Flag | Description |
|------|-------------|
| `-c <file>` | Path to the citizen records file |
| `-b <N>` | Bloom filter size in **bits** |

### Input file format

Each line describes one citizen record:

```
<citizenID> <firstName> <lastName> <country> <age> <virusName> <YES|NO> [date]
```

- If vaccination status is `YES`, a date in `DD-MM-YYYY` format must follow.
- If vaccination status is `NO`, no date is provided.

**Example:**

```
1234 John Doe Greece 45 COVID-19 YES 15-03-2021
5678 Jane Smith UK 30 COVID-19 NO
```

---

## Interactive commands

Once running, the program accepts commands from stdin:

| Command | Description |
|---------|-------------|
| `vaccineStatusBloom <id> <virus>` | Check vaccination via Bloom filter (fast, probabilistic) |
| `vaccineStatus <id> [virus]` | Check vaccination definitively via skip list; omit virus to check all |
| `populationStatus [country] <virus> <date1> <date2>` | Vaccination stats in a date range |
| `popStatusByAge [country] <virus> <date1> <date2>` | Stats broken down by age group (0–20, 20–40, 40–60, 60+) |
| `insertCitizenRecord <id> <fn> <ln> <country> <age> <virus> <YES\|NO> [date]` | Insert a new record |
| `vaccinateNow <id> <fn> <ln> <country> <age> <virus>` | Mark citizen as vaccinated today |
| `listNonVaccinatedPersons <virus>` | List all unvaccinated citizens for a virus |
| `exit` | Quit and free all memory |

---

## Data structures

### Bloom filter (`Bloom_filter.c`)

A space-efficient probabilistic set. Uses **K = 16** hash functions derived from djb2 and sdbm via the double-hashing technique from [Kirsch & Mitzenmacher (2008)](https://www.eecs.harvard.edu/~michaelm/postscripts/rsa2008.pdf).

- Backed by a true **bit array** (1 bit per position, packed into `unsigned char`)
- `bloomfilter_check_element` returns 1 ("possibly present") or 0 ("definitely not present")
- `bloomfilter_false_positive_prob` returns the estimated FPR: `(1 - e^{-kn/m})^k`

### Skip list (`Skippedlist.c`)

A randomised ordered structure used to maintain separate lists of vaccinated and non-vaccinated citizens per virus. Supports O(log n) average insert, search, and remove.

### Hash table (`Hashtable.c`)

A chained hash table that automatically rehashes when the load factor exceeds 0.9. Sizes are chosen from a table of primes for good distribution.

### BST (`BST.c`)

Used to store vaccinated citizens per country, ordered by vaccination date. Supports range queries by date and by date + age range.


