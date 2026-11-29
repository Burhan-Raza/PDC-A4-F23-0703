import os
import csv
import statistics
from collections import defaultdict


def read_timings():
    serial_times = defaultdict(list)
    parallel_times = defaultdict(list)

    with open("results/raw_timings.csv", "r") as file:
        reader = csv.DictReader(file)

        for row in reader:
            workload = row["workload"]
            n = int(row["n"])
            p = int(row["p"])
            time_sec = float(row["time_sec"])

            if workload == "serial_sum":
                serial_times[n].append(time_sec)
            else:
                parallel_times[(n, p)].append(time_sec)

    serial_medians = {}

    for n, times in serial_times.items():
        serial_medians[n] = statistics.median(times)

    parallel_medians = {}

    for key, times in parallel_times.items():
        parallel_medians[key] = statistics.median(times)

    return serial_medians, parallel_medians
def calculate_speedup(ts, tp):
    return ts / tp


def calculate_efficiency(speedup, p):
    return speedup / p


def calculate_basic_metrics():
    serial_times, parallel_times = read_timings()

    metrics = []

    for (n, p), tp in parallel_times.items():
        ts = serial_times[n]

        speedup = calculate_speedup(ts, tp)
        efficiency = calculate_efficiency(speedup, p)

        metrics.append({
            "n": n,
            "p": p,
            "T_S": ts,
            "T_P": tp,
            "Speedup": speedup,
            "Efficiency": efficiency
        })

    return metrics
def calculate_cost(tp, p):
    return p * tp


def calculate_overhead(ts, tp, p):
    return (p * tp) - ts


def calculate_extended_metrics():
    metrics = calculate_basic_metrics()

    for row in metrics:
        ts = row["T_S"]
        tp = row["T_P"]
        p = row["p"]

        row["Cost"] = calculate_cost(tp, p)
        row["Overhead"] = calculate_overhead(ts, tp, p)

    return metrics

def calculate_serial_fraction(speedup, p):
    if p == 1:
        return None

    return (1 / speedup - 1 / p) / (1 - 1 / p)


def add_serial_fraction():
    metrics = calculate_extended_metrics()

    for row in metrics:
        speedup = row["Speedup"]
        p = row["p"]

        row["Serial_Fraction"] = calculate_serial_fraction(speedup, p)

    return metrics

def save_metrics():
    metrics = add_serial_fraction()

    os.makedirs("results", exist_ok=True)

    with open("results/metrics.csv", "w", newline="") as file:
        fieldnames = [
            "n", "p", "T_S", "T_P",
            "Speedup", "Efficiency",
            "Cost", "Overhead", "Serial_Fraction"
        ]

        writer = csv.DictWriter(file, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(metrics)

    print("\nPerformance Metrics")
    print("-" * 90)

    for row in metrics:
        fraction = row["Serial_Fraction"]

        if fraction is None:
            fraction_text = "N/A"
        else:
            fraction_text = f"{fraction:.4f}"

        print(
            f"n={row['n']}, p={row['p']}, "
            f"Speedup={row['Speedup']:.3f}, "
            f"Efficiency={row['Efficiency']:.3f}, "
            f"Cost={row['Cost']:.3f}, "
            f"Overhead={row['Overhead']:.3f}, "
            f"Serial Fraction={fraction_text}"
        )

    print("\nMetrics saved to results/metrics.csv")