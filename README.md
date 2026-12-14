# Advent of Code

Contains all my solutions for the 2026 Advent of Code.

## Solutions

| Day | Part 1 | Part 2 |
| --- | --- | --- |
| 1 | [threeMostFrequent.cpp](day1/threeMostFrequent.cpp) | [threeLeastFrequent.cpp](day1/threeLeastFrequent.cpp) |
| 2 | [findLongestDistance.cpp](day2/findLongestDistance.cpp) | [findLongestDistanceAfterRearranging.cpp](day2/findLongestDistanceAfterRearranging.cpp) |
| 3 | [squaresInGrid.cpp](day3/squaresInGrid.cpp) | [rotatedSquaresInGrid.cpp](day3/rotatedSquaresInGrid.cpp) |
| 4 | [minPatternLength.cpp](day4/minPatternLength.cpp) | [longBarcodeMinPatternLength.cpp](day4/longBarcodeMinPatternLength.cpp) |
| 5 | [sumOfPossibilities.cpp](day5/sumOfPossibilities.cpp) | [sumOfFourPossibilities.cpp](day5/sumOfFourPossibilities.cpp) |
| 6 | [graphCentre.cpp](day6/graphCentre.cpp) | [orientGraph.cpp](day6/orientGraph.cpp) |
| 7 | [followInstructions.cpp](day7/followInstructions.cpp) | [followInstructionsToFindX.cpp](day7/followInstructionsToFindX.cpp) |
| 8 | [generatePassword.cpp](day8/generatePassword.cpp) | [generateAlteredPassword.cpp](day8/generateAlteredPassword.cpp) |
| 9 | [deduceTraces.cpp](day9/deduceTraces.cpp) | [deduceCompleteCircuit.cpp](day9/deduceCompleteCircuit.cpp) |
| 10 | [shelterRobots.cpp](day10/shelterRobots.cpp) | [shelterRobotsByBroadcast.cpp](day10/shelterRobotsByBroadcast.cpp) |
| 11 | [evaluateAccumulator.cpp](day11/evaluateAccumulator.cpp) | [reverseEvaluation.cpp](day11/reverseEvaluation.cpp) |
| 12 | [spaceWarpRouting.cpp](day12/spaceWarpRouting.cpp) | N/A |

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