#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <optional>
#include <memory>
#include <algorithm>

// std::optional: un valor que puede no existir
std::optional<int> buscar(const std::vector<int>& v, int objetivo) {
    auto it = std::find(v.begin(), v.end(), objetivo);
    if (it == v.end()) return std::nullopt;
    return static_cast<int>(it - v.begin());
}

struct Persona {
    std::string nombre;
    int edad;
};

int main() {
    // 1. auto + inicialización uniforme
    std::vector<int> numeros{5, 3, 8, 1, 9, 2};

    // 2. Lambda: función anónima usada con un algoritmo
    std::sort(numeros.begin(), numeros.end(), [](int a, int b) { return a > b; });

    // 3. for basado en rango
    for (auto n : numeros) std::cout << n << ' ';
    std::cout << '\n';

    // 4. std::optional con if inicializador (C++17)
    if (auto pos = buscar(numeros, 8); pos) {
        std::cout << "8 está en la posición " << *pos << '\n';
    }

    // 5. Structured bindings (C++17)
    std::map<std::string, int> notas{{"Ana", 45}, {"Luis", 38}};
    for (const auto& [nombre, nota] : notas) {
        std::cout << nombre << ": " << nota << '\n';
    }

    // 6. Smart pointer: sin new/delete manual
    auto p = std::make_unique<Persona>(Persona{"Sara", 22});
    std::cout << p->nombre << " tiene " << p->edad << " años\n";

    // 7. Ejercicio: ordenar personas por edad con lambda
    std::vector<Persona> personas{{"Ana", 30}, {"Luis", 22}, {"Sara", 27}};

    std::sort(personas.begin(), personas.end(),
              [](const Persona& a, const Persona& b) { return a.edad < b.edad; });

    for (const auto& [nombre, edad] : personas) {
        std::cout << nombre << " tiene " << edad << " años\n";
    }
}