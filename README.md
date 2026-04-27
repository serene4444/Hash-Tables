# Hash Table Collision Strategies (C++)

This project demonstrates open-addressing hash table insertion using four collision-resolution strategies:

1. Linear Probing
2. Quadratic Probing
3. Double Hashing
4. Mid-Square Hashing (with linear fallback probing)

The program inserts the same dataset for each strategy and prints:
- each insertion step,
- collision messages,
- total collisions,
- final table contents.

## Files

- `Drvhash.cpp`: driver program (`main`) that runs all strategies.
- `Hashtable.h`: `Record` and `Table` declarations.
- `Hashtable.cpp`: hash table implementation.

## Build

From the project folder, compile with g++:

```powershell
g++ -std=c++17 -Wall -Wextra -o hashtable_app Drvhash.cpp Hashtable.cpp
```

On Windows with MinGW, this produces `hashtable_app.exe`.

## Run

```powershell
.\hashtable_app
```

## Verified Run Results

Using the included dataset and `CAPACITY = 11`, the observed collision totals are:

- Linear Probing: 8
- Quadratic Probing: 10
- Double Hashing: 8
- Mid-Square Hashing: 6

## Notes

- Empty slots use key `-1` (`EMPTY_KEY`).
- Deleted slots use key `-2` (`DELETED`).
- `search()` currently probes linearly from `hash(key)`.
