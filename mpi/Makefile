CC = mpicc
CFLAGS = -Wall -O3
TARGET = mpi

all: $(TARGET)

$(TARGET): mpi_floyd_warshall.c
	$(CC) $(CFLAGS) -o $(TARGET) mpi_floyd_warshall.c

run: $(TARGET)
	./run_mpi_bench.sh

test:
	python3 verify_results.py

plot:
	python3 plot_results.py

clean:
	rm -f $(TARGET) results.json