#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <algorithm>

int main() {
    // Tamaños a evaluar
    for (int n = 100; n <= 1000; n += 100) {
        std::cout << "\n--- Tamaño n = " << n << " ---\n";

        // Reservar matrices
        std::vector<std::vector<double>> A(n, std::vector<double>(n));
        std::vector<std::vector<double>> B(n, std::vector<double>(n));
        std::vector<std::vector<double>> C(n, std::vector<double>(n, 0.0));

        // Inicializar A y B
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                A[i][j] = (rand() % 10) / 10.0;
                B[i][j] = (rand() % 10) / 10.0;
            }
        }

        // Tamaño del bloque (ajústalo para tu CPU/caché)
        int blockSize = 64; // por ejemplo 32, 64 o 128

        auto start = std::chrono::high_resolution_clock::now();

        // Multiplicación por bloques (6 bucles)
        for (int ii = 0; ii < n; ii += blockSize) {
            for (int jj = 0; jj < n; jj += blockSize) {
                for (int kk = 0; kk < n; kk += blockSize) {
                    int iMax = std::min(ii + blockSize, n);
                    int jMax = std::min(jj + blockSize, n);
                    int kMax = std::min(kk + blockSize, n);
                    for (int i = ii; i < iMax; i++) {
                        for (int j = jj; j < jMax; j++) {
                            double sum = C[i][j];
                            for (int k = kk; k < kMax; k++) {
                                sum += A[i][k] * B[k][j];
                            }
                            C[i][j] = sum;
                        }
                    }
                }
            }
        }

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;
        std::cout << "Tiempo (bloques): " << elapsed.count() << " s\n";
    }

    return 0;
}