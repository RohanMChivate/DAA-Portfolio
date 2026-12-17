# Design and Analysis of Algorithms (26ECSC202) — Self-Learning Portfolio

**Student:** Rohan Chivate  
**Roll No:** 239  
**USN:** 01fe25BCS149  
**Institution:** KLE Technological University (Semester III, 2nd Year Engineering)  
**Repository:** [https://github.com/RohanMChivate/DAA-Portfolio](https://github.com/RohanMChivate/DAA-Portfolio)

---

## Overview

This repository hosts my original self-learning portfolio for **Design and Analysis of Algorithms (`26ECSC202`)**. It combines structured theory notes, worked examples, inline SVG diagrams, KaTeX mathematical notation, clean C++11 implementations, and empirical runtime benchmarks plotted with Chart.js.

## Topics Covered

| # | Topic | Unit | Scope | Files |
|---|-------|------|-------|-------|
| 01 | Master Theorem | Unit 1 · Foundations | Theory Only | `topics/master-theorem.html` |
| 02 | Strassen's Matrix Multiplication | Unit 1 · Divide & Conquer | Theory + Lab | `topics/strassen.html`, `cpp/strassen.cpp` |
| 03 | Combinatorial Generation | Unit 2 · Exhaustive Search | Theory + Lab | `topics/combinatorial.html`, `cpp/combinatorial.cpp` |
| 04 | Topological Sorting | Unit 2 · Graph Algorithms | Theory + Lab | `topics/topological-sort.html`, `cpp/topological_sort.cpp` |
| 05 | Skip Lists | Unit 3 · Randomized DS | Theory + Lab | `topics/skip-lists.html`, `cpp/skip_list.cpp` |
| 06 | Boyer-Moore String Matching | Unit 3 · String Matching | Theory + Lab | `topics/boyer-moore.html`, `cpp/boyer_moore.cpp` |
| 07 | Travelling Salesperson Problem (Branch & Bound) | Unit 4 · State-Space Search | Theory + Lab | `topics/tsp.html`, `cpp/tsp_bnb.cpp` |

## Running the C++ Programs Locally

Compile any program in `cpp/` with `g++`:

```bash
g++ -O2 -std=c++11 cpp/strassen.cpp -o strassen
./strassen
```

## Tech Stack

- **HTML5 & CSS3** (Custom editorial light theme, responsive Grid/Flexbox, no CSS frameworks)
- **Vanilla JavaScript** (`js/main.js` for navigation dropdown, segmented Theory/Lab switcher, Copy Code buttons, and scroll-spy TOC)
- **KaTeX** (CDN) for mathematical formulas
- **Chart.js** (CDN) for empirical performance comparison charts
- **C++11** (`g++`) for all lab implementations and benchmarks
