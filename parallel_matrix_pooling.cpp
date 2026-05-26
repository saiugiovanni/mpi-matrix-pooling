#include <mpi.h>
#include <fstream>
#include <iostream>
#include <limits> //optional helper header
#include "Matrix.h"

double matrix_max(const Matrix & M){
	//--------YOUR matrix_max CODE BEGINS HERE (optional helper function)---------
	// No std::cout can be used in the code you will upload
    double max_matrix = M(0,0); // I initialise the max_matrix which contains the max element to the element of M in position 0,0
    for ( std::size_t i=0; i<M.getNrows(); ++i){ // I loop over the rows
        for ( std::size_t j=0; j<M.getNcols(); ++j){ // I loop over the columns
            if (M.getElem(i,j) > max_matrix)  // If the current element of M is greater than max_matrix I update it
                max_matrix = M.getElem(i,j);
        }
    }
    return max_matrix;
	//---------YOUR matrix_max CODE ENDS HERE (optional helper function)----------
}

int main(int argc, char *argv[]) {

	//Init
	MPI_Init (&argc, &argv);
	int rank (0), size (0);
	MPI_Comm_rank (MPI_COMM_WORLD, &rank);
	MPI_Comm_size (MPI_COMM_WORLD, &size);

	//Read from file
	Matrix M(0,0), result(0,0);
    unsigned size_matrix = 0;
    if (rank == 0){
		std::string filename = argv[1];
		std::ifstream ifs(filename);
		M.read(ifs);
		M.getMajor() == "row-major" ? result.setDim(size,1) : result.setDim(1,size);
        size_matrix = M.getNrows(); // Since the matrix is nxn its dimension is equal to the rows size ( or column size )
	}

	//Max Pooling
	//---------YOUR MAX POOLING CODE BEGINS HERE------------------
	// No std::cout can be used in the code you will upload

    MPI_Bcast (&size_matrix, 1, MPI_UNSIGNED, 0, MPI_COMM_WORLD); // I broadcast the matrix dimension
    unsigned local_size = size_matrix/size; // I store the local_size as the size of the matrix over the size given in input
    Matrix local_matrix(0,0); // I initialise the local matrix
   if( M.getMajor()=="row-major") {
         local_matrix.setDim(local_size, size_matrix); // If in row-major local_matrix= local_size x size_matrix
    }else{
        local_matrix.setDim(size_matrix,local_size) ; // If in col-major local_matrix= size_matrix x local_size
    }

    MPI_Scatter (M.data(), local_size*size_matrix, MPI_DOUBLE, local_matrix.data() , local_size*size_matrix , MPI_DOUBLE, 0, MPI_COMM_WORLD);
    double local_result = matrix_max(local_matrix);
    MPI_Gather (&local_result,1, MPI_DOUBLE, result.data(), 1, MPI_DOUBLE,0,MPI_COMM_WORLD);

	//---------YOUR MAX POOLING CODE ENDS HERE---------------------

	//Output
	if(rank==0){
		// These are the only 2 std::cout allowed
		std::cout<<"Input matrix is:"<<std::endl;
		M.print()<<std::endl;
		std::cout<<"Max pooling gives: "<<std::endl;
		result.print();
	}

	//Finalize
	MPI_Finalize ();

	return 0;
}

