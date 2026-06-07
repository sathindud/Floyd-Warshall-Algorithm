import json
import matplotlib.pyplot as plt

# Load the JSON data
try:
    with open('results.json', 'r') as f:
        data = json.load(f)
except FileNotFoundError:
    print("Error: 'results.json' not found. Run the C program first.")
    exit()

threads = []
times = []
speedups = []

for entry in data['benchmarks']:
    threads.append(entry['threads'])
    times.append(entry['execution_time'])
    speedups.append(entry['speedup'])

# Create a figure with two subplots side-by-side
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

# Graph 1: Threads vs Execution Time
ax1.plot(threads, times, marker='o', color='b', linestyle='-', linewidth=2)
ax1.set_title('Number of Threads vs Execution Time', fontsize=14)
ax1.set_xlabel('Number of Threads', fontsize=12)
ax1.set_ylabel('Execution Time (seconds)', fontsize=12)
ax1.set_xticks(threads)
ax1.grid(True, linestyle='--', alpha=0.7)

# Graph 2: Threads vs Speedup
ax2.plot(threads, speedups, marker='s', color='g', linestyle='-', linewidth=2, label='Actual Speedup')
ax2.plot(threads, threads, linestyle='--', color='r', alpha=0.7, label='Ideal Speedup')
ax2.set_title('Number of Threads vs Speedup', fontsize=14)
ax2.set_xlabel('Number of Threads', fontsize=12)
ax2.set_ylabel('Speedup', fontsize=12)
ax2.set_xticks(threads)
ax2.legend()
ax2.grid(True, linestyle='--', alpha=0.7)

# Adjust layout and save/show
plt.tight_layout()
plt.savefig('benchmark_graphs.png', dpi=300)
print("Graphs saved successfully to 'benchmark_graphs.png'.")
plt.show()