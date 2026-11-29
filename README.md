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

## Q3: Parallel Performance Analyzer

**Status:** Pending

This section will contain the serial and parallel workload implementations, performance metrics, timing results, and graphs.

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
