# Doubly Linked List

A templated doubly linked list implemented in C++ using OOP principles, demonstrated with a Spotify artist database.

## Features

- Prepend, append, and index-based insertion
- O(n) search by value
- Safe copy constructor and destructor with no memory leaks
- CSV parser for loading structured data into the list

## Interface

```cpp
ArtistList list;

list.append(artist);
list.prepend(artist);
list.insert(1, artist);       // insert before index

list.at(0);                   // pointer to node at index, nullptr if out of bounds
list.findByName("Kendrick Lamar"); // pointer to first match, nullptr if not found

list.removeFirst();
list.removeLast();

list.size();
list.is_empty();
```

## Complexity

| Operation | Time |
|---|---|
| prepend | O(1) |
| append | O(1) |
| insert | O(n) |
| at | O(n) |
| findByName | O(n) |
| removeFirst / removeLast | O(1) |

## Files

- `include/artistList.hpp` — class declarations for `Artist` and `ArtistList`
- `src/artist.cpp` — `Artist` implementation
- `src/artistList.cpp` — `ArtistList` implementation
- `src/parse_csv.cpp` — CSV parser for loading artist data

## Building

```bash
g++ -std=c++17 -I include src/artist.cpp src/artistList.cpp src/parse_csv.cpp src/main.cpp -o run
./run < spotify_daily_charts_artists.csv
```