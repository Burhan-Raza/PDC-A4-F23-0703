
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int isPrime(int n)
{
    if (n < 2)
        return 0;

    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return 0;
    }

    return 1;
}

int main(int argc, char *argv[])
{
    int rank, size;
    int range[2];
    int a, b;
    int chunk;
    int start, end;
    int local_count = 0;
    int *counts = NULL;
    int total = 0;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0)
    {
        if (argc != 3)
        {
            printf("Usage: mpirun -np 4 ./program2B <a> <b>\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        range[0] = atoi(argv[1]);
        range[1] = atoi(argv[2]);

        if (range[0] > range[1])
        {
            printf("Error: a must be less than or equal to b.\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    MPI_Bcast(range, 2, MPI_INT, 0, MPI_COMM_WORLD);

    a = range[0];
    b = range[1];

    chunk = (b - a + 1) / size;

    start = a + rank * chunk;

    if (rank == size - 1)
        end = b;
    else
        end = start + chunk - 1;

    for (int i = start; i <= end; i++)
    {
        if (isPrime(i))
            local_count++;
    }

    if (rank == 0)
    {
        counts = malloc(size * sizeof(int));

        if (counts == NULL)
        {
            printf("Memory allocation failed.\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    MPI_Gather(
        &local_count, 1, MPI_INT,
        counts, 1, MPI_INT,
        0, MPI_COMM_WORLD
    );

    if (rank == 0)
    {
        for (int i = 0; i < size; i++)
        {
            printf("Process %d prime count: %d\n", i, counts[i]);
            total += counts[i];
        }

        printf("Total primes between %d and %d: %d\n",
               a, b, total);

        free(counts);
    }

    MPI_Finalize();

    return 0;
}
