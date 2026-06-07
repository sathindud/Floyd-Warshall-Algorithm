import json
import matplotlib.pyplot as plt

# ── Load data ────────────────────────────────────────────────────────────────

with open("../openMP/results.json") as f:
    openmp_data = json.load(f)["benchmarks"]

with open("../mpi/results.json") as f:
    mpi_data = json.load(f)["benchmarks"]

with open("../cuda/results.json") as f:
    cuda_data = json.load(f)["benchmarks"]

# ── Extract values ────────────────────────────────────────────────────────────

openmp_threads  = [r["threads"] for r in openmp_data]
openmp_time     = [r["execution_time"] for r in openmp_data]
openmp_speedup  = [r["speedup"] for r in openmp_data]

mpi_threads     = [r["threads"] for r in mpi_data]
mpi_time        = [r["execution_time"] for r in mpi_data]
mpi_speedup     = [r["speedup"] for r in mpi_data]

cuda_threads    = [r["threads"] for r in cuda_data]
cuda_time       = [r["execution_time"] for r in cuda_data]
cuda_speedup    = [r["speedup"] for r in cuda_data]

# ── Plot 1: Execution Time ────────────────────────────────────────────────────

plt.figure(figsize=(8, 5))

plt.plot(openmp_threads, openmp_time, marker="o", label="OpenMP")
plt.plot(mpi_threads,    mpi_time,    marker="s", label="MPI")
plt.plot(cuda_threads,   cuda_time,   marker="^", label="CUDA")

plt.title("Number of Processes vs Execution Time")
plt.xlabel("Number of Processes / Threads")
plt.ylabel("Execution Time (s)")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("execution_time.png", dpi=150)
plt.show()

# ── Plot 2: Speedup ───────────────────────────────────────────────────────────

plt.figure(figsize=(8, 5))

plt.plot(openmp_threads, openmp_speedup, marker="o", label="OpenMP")
plt.plot(mpi_threads,    mpi_speedup,    marker="s", label="MPI")
plt.plot(cuda_threads,   cuda_speedup,   marker="^", label="CUDA")

plt.title("Number of Processes vs Speedup")
plt.xlabel("Number of Processes / Threads")
plt.ylabel("Speedup")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("speedup.png", dpi=150)
plt.show()

print("Done! Saved execution_time.png and speedup.png")