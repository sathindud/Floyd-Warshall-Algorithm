CC = gcc
CFLAGS = -Wall -O3 -fopenmp
TARGET = openmp

all: $(TARGET)

$(TARGET): openmp_floyd_warshall.c
	$(CC) $(CFLAGS) -o $(TARGET) openmp_floyd_warshall.c
	
	
run: ${TARGET}
	./${TARGET}

test:
	python3 verify_results.py

plot:
	python3 plot_results.py

clean:
	rm -f $(TARGET) results.json