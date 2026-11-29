
import multiprocessing
import time
import csv
import os
import statistics

SIZES = [10**6, 10**7, 10**8]
PROCESSES = [1, 2, 4, 8]
RUNS = 5


def serial_sum(n):
    return sum(range(1, n + 1))


def partial_sum(data):
    start, end = data
    return sum(range(start, end + 1))


def parallel_sum(n, p):
    chunk = n // p
    tasks = []

    for i in range(p):
        start = i * chunk + 1
        end = n if i == p - 1 else (i + 1) * chunk
        tasks.append((start, end))

    with multiprocessing.Pool(p) as pool:
        results = pool.map(partial_sum, tasks)

    return sum(results)


def main():
    os.makedirs("results", exist_ok=True)

    with open("results/raw_timings.csv", "w", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(["workload", "n", "p", "run", "time_sec"])

        for n in SIZES:
            print(f"\nProblem size: {n}")

            serial_times = []

            for run in range(1, RUNS + 1):
                start = time.perf_counter()
                result = serial_sum(n)
                elapsed = time.perf_counter() - start

                serial_times.append(elapsed)

                writer.writerow(["serial_sum", n, 1, run, elapsed])

            serial_median = statistics.median(serial_times)

            print(f"Serial median: {serial_median:.6f} seconds")

            for p in PROCESSES:
                times = []

                for run in range(1, RUNS + 1):
                    start = time.perf_counter()
                    parallel_result = parallel_sum(n, p)
                    elapsed = time.perf_counter() - start

                    if parallel_result != result:
                        raise ValueError("Incorrect parallel result")

                    times.append(elapsed)

                    writer.writerow(["parallel_sum", n, p, run, elapsed])

                median_time = statistics.median(times)

                print(
                    f"Processes: {p}, "
                    f"Median time: {median_time:.6f} seconds"
                )

    print("\nRaw timings saved to results/raw_timings.csv")


if __name__ == "__main__":
    main()
