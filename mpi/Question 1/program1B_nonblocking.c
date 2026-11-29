
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int next, prev;
    int sent, received;

    MPI_Request request[2];

    MPI_Init(&argc, &argv);

    MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    next = (rank + 1) % size;
    prev = (rank - 1 + size) % size;

    sent = rank;

    // Start receiving from previous process
    if (MPI_Irecv(&received, 1, MPI_INT, prev, 100,
                  MPI_COMM_WORLD, &request[0]) != MPI_SUCCESS)
        MPI_Abort(MPI_COMM_WORLD, 1);

    // Start sending to next process
    if (MPI_Isend(&sent, 1, MPI_INT, next, 100,
                  MPI_COMM_WORLD, &request[1]) != MPI_SUCCESS)
        MPI_Abort(MPI_COMM_WORLD, 1);

    // Wait for both communication operations
    if (MPI_Waitall(2, request, MPI_STATUSES_IGNORE) != MPI_SUCCESS)
        MPI_Abort(MPI_COMM_WORLD, 1);

    printf("Process %d: sent %d to P%d, received %d from P%d\n",
           rank, sent, next, received, prev);

    MPI_Finalize();

    return 0;
}
