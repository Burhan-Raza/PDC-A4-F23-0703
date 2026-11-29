import pandas as pd
import matplotlib.pyplot as plt
import os


def load_metrics():
    return pd.read_csv("results/metrics.csv")


def plot_execution_time():
    data = load_metrics()

    for n in sorted(data["n"].unique()):
        subset = data[data["n"] == n]

        plt.plot(
            subset["p"],
            subset["T_P"],
            marker="o",
            label=f"n = {int(n):,}"
        )

    plt.xlabel("Number of Processes")
    plt.ylabel("Execution Time (seconds)")
    plt.title("Execution Time vs Number of Processes")
    plt.xticks([1, 2, 4, 8])
    plt.legend()
    plt.grid(True)

    os.makedirs("figures", exist_ok=True)
    plt.savefig("figures/execution_time.png")
    plt.close()

    print("Execution time graph saved.")

def plot_speedup():
    data = load_metrics()

    for n in sorted(data["n"].unique()):
        subset = data[data["n"] == n]

        plt.plot(
            subset["p"],
            subset["Speedup"],
            marker="o",
            label=f"n = {int(n):,}"
        )

    plt.plot(
        [1, 2, 4, 8],
        [1, 2, 4, 8],
        "--",
        label="Ideal Speedup"
    )

    plt.xlabel("Number of Processes")
    plt.ylabel("Speedup")
    plt.title("Speedup vs Number of Processes")
    plt.xticks([1, 2, 4, 8])
    plt.legend()
    plt.grid(True)

    plt.savefig("figures/speedup.png")
    plt.close()

    print("Speedup graph saved.")


def plot_efficiency():
    data = load_metrics()

    for n in sorted(data["n"].unique()):
        subset = data[data["n"] == n]

        plt.plot(
            subset["p"],
            subset["Efficiency"],
            marker="o",
            label=f"n = {int(n):,}"
        )

    plt.xlabel("Number of Processes")
    plt.ylabel("Efficiency")
    plt.title("Efficiency vs Number of Processes")
    plt.xticks([1, 2, 4, 8])
    plt.legend()
    plt.grid(True)

    plt.savefig("figures/efficiency.png")
    plt.close()

def plot_overhead():
    data = load_metrics()

    for n in sorted(data["n"].unique()):
        subset = data[data["n"] == n]

        plt.plot(
            subset["p"],
            subset["Overhead"],
            marker="o",
            label=f"n = {int(n):,}"
        )

    plt.axhline(y=0, linestyle="--", label="Zero Overhead")

    plt.xlabel("Number of Processes")
    plt.ylabel("Total Overhead (seconds)")
    plt.title("Total Overhead vs Number of Processes")
    plt.xticks([1, 2, 4, 8])
    plt.legend()
    plt.grid(True)

    plt.savefig("figures/overhead.png")
    plt.close()

    print("Overhead graph saved.")    

def plot_dashboard():
    data = load_metrics()

    fig, axes = plt.subplots(2, 2, figsize=(14, 10))

    metrics = [
        ("T_P", "Execution Time", "Time (seconds)"),
        ("Speedup", "Speedup", "Speedup"),
        ("Efficiency", "Efficiency", "Efficiency"),
        ("Overhead", "Total Overhead", "Overhead (seconds)")
    ]

    for ax, (column, title, ylabel) in zip(axes.flatten(), metrics):
        for n in sorted(data["n"].unique()):
            subset = data[data["n"] == n]

            ax.plot(
                subset["p"],
                subset[column],
                marker="o",
                label=f"n = {int(n):,}"
            )

        ax.set_title(title)
        ax.set_xlabel("Number of Processes")
        ax.set_ylabel(ylabel)
        ax.set_xticks([1, 2, 4, 8])
        ax.grid(True)
        ax.legend()

    plt.suptitle("Parallel Performance Dashboard")
    plt.tight_layout()

    plt.savefig("figures/performance_dashboard.png")
    plt.close()

    print("Combined dashboard saved.")

if __name__ == "__main__":
    plot_execution_time()
    plot_speedup()
    plot_efficiency()
    plot_overhead()
    plot_dashboard()