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


if __name__ == "__main__":
    plot_execution_time()