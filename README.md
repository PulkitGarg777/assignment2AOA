## Assignment 2 Dynamic Programming Algorithms

### Contents
- `AlgorithmDesign.md`: Formal DP formulations, recurrences, complexity.
- `Problem1.cpp`: Weighted approximate common substring experiments (scenario 1 & 2) with CSV output `results_problem1.csv`.
- `Problem2.cpp`: Largest zero square sub-matrix experiments with CSV output `results_problem2.csv`.
- `plot_results.py`: Helper script to visualize timing and memory (after running C++ executables).

### Build & Run (Windows PowerShell)
```powershell
g++ Problem1.cpp -o problem1.exe
g++ Problem2.cpp -o problem2.exe
./problem1.exe
./problem2.exe
```

### Problem 1 Experiments
Scenarios:
1. Uniform weights W(c)=1, fixed penalty P=2 over 5 random trials (length 100).
2. English-frequency-based weights (integer scaled) with penalties swept across 10 values between min and max weight.

CSV columns: `scenario,penalty,max_score,substring,end_i,end_j`.

### Problem 2 Experiments
Datasets: 10x10, 10x100, 10x1000, 100x1000, 1000x1000.
CSV columns: `dataset,max_size,top_i,top_j,bottom_i,bottom_j,time_us,memory_bytes`.

### Plotting
Install Python packages if needed:
```powershell
pip install matplotlib pandas
python plot_results.py
```
Generates `problem1_scores.png` and `problem2_runtime_memory.png`.

### Deterministic Test
Problem1 includes the example strings from prompt for verification.

### Potential Extensions
- Average multiple runs per penalty for tighter statistics.
- Space optimization (rolling arrays) for Problem2.
- Additional validation tests / unit tests.
