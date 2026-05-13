%%writefile vector_add.cu
#include <bits/stdc++.h>
#include <cuda_runtime.h>

using namespace std;

#define checkCudaErrors(call)                                         \
    do {                                                              \
        cudaError_t err = call;                                       \
        if (err != cudaSuccess) {                                     \
            fprintf(stderr, "CUDA error at %s:%d: %s\n",             \
                    __FILE__, __LINE__, cudaGetErrorString(err));     \
            exit(EXIT_FAILURE);                                       \
        }                                                             \
    } while (0)

__global__ void add(int* A, int* B, int* C, int size) {
    int tid = blockIdx.x * blockDim.x + threadIdx.x;
    if (tid < size)
        C[tid] = A[tid] + B[tid];
}

void initialize(int* vec, int size) {
    for (int i = 0; i < size; i++)
        vec[i] = rand() % 10;
}

void print(int* vec, int size) {
    for (int i = 0; i < size; i++)
        cout << vec[i] << " ";
    cout << endl;
}

int main() {
    srand(time(0));

    int N = 10;
    size_t vectorBytes = N * sizeof(int);

    int *h_A = new int[N];
    int *h_B = new int[N];
    int *h_C = new int[N];

    initialize(h_A, N);
    initialize(h_B, N);

    cout << "Vector A: "; print(h_A, N);
    cout << "Vector B: "; print(h_B, N);

    int *d_X, *d_Y, *d_Z;
    checkCudaErrors(cudaMalloc(&d_X, vectorBytes));
    checkCudaErrors(cudaMalloc(&d_Y, vectorBytes));
    checkCudaErrors(cudaMalloc(&d_Z, vectorBytes));

    checkCudaErrors(cudaMemcpy(d_X, h_A, vectorBytes, cudaMemcpyHostToDevice));
    checkCudaErrors(cudaMemcpy(d_Y, h_B, vectorBytes, cudaMemcpyHostToDevice));

    int threadsPerBlock = 256;
    int blocksPerGrid   = (N + threadsPerBlock - 1) / threadsPerBlock;

    add<<<blocksPerGrid, threadsPerBlock>>>(d_X, d_Y, d_Z, N);
    checkCudaErrors(cudaGetLastError());
    checkCudaErrors(cudaDeviceSynchronize());

    checkCudaErrors(cudaMemcpy(h_C, d_Z, vectorBytes, cudaMemcpyDeviceToHost));

    cout << "Result C : "; print(h_C, N);

    delete[] h_A; delete[] h_B; delete[] h_C;
    checkCudaErrors(cudaFree(d_X));
    checkCudaErrors(cudaFree(d_Y));
    checkCudaErrors(cudaFree(d_Z));

    return 0;
}




// !nvcc vector_add.cu -o myexe && ./myexe