# C++ Algorithms Lab

Petit outil en ligne de commande qui présente trois algorithmes classiques, implémentés en C++17 et compilés avec CMake.

## Fonctionnalités

- **Tri fusion** : trie une liste d’entiers en temps O(n log n).
- **Recherche binaire** : cherche une valeur dans une liste déjà triée et renvoie le premier index correspondant.
- **PGCD** : calcule le plus grand commun diviseur de deux entiers non négatifs.

## Prérequis

- Un compilateur compatible C++17.
- CMake 3.16 ou une version plus récente.

## Compilation

### Linux et macOS

```bash
cmake -S . -B build
cmake --build build
./build/algolab --help
```

### Windows avec Visual Studio

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\algolab.exe --help
```

## Exemples

```bash
algolab sort 8 3 5 1
# sorted: 1 3 5 8

algolab search 5 1 3 5 8
# found at index 2 (indexation à partir de 0)

algolab gcd 84 30
# 6
```

Pour `search`, les valeurs doivent être fournies dans l’ordre croissant. La recherche renvoie une erreur si elles ne sont pas triées.

## Structure

```text
include/algorithms.hpp  Algorithmes réutilisables
src/main.cpp            Interface en ligne de commande
CMakeLists.txt          Configuration de compilation
```

Projet personnel d’apprentissage autour du C++ moderne, de la STL et de CMake.
