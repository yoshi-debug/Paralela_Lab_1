#include <iostream>
#include <vector>
#include <chrono>

const int MAX = 2000; // puedes variar esto para ver efectos en caché

int main() {
    static double A[MAX][MAX];
    static double x[MAX];
    static double y[MAX];

    // Inicializamos A y x
    for (int i = 0; i < MAX; i++) {
        x[i] = 1.0;
        for (int j = 0; j < MAX; j++) {
            A[i][j] = 1.0; // cualquier valor
        }
    }

    // Primer par de bucles
    for (int i = 0; i < MAX; i++) y[i] = 0.0;

    auto start1 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            y[i] += A[i][j] * x[j];
        }
    }
    auto end1 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed1 = end1 - start1;

    std::cout << "Tiempo primer par de bucles: " << elapsed1.count() << " s\n";

    // Segundo par de bucles
    for (int i = 0; i < MAX; i++) y[i] = 0.0;

    auto start2 = std::chrono::high_resolution_clock::now();
    for (int j = 0; j < MAX; j++) {
        for (int i = 0; i < MAX; i++) {
            y[i] += A[i][j] * x[j];
        }
    }
    auto end2 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed2 = end2 - start2;

    std::cout << "Tiempo segundo par de bucles: " << elapsed2.count() << " s\n";

    return 0;
}
