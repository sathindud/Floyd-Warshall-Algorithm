TOLERANCE = 1e-4 

def read_matrix(filename):
    file = open(filename, "r")
    lines = file.readlines()
    file.close()

    n = int(lines[0])   

    matrix = []
    for i in range(1, n + 1):
        row = []
        for value in lines[i].split():
            if value == "INF":
                row.append(float("inf"))
            else:
                row.append(float(value))
        matrix.append(row)

    return n, matrix



def check_matrix(ref_matrix, test_matrix, n, filename):
    errors = 0

    for i in range(n):
        for j in range(n):
            a = ref_matrix[i][j]
            b = test_matrix[i][j]

            # Check if both are INF
            if a == float("inf") and b == float("inf"):
                continue

            # Check if only one is INF
            if a == float("inf") or b == float("inf"):
                errors += 1
                if errors == 1:
                    print(f"  First mismatch at [{i}][{j}] -> expected {a}, got {b}")
                continue

            # Check if numbers are close enough
            if abs(a - b) > TOLERANCE:
                errors += 1
                if errors == 1:
                    print(f"  First mismatch at [{i}][{j}] -> expected {a:.4f}, got {b:.4f}")

    if errors == 0:
        print(f"  PASS  {filename} is correct!")
    else:
        print(f"  FAIL  {filename} has {errors} wrong value(s)")

    return errors == 0


print("===========================================")
print("  Checking Floyd-Warshall Result Matrices  ")
print("===========================================\n")

ref_n, ref_matrix = read_matrix("../output.txt")

thread_counts = [2, 4, 8, 16]
passed = 0
failed = 0

for t in thread_counts:
    filename = f"output/result_matrix_{t}.txt"
    print(f"Checking {filename} ...")

    n, matrix = read_matrix(filename)
    ok = check_matrix(ref_matrix, matrix, n, filename)

    if ok:
        passed += 1
    else:
        failed += 1

# Print final summary
print("\n===========================================")
print(f"  Results: {passed} passed, {failed} failed")
print("===========================================")