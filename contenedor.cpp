#include <iostream>
#include <vector>
#include <array>
#include <concepts>

// Un Contenedor debe tener begin() y end()
template<typename T>
concept Contenedor = requires(T t) {
    t.begin();
    t.end();
};

// Suma todos los elementos de cualquier contenedor
template<Contenedor C>
auto sumaTotal(const C& c) {
    typename C::value_type suma{};   // inicia en 0 del tipo correcto
    for (const auto& x : c) {
        suma += x;
    }
    return suma;
}

int main() {
    std::vector<int> v1{1, 2, 3, 4};
    std::vector<double> v2{1.5, 2.5, 3.0};
    std::array<int, 3> a{10, 20, 30};

    std::cout << sumaTotal(v1) << '\n';
    std::cout << sumaTotal(v2) << '\n';
    std::cout << sumaTotal(a) << '\n';

    // Descomenta esta línea para ver el error del concepto:
    // std::cout << sumaTotal(5) << '\n';
}