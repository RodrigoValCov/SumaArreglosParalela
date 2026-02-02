#include <iostream>
#include <omp.h>
#include <cstdlib>
#include <ctime>

#define N 1000
#define MOSTRAR 10
#define CHUNK 100

void imprimeArreglo(const float* arr, int n, const char* nombre) {
    std::cout << "\n" << nombre << " (primeros " << MOSTRAR << "): ";
    for (int i = 0; i < MOSTRAR && i < n; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

int main() {
    std::cout << "===== Suma de Arreglos en Paralelo (OpenMP) =====\n";

    float A[N], B[N], R[N];

    // Semilla para valores aleatorios
    srand((unsigned)time(NULL));

    // Llenar arreglos con valores aleatorios
    for (int i = 0; i < N; i++) {
        A[i] = (float)(rand() % 100);   // 0 a 99
        B[i] = (float)(rand() % 100);   // 0 a 99
        R[i] = 0;
    }

    int pedazos = CHUNK;

    // Medición de tiempo
    double inicio = omp_get_wtime();

    // For paralelo
#pragma omp parallel for shared(A,B,R,pedazos) schedule(static, pedazos)
    for (int i = 0; i < N; i++) {
        R[i] = A[i] + B[i];
    }

    double fin = omp_get_wtime();

    // Mostrar info
    std::cout << "\nElementos: " << N;
    std::cout << "\nHilos utilizados: " << omp_get_max_threads();
    std::cout << "\nTiempo de ejecucion: " << (fin - inicio) << " segundos\n";

    // Imprimir parte de arreglos
    imprimeArreglo(A, N, "Arreglo A");
    imprimeArreglo(B, N, "Arreglo B");
    imprimeArreglo(R, N, "Arreglo R (resultado)");

    // Validación rápida
    std::cout << "\nValidacion: R[0] = A[0] + B[0] => "
        << R[0] << " = " << A[0] << " + " << B[0] << "\n";

    return 0;
}
