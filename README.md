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

## Q2: MPI Collective Operations

**Status:** Pending

This section will contain the three MPI collective operation programs.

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
