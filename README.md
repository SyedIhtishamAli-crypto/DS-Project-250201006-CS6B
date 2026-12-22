# CineScope: High-Volume Movie Catalog and Genre Search Engine

Semester project for **209111 – Data Structures** (Fall 2026), Department of Computing, Institute of Space Technology.



## Author

| Field | Value |
|---|---|
| Name | Syed Ihtisham Ali |
| Registration No. | 250201006 |
| Section | CS6B |
| Instructor | Hashim Ayub |

## Problem Statement

Movie catalogs hold hundreds of thousands of records and must support fast lookup by ID, insertion of new titles, and filtering by genre. The choice of data structure decides whether these operations stay fast as the catalog grows.

CineScope implements **three data structures from scratch** (no STL containers) and benchmarks them on the same dataset and the same workload, to determine which performs best, which performs worst, and why.

## Dataset Schema

Each record is one movie:

| Field | Type | Description |
|---|---|---|
| `Movie_ID` | int | Unique key |
| `Title` | string | Movie title |
| `Genre` | string | One of 6 genres (Action, Sci-Fi, Drama, Comedy, Horror, Thriller) |
| `Release_Year` | int | Year of release |

Records are synthetically generated, up to 100,000, with genres evenly distributed.

## Data Structures Compared

| ID | Structure | Role | Search by ID | Insert |
|---|---|---|---|---|
| DS1 | Dynamic array + linear scan | Baseline | O(N) | O(1) amortized |
| DS2 | Binary Search Tree (keyed by Movie_ID) | Intermediate | O(log N) average, O(N) worst | O(log N) average, O(N) worst |
| DS3 | Hash map with separate chaining | Advanced | O(1) average, O(N) worst | O(1) average, O(N) worst |

Genre filtering is O(N) for all three, since genre is not the key.

## Benchmark Plan

- Dataset sizes: N = 10,000, 25,000, 50,000, 100,000
- Per size: bulk insert, 10,000 lookups, genre filters, and a 10,000-operation mixed stress workload (lookups, inserts, genre filters)
- Timing with `std::chrono`; results exported to `benchmark_results.csv`

## Build and Run

Compile with any standard C++11 (or newer) compiler:

```bash
g++ -O3 -std=c++11 src/main.cpp -o cinescope
./cinescope
```

## Repository Structure

- `src/` : C++ source code (data structures, generator, benchmark harness, CLI)
- `benchmarks/` : CSV results and performance plots
- `report/` : technical report (PDF)

## Benchmark Summary

Execution times measured in **milliseconds (ms)** across dataset scales $N \in \{10\text{k}, 25\text{k}, 50\text{k}, 100\text{k}\}$:

| Scale ($N$) | Operation | DS1: Dynamic Array (ms) | DS2: BST (ms) | DS3: Hash Map (ms) |
| :--- | :--- | :---: | :---: | :---: |
| **10,000** | Bulk Insert | **0.4836** | 1.7607 | 1.2369 |
| **10,000** | 10k ID Lookups | 23.7794 | 0.6426 | **0.1742** |
| **10,000** | 50x Genre Filter | **0.9497** | 7.2592 | 8.9628 |
| **10,000** | 10k Mixed Stress | **25.7164** | 79.9938 | 94.0203 |
| **25,000** | Bulk Insert | **1.1424** | 7.1893 | 5.2565 |
| **25,000** | 10k ID Lookups | 122.1680 | 1.2835 | **0.2140** |
| **25,000** | 50x Genre Filter | **2.5051** | 22.6219 | 16.6405 |
| **25,000** | 10k Mixed Stress | **106.5320** | 231.6080 | 178.6580 |
| **50,000** | Bulk Insert | **2.6038** | 12.8522 | 6.2987 |
| **50,000** | 10k ID Lookups | 334.8670 | 2.2867 | **0.4200** |
| **50,000** | 50x Genre Filter | **5.4170** | 62.1667 | 34.6992 |
| **50,000** | 10k Mixed Stress | **282.8240** | 565.2270 | 332.7120 |
| **100,000** | Bulk Insert | **5.6494** | 32.4471 | 14.4739 |
| **100,000** | 10k ID Lookups | 676.9050 | 2.8317 | **0.2489** |
| **100,000** | 50x Genre Filter | **11.0385** | 158.4410 | 75.0644 |
| **100,000** | 10k Mixed Stress | **586.0080** | 1902.6300 | 1373.3200 |

## AI / Reference Declaration

AI tools (Gemini and Claude) were utilized for architectural brainstorming, reviewing C++ memory management, and structuring documentation templates. All data structures (`DynamicArray`, `MovieBST`, `MovieHashMap`), benchmarking instrumentation, and empirical evaluations were compiled, verified, and analyzed by the author.
