import pandas as pd
import matplotlib.pyplot as plt


# Plot Problem 2 runtime and memory
try:
    p2 = pd.read_csv('results_problem2.csv')
    # Extract dimensions for ordering
    def total_cells(ds):
        parts = ds.split('x')
        return int(parts[0]) * int(parts[1])
    p2['cells'] = p2['dataset'].apply(total_cells)
    p2 = p2.sort_values('cells')
    fig, ax1 = plt.subplots(figsize=(6,4))
    ax1.plot(p2['dataset'], p2['time_us'], marker='o', color='tab:blue')
    ax1.set_xlabel('Dataset')
    ax1.set_ylabel('Time (us)', color='tab:blue')
    ax2 = ax1.twinx()
    ax2.plot(p2['dataset'], p2['memory_bytes'], marker='s', color='tab:red')
    ax2.set_ylabel('Memory (bytes)', color='tab:red')
    plt.title('Problem2: Runtime and Memory')
    fig.tight_layout()
    plt.savefig('problem2_runtime_memory.png', dpi=150)
except Exception as e:
    print(f"Problem2 plot skipped: {e}")

print('Plotting complete.')