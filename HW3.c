#include <mpi.h>
#include<stdio.h>
#include<stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <time.h>

#include <time.h>
/*
 Name: Joshua Asuru
 Email: jcasuru@crimson.ua.edu
 Course Section: CS 481 or CS 581
 Homework #:2
 Instructions to compile the program: gcc HW3.c -o HW3 -I"C:\Program Files (x86)\Microsoft SDKs\MPI\Include" -L"C:\Program Files (x86)\Microsoft SDKs\MPI\Lib\x64" -lmsmpi
 Instructions to run the program: mpiexec -n processcount HW3
 Operating System: Windows 11
 System Type: 64-bit operating system, x64-based processor
 RAM: 32 GiG
 Processor: Intel(R) Core(TM) Ultra 7 258V
 Device Name: HP OmniBook X
*/

short **allocarray(int P, int Q) {
    int i;
    short *p, **a;

    p = (short *)malloc(P * Q * sizeof(short));
    a = (short **)malloc(P * sizeof(short*));

    if (p == NULL || a == NULL)
        printf("Error allocating memory\n");

    for (i = 0; i < P; i++)
        a[i] = &p[i * Q];

    return a;
}

void freearray(short **a) {
    free(a[0]);   
    free(a);      
}

void initarray(short **twoDArr, int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (i == 0 || j == 0 || i == (r - 1) || j == (c - 1)) {
                twoDArr[i][j] = 0;
            } else {
                twoDArr[i][j] = rand() % 2;
            }
        }
    }
}

void copyArr(short **twoDArrA, short **twoDArrB, int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (i == 0 || j == 0 || i == (r - 1) || j == (c - 1)) {
                twoDArrB[i][j] = 0;
            } else {
                twoDArrB[i][j] = twoDArrA[i][j];
            }
        }
    }
}

int main(int argc, char* argv[]){
    //srand(42);
    int rank,size, boardSize, maxGen, local_Row_Ct, local_Col_Ct, localChgCt;
    short **local_Cur, **local_Old, **cur, **old;
    bool done = false;
    // printf("BOMBA\n");
    MPI_Init(&argc, &argv);
	MPI_Comm_size(MPI_COMM_WORLD, &size);
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Barrier(MPI_COMM_WORLD);  /*synchronize all processes*/
    double mytime = MPI_Wtime();  /*get time just before work section */
    if(argc != 4){
        MPI_Abort(MPI_COMM_WORLD,-1);
    }
    //code gioes here
    boardSize = atoi(argv[1]);
    maxGen = atoi(argv[2]);
    int rowSize = boardSize;
    boardSize += 2;

    if(rank == 0){
        cur = allocarray(boardSize, boardSize);
        old = allocarray(boardSize, boardSize);
        initarray(cur, boardSize, boardSize);
        copyArr(cur, old, boardSize, boardSize);
        local_Row_Ct = (rowSize / size) + 1;
        local_Cur = allocarray((local_Row_Ct+1), boardSize);
        local_Old = allocarray((local_Row_Ct+1), boardSize);
        if(size == 1){
            for(int k = 0; k < boardSize; k++){
                local_Cur[local_Row_Ct][k] = 0;
                local_Old[local_Row_Ct][k] = 0;
            }
        }
        int displacements[size];
        int count_sends[size];
        int recv_count = ((rowSize / size) + 2) * boardSize;
        for (int i = 0; i < size;i++){
            if(i== 0 ){
                count_sends[i] = local_Row_Ct * boardSize;
                displacements[i] = 0;
            }
            else{
                if(i == (size-1)){
                    count_sends[i] = local_Row_Ct * boardSize;
                }
                else{
                    count_sends[i] = (rowSize / size) * boardSize;
                }
                
                // displacements[i] = ((i-1) * ((rowSize / size) * boardSize)) + (local_Row_Ct * boardSize);
                displacements[i] = displacements[i-1] + count_sends[i-1];
            }
            
        }

        int r = boardSize;
        int c = boardSize;
        // printf("MATRIX BEFOREEE:\n");
        // for (int j = 1; j < r - 1;j++){
        //     for (int k = 1; k < c - 1;k++){
        //         printf("%hd, ", cur[j][k]);
        //     }
        //     if(j % (rowSize/size) == 0)
        //         printf("PROCESS BLOCK BREAK\n");
        //     printf("\n");
        // }

        MPI_Scatterv(cur[0],count_sends, displacements,MPI_SHORT,local_Cur[0],recv_count, MPI_SHORT,0,MPI_COMM_WORLD);
        MPI_Scatterv(old[0],count_sends, displacements,MPI_SHORT,local_Old[0],recv_count, MPI_SHORT,0,MPI_COMM_WORLD);
        
        
    }
    else if(rank == size-1 && size > 1){
        local_Row_Ct = (rowSize / size) + 1;
        int recv_count = ((rowSize / size) + 2) * boardSize;
        local_Cur = allocarray((local_Row_Ct + 1), boardSize);
        local_Old = allocarray((local_Row_Ct + 1), boardSize);
        MPI_Scatterv(NULL, NULL, NULL,MPI_SHORT,local_Cur[1], recv_count, MPI_SHORT, 0, MPI_COMM_WORLD);
        MPI_Scatterv(NULL, NULL, NULL,MPI_SHORT,local_Old[1], recv_count, MPI_SHORT, 0, MPI_COMM_WORLD);
    }
    else{
        local_Row_Ct = (rowSize / size) ;
        int recv_count = ((rowSize / size) + 2) * boardSize;
        local_Cur = allocarray((local_Row_Ct + 2), boardSize);
        local_Old = allocarray((local_Row_Ct + 2), boardSize);
        MPI_Scatterv(NULL, NULL, NULL,MPI_SHORT,local_Cur[1], recv_count, MPI_SHORT, 0, MPI_COMM_WORLD);
        MPI_Scatterv(NULL, NULL, NULL,MPI_SHORT,local_Old[1], recv_count, MPI_SHORT, 0, MPI_COMM_WORLD);
    }

    //gameol here
    // Exchange with right neighbor
    int leftNeighbor  = (rank > 0)      ? rank-1 : MPI_PROC_NULL;
    int rightNeighbor = (rank < size-1) ? rank+1 : MPI_PROC_NULL;
    // if(size==1){
    //     leftNeighbor = rank;
    //     rightNeighbor = rank;
    // }
    //int lastRealRow   = (rank == 0)     ? local_Row_Ct - 1 : local_Row_Ct;
    //int lastRealRow = (rank == 0 && size > 1) ? local_Row_Ct - 1 : local_Row_Ct;
    // int lastRealRow = ((rank == size-1 || ) && size > 1) ? local_Row_Ct : local_Row_Ct - 1;
    int lastRealRow;
    if(size == 1)
        lastRealRow = local_Row_Ct - 1;  // only process, acts like rank 0
    else if(rank == 0 || rank == size-1)
        lastRealRow = local_Row_Ct - 1;  // first process and last process
    else
        lastRealRow = local_Row_Ct;      // middle and last processes

    // All ranks call both simultaneously — MPI_PROC_NULL skips boundary ranks
    if(size > 1){
        MPI_Sendrecv(local_Cur[lastRealRow], boardSize, MPI_SHORT, rightNeighbor, 0,
                    local_Cur[0],           boardSize, MPI_SHORT, leftNeighbor,  0,
                    MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        MPI_Sendrecv(local_Cur[1],    boardSize, MPI_SHORT, leftNeighbor,  1,
                    local_Cur[lastRealRow+1],boardSize, MPI_SHORT, rightNeighbor, 1,
                    MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        MPI_Sendrecv(local_Old[lastRealRow], boardSize, MPI_SHORT, rightNeighbor, 0,
                    local_Old[0],           boardSize, MPI_SHORT, leftNeighbor,  0,
                    MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        MPI_Sendrecv(local_Old[1], boardSize, MPI_SHORT, leftNeighbor, 1,
                     local_Old[lastRealRow + 1], boardSize, MPI_SHORT, rightNeighbor, 1,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }
        int ir, ic;
        ir = (rowSize / size) + 2;
        ic = boardSize;
        for (int l = 0; l < maxGen && done == false; l++)
        {
            int chngeCt = 0;
            localChgCt = 0;
            for (int i = 1; i < ir - 1; i++)
            {
                // int neighborSum = 0;
                // neighborSum += local_Cur[i-1][0] + local_Cur[i-1][1] + local_Cur[i-1][2];
                // neighborSum += local_Cur[i][0] + local_Cur[i][2];
                // neighborSum += local_Cur[i+1][0] + local_Cur[i+1][1] + local_Cur[i+1][2];
                for (int j = 1; j < ic - 1; j++)
                {
                    int neighborSum = 0;
                    neighborSum += local_Cur[i - 1][j - 1] + local_Cur[i - 1][j] + local_Cur[i - 1][j + 1];
                    neighborSum += local_Cur[i][j - 1] + local_Cur[i][j + 1];
                    neighborSum += local_Cur[i + 1][j - 1] + local_Cur[i + 1][j] + local_Cur[i + 1][j + 1];
                    if (local_Cur[i][j] == 1)
                    {
                        if (neighborSum >= 4 || neighborSum <= 1)
                        {
                            local_Old[i][j] = 0;
                            ++localChgCt;
                        }
                        else
                        {
                            local_Old[i][j] = 1;
                        }
                    }
                    else
                    {
                        if (neighborSum == 3)
                        {
                            local_Old[i][j] = 1;
                            ++localChgCt;
                        }
                        else
                        {
                            local_Old[i][j] = 0;
                        }
                    }

                    // if (j + 1 < ic - 1) {
                    //     int nj = j + 1;
                    //     neighborSum = 0;
                    //     neighborSum  = local_Cur[i-1][nj-1] + local_Cur[i-1][nj] + local_Cur[i-1][nj+1];
                    //     neighborSum += local_Cur[i  ][nj-1]                 + local_Cur[i  ][nj+1];
                    //     neighborSum += local_Cur[i+1][nj-1] + local_Cur[i+1][nj] + local_Cur[i+1][nj+1];
                    // }
                }
            }

            MPI_Allreduce(&localChgCt, &chngeCt, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);
            if (chngeCt == 0)
            {
                done = true;
            }

            for (int k = 0; k < ir; k++)
            {
                local_Old[k][0] = 0;
                local_Old[k][ic - 1] = 0;
            }
            for (int k = 0; k < ic; k++)
            {
                local_Old[0][k] = 0;
                local_Old[ir - 1][k] = 0;
            }

            short **temp = local_Old;
            local_Old = local_Cur;
            local_Cur = temp;
            if (done == true)
                continue;
            if(size > 1){
                MPI_Sendrecv(local_Cur[lastRealRow], boardSize, MPI_SHORT, rightNeighbor, 0,
                            local_Cur[0], boardSize, MPI_SHORT, leftNeighbor, 0,
                            MPI_COMM_WORLD, MPI_STATUS_IGNORE);

                MPI_Sendrecv(local_Cur[1], boardSize, MPI_SHORT, leftNeighbor, 1,
                            local_Cur[lastRealRow + 1], boardSize, MPI_SHORT, rightNeighbor, 1,
                            MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            }
        }

    if(rank == 0){
        //int row = (rowSize/size) + 2;
        //printf("row::: %d\n", row);
        //int col = boardSize;
        // printf("CHECKING THAT NEIGHBOR SWITCH HOE!!!!\n");
        // for (int i = 0; i < row;i++){
        //     for (int j = 0; j < col;j++){
        //         printf("%hd, ", local_Old[i][j]);
        //     }
        //     printf("\n");
        // }

        short **combined_rseult = allocarray(boardSize, boardSize);
        int recvCt = (boardSize * boardSize);

        int displacements[size];
        int count_recvs[size];
        int ctSend = ((rowSize/size) + 1) * boardSize;
        for (int i = 0; i < size;i++){
            if(i== 0 ){
                count_recvs[i] = ((rowSize/size) + 1) * boardSize;
                displacements[i] = 0;
            }
            else{
                if(i == (size-1)){
                    count_recvs[i] = ((rowSize/size) + 1) * boardSize;
                }
                else{
                    count_recvs[i] = (rowSize / size) * boardSize;
                }
                
                // displacements[i] = ((i-1) * ((rowSize / size) * boardSize)) + (local_Row_Ct * boardSize);
                displacements[i] = displacements[i-1] + count_recvs[i-1];
            }
            
        }
        // MPI_Gatherv(local_Cur[0],ctSend,MPI_SHORT,combined_rseult[0],count_recvs, displacements, MPI_SHORT,0,MPI_COMM_WORLD);
        MPI_Gatherv(local_Cur[0],ctSend,MPI_SHORT,combined_rseult[0],count_recvs, displacements, MPI_SHORT,0,MPI_COMM_WORLD);
        int r = boardSize;
        int c = boardSize;
        // printf("Matrix AFTERRRR\n");
        // for (int j = 1; j < r - 1;j++){
        //     for (int k = 1; k < c - 1;k++){
        //         printf("%hd, ", combined_rseult[j][k]);
        //     }
        //     printf("\n");
        // }
        FILE *outputfile;
        const char *file = argv[3];
        outputfile = fopen(file, "w");
        if(outputfile == NULL){
            printf("error file not opened");
            MPI_Abort(MPI_COMM_WORLD, 1);
            return 1;
        }
        //int r = boardSize;
        //int c = boardSize;
        //printf("Matrix AFTERRRR\n");
        for (int j = 1; j < r - 1;j++){
            for (int k = 1; k < c - 1;k++){
                fprintf(outputfile,"%hd, ", combined_rseult[j][k]);
            }
            fprintf(outputfile,"\n");
        }
         
    }
    else if(rank == size-1 && size > 1){
        int ctSend = ((rowSize/size) + 1) * boardSize;
        //MPI_Gatherv(local_Cur[1],ctSend,MPI_SHORT,NULL,NULL, NULL, MPI_SHORT,0,MPI_COMM_WORLD);
        MPI_Gatherv(local_Cur[1],ctSend,MPI_SHORT,NULL,NULL, NULL, MPI_SHORT,0,MPI_COMM_WORLD);
    }
    else{
        int ctSend = (rowSize/size) * boardSize;
        //MPI_Gatherv(local_Cur[1],ctSend,MPI_SHORT,NULL,NULL, NULL, MPI_SHORT,0,MPI_COMM_WORLD);
        MPI_Gatherv(local_Cur[1],ctSend,MPI_SHORT,NULL,NULL, NULL, MPI_SHORT,0,MPI_COMM_WORLD);
    }

    mytime = MPI_Wtime() - mytime;
    double maxtime=0.0;
    MPI_Reduce(&mytime, &maxtime, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
    if(rank==0){
        printf("MAX TIME FOR %d processes IS: %lf",size, maxtime);
    }
    free(local_Cur);
    free(local_Old);
    if(rank == 0){
        free(cur);
        free(old);
    }
    MPI_Finalize();
    
    return 0;
}
