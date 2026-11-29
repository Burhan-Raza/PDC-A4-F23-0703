# PDC-A4-F23-0703
# PDC Assignment 4

**Course:** Parallel and Distributed Computing (PDC)  
**Student Name:** Muhammad Burhan Raza  
**Roll Number:** F23-0703  
**Section:** BSCS-7A  
**University:** FAST National University of Computer and Emerging Sciences

## Assignment Overview

This repository contains the implementation of PDC Assignment 4, covering MPI communication, collective operations, and parallel performance analysis.

## Repository Structure

```text
PDC-A4-F23-0703/
│
├── mpi/
│   └── Question 1/
│       ├── program1A.c
│       ├── program1B_blocking.c
│       ├── program1B_nonblocking.c
│       └── program1C.c
│
├── src/
│
├── results/
│
├── figures/
│
├── README.md
├── requirements.txt
└── .gitignore
```

## Q1: MPI Point-to-Point Communication

**Status:** Completed

This question contains four MPI C programs:

- **Program 1A:** Point-to-point message communication.
- **Program 1B (Blocking):** Blocking MPI communication.
- **Program 1B (Non-blocking):** Non-blocking MPI communication.
- **Program 1C:** Ring communication between MPI processes.

### Compilation and Execution

Compile a program using:

```bash
mpicc program1A.c -o program1A
```

Run with the required number of processes:

```bash
mpirun -np 4 ./program1A
```

Use the corresponding source filename and executable name for each program. Follow the process-count requirements given in each question.

## Question 2 — MPI Collective Operations

This question contains three separate MPI C programs demonstrating collective communication operations: `MPI_Bcast`, `MPI_Scatter`, `MPI_Gather`, and `MPI_Reduce`.

### Program 2A: Parallel Array Sum with Scatter and Reduce

- Process 0 initializes an array of 1,000,000 integers.
- `MPI_Scatter` distributes equal portions of the array among all processes.
- Each process calculates its local sum.
- `MPI_Reduce` combines all local sums using `MPI_SUM`.
- Process 0 verifies the result against the expected sum: `500000500000`.
- `MPI_Wtime` measures the parallel execution time.

**Compile:**
```bash
mpicc "mpi/Question 2/program2A.c" -o "mpi/Question 2/program2A"
```

**Run:**
```bash
mpirun -np 1 "mpi/Question 2/program2A"
mpirun -np 2 "mpi/Question 2/program2A"
mpirun -np 4 "mpi/Question 2/program2A"
```

### Program 2B: Distributed Prime Counter

- Process 0 reads the starting and ending values from command-line arguments.
- `MPI_Bcast` sends both values to all processes in a single broadcast operation.
- Each process checks prime numbers in its assigned range.
- `MPI_Gather` collects the local prime counts at Process 0.
- Process 0 displays individual counts and the total number of primes.

**Compile:**
```bash
mpicc "mpi/Question 2/program2B.c" -o "mpi/Question 2/program2B"
```

**Run:**
```bash
mpirun -np 4 "mpi/Question 2/program2B" 2 100000
```

**Expected total:**
```text
Total primes between 2 and 100000: 9592
```

### Program 2C: Matrix-Vector Multiplication

- Process 0 initializes an 8×8 matrix using `A[i][j] = i + j`.
- The vector is initialized using `x[i] = i + 1`.
- `MPI_Bcast` distributes the complete vector to all processes.
- `MPI_Scatter` distributes matrix rows among processes.
- Each process calculates its assigned part of the result vector.
- `MPI_Gather` collects the partial results at Process 0.

**Compile:**
```bash
mpicc "mpi/Question 2/program2C.c" -o "mpi/Question 2/program2C"
```

**Run:**
```bash
mpirun -np 2 "mpi/Question 2/program2C"
mpirun -np 4 "mpi/Question 2/program2C"
```

**Expected result vector:**
```text
168 204 240 276 312 348 384 420
```

### Question 2 Summary

| Program | Collective Operations | Processes |
|---|---|---|
| 2A | Scatter, Reduce | 1, 2, 4 |
| 2B | Bcast, Gather | 4 |
| 2C | Bcast, Scatter, Gather | 2, 4 |

All three programs use MPI collective communication operations to distribute data, perform parallel computations, and collect results.

# Question 3: Parallel Performance Analyzer

## 1. Project Overview

This project analyzes the performance of a parallel program using Python multiprocessing.

The selected workload is **Option 1: Sum of N Numbers**.

The program calculates the sum of numbers from 1 to N using:
- Serial execution
- Parallel execution using Python multiprocessing

The purpose is to compare execution time and evaluate parallel performance using different problem sizes and process counts.

## 2. Workload Configuration

The following problem sizes and process counts were used:

| Parameter | Values |
|---|---|
| Workload | Sum of N Numbers |
| Problem Sizes (N) | 1,000,000; 10,000,000; 100,000,000 |
| Process Counts | 1, 2, 4, 8 |
| Repetitions | 5 |
| Timing Method | `time.perf_counter()` |
| Final Measurement | Median execution time |

## 3. Project Structure

```text
PDC-A4-F23-0703/
│
├── src/
│   ├── main.py
│   ├── metrics.py
│   └── plot.py
│
├── results/
│   ├── raw_timings.csv
│   └── metrics.csv
│
├── figures/
│   ├── execution_time.png
│   ├── speedup.png
│   ├── efficiency.png
│   ├── overhead.png
│   └── performance_dashboard.png
│
├── README.md
├── requirements.txt
└── .gitignore
```

## 4. Installation and Execution

### Install Dependencies

On Ubuntu/Linux:

```bash
sudo apt update
sudo apt install python3-pandas python3-matplotlib -y
```

### Run the Programs

Generate raw timing measurements:

```bash
python3 src/main.py
```

Generate performance metrics:

```bash
python3 -c "from src.metrics import save_metrics; save_metrics()"
```

Generate performance graphs:

```bash
python3 src/plot.py
```

## 5. Performance Metrics

The metrics module calculates the following values:

| Metric | Formula |
|---|---|
| Speedup | S = T_S / T_P |
| Efficiency | E = S / p |
| Cost | C = p × T_P |
| Total Overhead | T_o = p × T_P − T_S |
| Serial Fraction | f = (1/S − 1/p) / (1 − 1/p) |

The serial fraction is undefined for p = 1, so it is reported as N/A.

## 6. Experimental Results

The following table contains median execution times in seconds.

| Problem Size | Serial Time | P=1 | P=2 | P=4 | P=8 |
|---|---:|---:|---:|---:|---:|
| 1,000,000 | 0.014083 | 0.022683 | 0.017949 | 0.017961 | 0.025845 |
| 10,000,000 | 0.157702 | 0.134676 | 0.081137 | 0.073391 | 0.076813 |
| 100,000,000 | 1.377734 | 1.046888 | 0.583257 | 0.431934 | 0.333353 |

*Note: Results are measured on the current system and may vary on other machines.*

## 7. Performance Graphs

### Execution Time

![Execution Time](figures/execution_time.png)

### Speedup

![Speedup](figures/speedup.png)

### Efficiency

![Efficiency](figures/efficiency.png)

### Total Overhead

![Overhead](figures/overhead.png)

### Combined Performance Dashboard

![Performance Dashboard](figures/performance_dashboard.png)

## 8. Performance Analysis

The experimental results show that problem size has an important effect on parallel performance. Three problem sizes were tested: 1 million, 10 million, and 100 million numbers. Each configuration was executed five times, and the median execution time was used to reduce the effect of timing variations.

For the smallest problem size of 1 million numbers, parallel execution does not provide a consistent improvement. The execution time with 8 processes is higher than the serial execution time. This happens because creating processes, distributing work, and collecting results introduces additional overhead. For small workloads, this overhead can be greater than the benefit of parallel processing.

For 10 million numbers, parallel execution performs better. The best measured execution time is approximately 0.073 seconds with 4 processes. Increasing the process count to 8 does not improve performance further. This indicates that adding more processes does not always result in faster execution.

For the largest problem size of 100 million numbers, performance improves as the process count increases. The execution time decreases from approximately 1.047 seconds with 1 process to 0.333 seconds with 8 processes. The measured speedup with 8 processes is approximately 4.13.

Efficiency also changes with problem size and process count. Higher process counts can reduce efficiency because communication, process management, and workload distribution require additional time. Negative overhead values can occur when the measured parallel execution cost is lower than the serial baseline.

Overall, the results demonstrate that parallel processing is more beneficial for larger workloads. However, scalability is limited by process-management overhead and the available computing resources. The best process count depends on the workload size and the system being used.

## 9. Conclusion

The project demonstrates how Python multiprocessing can improve the execution time of large computational workloads. It also shows that parallel performance depends on workload size, process count, execution overhead, and system resources. More processes do not always guarantee better performance.

## Technologies Used

- C
- MPI (Message Passing Interface)
- Python
- Git and GitHub

## Author

**Muhammad Burhan Raza**  
**Roll Number:** F23-0703  
**BSCS-7A**  
FAST National University of Computer and Emerging Sciences
