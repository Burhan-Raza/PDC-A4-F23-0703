
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int local_data[100];
    int recv_buf[100];

    MPI_Init(&argc, &argv);

    MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size > 100)
    {
        if (rank == 0)
            printf("Maximum 100 processes allowed.\n");

        MPI_Finalize();
        return 1;
    }

    // Initialize local data and receive buffer
    for (int i = 0; i < size; i++)
    {
        local_data[i] = rank * 10 + i;
        recv_buf[i] = -1;
    }

    // Exchange data with every other process
    for (int j = 0; j < size; j++)
    {
        if (j != rank)
        {
            if (rank < j)
            {
                // Lower rank sends first
                if (MPI_Send(&local_data[j], 1, MPI_INT,
                             j, 200, MPI_COMM_WORLD) != MPI_SUCCESS)
                    MPI_Abort(MPI_COMM_WORLD, 1);

                // Then receives data
                if (MPI_Recv(&recv_buf[j], 1, MPI_INT,
                             j, 200, MPI_COMM_WORLD,
                             MPI_STATUS_IGNORE) != MPI_SUCCESS)
                    MPI_Abort(MPI_COMM_WORLD, 1);
            }
            else
            {
                // Higher rank receives first
                if (MPI_Recv(&recv_buf[j], 1, MPI_INT,
                             j, 200, MPI_COMM_WORLD,
                             MPI_STATUS_IGNORE) != MPI_SUCCESS)
                    MPI_Abort(MPI_COMM_WORLD, 1);

                // Then sends data
                if (MPI_Send(&local_data[j], 1, MPI_INT,
                             j, 200, MPI_COMM_WORLD) != MPI_SUCCESS)
                    MPI_Abort(MPI_COMM_WORLD, 1);
            }
        }
    }

    // Print received data
    printf("Process %d: recv_buf = ", rank);

    for (int i = 0; i < size; i++)
    {
        printf("%d ", recv_buf[i]);
    }

    printf("\n");

    MPI_Finalize();

    return 0;
}
