#include <iostream>
#include <string_view>
#include <vector>
#include <array>
#include <span>
#include <algorithm>
#include <optional>

// Cuenta palabras separadas por espacios
int contarPalabras(std::string_view texto) {
    int cuenta = 0;
    bool enPalabra = false;

    for (char c : texto) {
        if (c != ' ') {
            if (!enPalabra) {      // pasamos de espacio a letra: palabra nueva
                ++cuenta;
                enPalabra = true;
            }
        } else {
            enPalabra = false;
        }
    }
    return cuenta;
}

// Devuelve el máximo, o nullopt si no hay datos
std::optional<int> maximo(std::span<const int> datos) {
    if (datos.empty()) return std::nullopt;
    return *std::max_element(datos.begin(), datos.end());
}

int main() {
    // ---------- contarPalabras ----------
    std::cout << "Palabras: " << contarPalabras("  C++ moderno   es genial  ") << '\n';
    std::cout << "Palabras (vacío): " << contarPalabras("") << '\n';

    // ---------- maximo ----------
    std::vector<int> vec{4, 8, 15, 16, 23, 42};
    std::array<int, 4> arr{7, 3, 9, 1};

    std::cout << "Máximo vector: " << *maximo(vec) << '\n';
    std::cout << "Máximo array: " << *maximo(arr) << '\n';

    // Solo una parte del vector, sin copiar
    std::span<const int> vista(vec);
    std::cout << "Máximo de 3 del medio: " << *maximo(vista.subspan(1, 3)) << '\n';

    // Caso borde: span vacío
    if (auto m = maximo(std::span<const int>{}); !m) {
        std::cout << "Máximo de span vacío: no hay datos\n";
    }
}