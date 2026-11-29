
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int x;

    MPI_Init(&argc, &argv);

    MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 4)
    {
        if (rank == 0)
            printf("Error: Run with exactly 4 processes.\n");

        MPI_Finalize();
        return 1;
    }

    if (rank == 0)
    {
        x = 42;

        if (MPI_Send(&x, 1, MPI_INT, 1, 10, MPI_COMM_WORLD) != MPI_SUCCESS)
            MPI_Abort(MPI_COMM_WORLD, 1);

        printf("Process 0: Sent %d to Process 1\n", x);
    }

    else if (rank == 1)
    {
        if (MPI_Recv(&x, 1, MPI_INT, 0, 10,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE) != MPI_SUCCESS)
            MPI_Abort(MPI_COMM_WORLD, 1);

        printf("Process 1: Received %d from Process 0\n", x);

        x = x * 2;

        if (MPI_Send(&x, 1, MPI_INT, 2, 20, MPI_COMM_WORLD) != MPI_SUCCESS)
            MPI_Abort(MPI_COMM_WORLD, 1);

        printf("Process 1: Sent %d to Process 2\n", x);
    }

    else if (rank == 2)
    {
        if (MPI_Recv(&x, 1, MPI_INT, 1, 20,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE) != MPI_SUCCESS)
            MPI_Abort(MPI_COMM_WORLD, 1);

        printf("Process 2: Received %d from Process 1\n", x);

        x = x + 10;

        if (MPI_Send(&x, 1, MPI_INT, 3, 30, MPI_COMM_WORLD) != MPI_SUCCESS)
            MPI_Abort(MPI_COMM_WORLD, 1);

        printf("Process 2: Sent %d to Process 3\n", x);
    }

    else if (rank == 3)
    {
        if (MPI_Recv(&x, 1, MPI_INT, 2, 30,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE) != MPI_SUCCESS)
            MPI_Abort(MPI_COMM_WORLD, 1);

        printf("Process 3: Received %d from Process 2\n", x);
        printf("Process 3: Final Value = %d\n", x);
    }

    MPI_Finalize();

    return 0;
}
