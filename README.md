# OpenIndexingHashTable

A header-only C++ hash table using open addressing (linear probing) with lazy deletion.

## Usage

```cpp
#include "template.hpp"

OpenIndexingHashTable<int, std::string> table;
OpenIndexingHashTable<int, std::string> table(64);

table.insert(1, "one");
table.contains(1);
table.at(1);
table.erase(1);
```

## API

| Method | Description |
|--------|-------------|
| `insert(key, value)` | Insert or update |
| `contains(key)` | Check existence |
| `at(key)` | Get value (throws if missing/deleted) |
| `erase(key)` | Remove key |
| `size()` / `capacity()` / `empty()` / `clear()` | Utility |

## Build

```bash
g++ main.cpp
./a.out
```
