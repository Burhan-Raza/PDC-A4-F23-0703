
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
