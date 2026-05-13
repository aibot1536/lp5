%%writefile matrix_mul.cu
#include <bits/stdc++.h>
#include <cuda_runtime.h>

using namespace std;

#define checkCudaErrors(call)                                         \
    do {                                                              \
        cudaError_t err = call;                                       \
        if (err != cudaSuccess) {                                     \
            printf("CUDA error at %s:%d: %s\n", __FILE__, __LINE__,  \
                   cudaGetErrorString(err));                          \
            exit(EXIT_FAILURE);                                       \
        }                                                             \
    } while (0)

__global__ void multiply(int* A, int* B, int* C, int size) {
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;
    if (row < size && col < size) {
        int sum = 0;
        for (int i = 0; i < size; i++)
            sum += A[row * size + i] * B[i * size + col];
        C[row * size + col] = sum;
    }
}

void initialize(int* matrix, int size) {
    for (int i = 0; i < size * size; i++)
        matrix[i] = rand() % 10;
}

void print(int* matrix, int size) {
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++)
            cout << matrix[row * size + col] << " ";
        cout << endl;
    }
    cout << endl;
}

int main() {
    srand(time(0));

    int N = 4;
    size_t matrixBytes = N * N * sizeof(int);

    int* h_A = new int[N * N];
    int* h_B = new int[N * N];
    int* h_C = new int[N * N];

    initialize(h_A, N);
    initialize(h_B, N);

    cout << "Matrix A:" << endl; print(h_A, N);
    cout << "Matrix B:" << endl; print(h_B, N);

    int *d_A, *d_B, *d_C;
    checkCudaErrors(cudaMalloc(&d_A, matrixBytes));
    checkCudaErrors(cudaMalloc(&d_B, matrixBytes));
    checkCudaErrors(cudaMalloc(&d_C, matrixBytes));

    checkCudaErrors(cudaMemcpy(d_A, h_A, matrixBytes, cudaMemcpyHostToDevice));
    checkCudaErrors(cudaMemcpy(d_B, h_B, matrixBytes, cudaMemcpyHostToDevice));

    int THREADS = 16;
    dim3 threadsPerBlock(THREADS, THREADS);
    dim3 blocksPerGrid((N + THREADS - 1) / THREADS, (N + THREADS - 1) / THREADS);

    multiply<<<blocksPerGrid, threadsPerBlock>>>(d_A, d_B, d_C, N);
    checkCudaErrors(cudaGetLastError());
    checkCudaErrors(cudaDeviceSynchronize());

    checkCudaErrors(cudaMemcpy(h_C, d_C, matrixBytes, cudaMemcpyDeviceToHost));

    cout << "Result Matrix C (A x B):" << endl; print(h_C, N);

    delete[] h_A; delete[] h_B; delete[] h_C;
    checkCudaErrors(cudaFree(d_A));
    checkCudaErrors(cudaFree(d_B));
    checkCudaErrors(cudaFree(d_C));

    return 0;
}



// !nvcc matrix_mul.cu -o myexe && ./myexe