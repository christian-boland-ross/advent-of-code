# Advent of Code

Contains all my solutions for the 2026 Advent of Code.

## Solutions

| Day | Programs |
| --- | --- |
| 1 | `threeMostFrequent.cpp`, `threeLeastFrequent.cpp` |
| 2 | `findLongestDistance.cpp`, `findLongestDistanceAfterRearranging.cpp` |

## Requirements

- A C++ compiler such as `g++`

## Build and Run

Each program reads `input.txt` from its current working directory. Run it from
the corresponding day directory, and compile the source file you want to run.
For example:

```bash
cd day2
g++ -std=c++17 -Wall -Wextra -pedantic findLongestDistanceAfterRearranging.cpp -o main
./main
```

To run a different solution, replace the source filename with the desired
program from the table above.