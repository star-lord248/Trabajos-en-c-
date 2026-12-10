#include <iostream>
#include <concepts>
#include <vector>
#include <string>

// ---------- 1. Plantilla clásica: acepta CUALQUIER tipo ----------
template<typename T>
T sumar(T a, T b) { return a + b; }

// ---------- 2. Concepto estándar: solo tipos enteros ----------
template<std::integral T>
T dividirEntero(T a, T b) { return a / b; }

// ---------- 3. Concepto propio ----------
template<typename T>
concept Numerico = std::integral<T> || std::floating_point<T>;

template<Numerico T>
T doble(T x) { return x * 2; }

// ---------- 4. Concepto con requires: "debe tener .size()" ----------
template<typename T>
concept TieneTamano = requires(T t) {
    { t.size() } -> std::convertible_to<std::size_t>;
};

template<TieneTamano T>
void mostrarTamano(const T& x) {
    std::cout << "Tamaño: " << x.size() << '\n';
}

// ---------- 5. Concepto: "se pueden comparar con <" ----------
template<typename T>
concept Ordenable = requires(T a, T b) {
    { a < b } -> std::convertible_to<bool>;
};

template<Ordenable T>
const T& mayor(const T& a, const T& b) {
    return (a < b) ? b : a;
}

// ---------- 6. Sintaxis abreviada ----------
void imprimirDoble(Numerico auto x) {
    std::cout << x * 2 << '\n';
}

int main() {
    std::cout << sumar(2, 3) << '\n';
    std::cout << sumar(1.5, 2.5) << '\n';
    std::cout << sumar(std::string("a"), std::string("b")) << '\n';

    std::cout << dividirEntero(7, 2) << '\n';

    std::cout << doble(4) << '\n';
    std::cout << doble(2.5) << '\n';

    mostrarTamano(std::string("hola"));
    mostrarTamano(std::vector<int>{1, 2, 3});

    std::cout << mayor(3, 9) << '\n';
    std::string a = "pera", b = "manzana";
    std::cout << mayor(a, b) << '\n';

    imprimirDoble(21);
}