
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int next, prev;
    int sent, received;

    MPI_Init(&argc, &argv);

    MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    next = (rank + 1) % size;
    prev = (rank - 1 + size) % size;

    sent = rank;

    if (rank % 2 == 0)
    {
        // Even processes send first
        if (MPI_Send(&sent, 1, MPI_INT, next, 100,
                     MPI_COMM_WORLD) != MPI_SUCCESS)
            MPI_Abort(MPI_COMM_WORLD, 1);

        // Then receive from previous process
        if (MPI_Recv(&received, 1, MPI_INT, prev, 100,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE) != MPI_SUCCESS)
            MPI_Abort(MPI_COMM_WORLD, 1);
    }
    else
    {
        // Odd processes receive first
        if (MPI_Recv(&received, 1, MPI_INT, prev, 100,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE) != MPI_SUCCESS)
            MPI_Abort(MPI_COMM_WORLD, 1);

        // Then send to next process
        if (MPI_Send(&sent, 1, MPI_INT, next, 100,
                     MPI_COMM_WORLD) != MPI_SUCCESS)
            MPI_Abort(MPI_COMM_WORLD, 1);
    }

    printf("Process %d: sent %d to P%d, received %d from P%d\n",
           rank, sent, next, received, prev);

    MPI_Finalize();

    return 0;
}
