
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 1000000

int main(int argc, char *argv[])
{
    int rank, size;
    int *arr = NULL;
    int *local_arr;
    int chunk;
    long long local_sum = 0;
    long long global_sum = 0;
    long long expected_sum;
    double start_time, end_time;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (N % size != 0)
    {
        if (rank == 0)
            printf("Error: Number of processes must divide N equally.\n");

        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    chunk = N / size;

    local_arr = malloc(chunk * sizeof(int));

    if (rank == 0)
    {
        arr = malloc(N * sizeof(int));

        if (arr == NULL)
        {
            printf("Memory allocation failed.\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        for (int i = 0; i < N; i++)
        {
            arr[i] = i + 1;
        }
    }

    if (local_arr == NULL)
    {
        printf("Process %d: Memory allocation failed.\n", rank);
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    start_time = MPI_Wtime();

    MPI_Scatter(
        arr, chunk, MPI_INT,
        local_arr, chunk, MPI_INT,
        0, MPI_COMM_WORLD
    );

    for (int i = 0; i < chunk; i++)
    {
        local_sum += local_arr[i];
    }

    MPI_Reduce(
        &local_sum, &global_sum,
        1, MPI_LONG_LONG_INT,
        MPI_SUM, 0, MPI_COMM_WORLD
    );

    end_time = MPI_Wtime();

    if (rank == 0)
    {
        expected_sum = (long long)N * (N + 1) / 2;

        printf("Number of processes: %d\n", size);
        printf("Calculated sum: %lld\n", global_sum);
        printf("Expected sum: %lld\n", expected_sum);

        if (global_sum == expected_sum)
            printf("Verification: PASS\n");
        else
            printf("Verification: FAIL\n");

        printf("Parallel execution time: %.6f seconds\n",
               end_time - start_time);
    }

    free(local_arr);

    if (rank == 0)
        free(arr);

    MPI_Finalize();

    return 0;
}
