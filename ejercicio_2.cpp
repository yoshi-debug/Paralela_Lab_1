#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>

int main() {
    // Recorremos tamaños de 100 a 1000 en pasos de 100
    for (int n = 100; n <= 1000; n += 100) {
        std::cout << "\n--- Tamaño n = " << n << " ---\n";

        // Reservar memoria para las matrices
        std::vector<std::vector<double>> A(n, std::vector<double>(n));
        std::vector<std::vector<double>> B(n, std::vector<double>(n));
        std::vector<std::vector<double>> C(n, std::vector<double>(n, 0.0));

        // Inicializar A y B con valores sencillos
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                A[i][j] = (rand() % 10) / 10.0;
                B[i][j] = (rand() % 10) / 10.0;
            }
        }

        // Medir tiempo de multiplicación
        auto start = std::chrono::high_resolution_clock::now();

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                double sum = 0.0;
                for (int k = 0; k < n; k++) {
                    sum += A[i][k] * B[k][j];
                }
                C[i][j] = sum;
            }
        }

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = end - start;

        std::cout << "Tiempo: " << elapsed.count() << " s\n";
    }

    return 0;
}
