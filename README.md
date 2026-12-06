# CineScope: High-Volume Movie Catalog and Genre Search Engine

Semester project for **209111 – Data Structures** (Fall 2026), Department of Computing, Institute of Space Technology.

> **Status:** work in progress. Sections marked *(pending)* are filled in as the project develops.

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

*(pending: commands added once the source code is committed)*

## Repository Structure

- `src/` : C++ source code (data structures, generator, benchmark harness, CLI)
- `data_scripts/` : dataset generation
- `benchmarks/` : CSV results and plots
- `report/` : technical report (PDF)

## Benchmark Summary

*(pending: results table added after benchmarking)*



