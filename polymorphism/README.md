# Inheritance and Polymorphism — Mini Game Engine

A turn-based combat simulation demonstrating inheritance hierarchies, virtual functions, and friend classes in C++.

## Overview

A `Player` and `NPC` take alternating turns attacking each other until one reaches zero health. The engine uses runtime polymorphism so each character type resolves its own attack and damage behavior at runtime.

## Class Hierarchy

```
Object (abstract)
├── Character
│   ├── Player  (also privately inherits Weapon)
│   └── NPC     (also privately inherits Weapon)
└── Weapon
```

`Character` and `Weapon` both inherit from `Object` virtually to resolve the diamond inheritance problem — ensuring a single shared `Object` subobject in `Player` and `NPC`.

## Features

- Virtual `describe()` and `getAttackValue()` overridden per class
- Weapon-type multipliers affect Player health and attack at construction
- NPC rage mechanic: damage is halved once health drops to 50% of original
- `GameEngine::turnAction` uses friendship to access protected combat methods directly without exposing them publicly

## Weapon Multipliers (Player)

| Weapon Type | Health Factor | Attack Factor |
|:-----------:|:-------------:|:-------------:|
| Sword       | 3×            | 1×            |
| Bow         | 2×            | 2×            |
| Dagger      | 1×            | 3×            |
| Other       | 1×            | 1×            |

All values are clamped to [0, 300].

## Files

- `include/` — class declarations for `Object`, `Character`, `Weapon`, `Player`, `NPC`, `GameEngine`
- `src/Object.cpp`, `src/Character.cpp`, `src/Weapon.cpp` — base class implementations
- `src/Player.cpp`, `src/NPC.cpp` — derived character implementations
- `src/GameEngine.cpp` — combat loop

## Building

```bash
g++ -std=c++17 -I include src/Object.cpp src/Character.cpp src/Weapon.cpp src/Player.cpp src/NPC.cpp src/GameEngine.cpp demo/main.cpp -o run
./run
```

## Complexity

| Operation | Time |
|---|---|
| turnAction | O(1) |
| run (full game) | O(n) turns |