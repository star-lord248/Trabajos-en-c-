#include <iostream>
#include <vector>
#include <variant>
#include <ranges>
#include <numbers>

// ---------- Parte 1: std::variant ----------
struct Circulo { double radio; };
struct Rectangulo { double ancho, alto; };
struct Triangulo { double base, altura; };   // NUEVO

using Figura = std::variant<Circulo, Rectangulo, Triangulo>;   // NUEVO: se agrega Triangulo

template<class... Ts> struct Sobrecarga : Ts... { using Ts::operator()...; };
template<class... Ts> Sobrecarga(Ts...) -> Sobrecarga<Ts...>;

double area(const Figura& f) {
    return std::visit(Sobrecarga{
        [](const Circulo& c)     { return std::numbers::pi * c.radio * c.radio; },
        [](const Rectangulo& r)  { return r.ancho * r.alto; },
        [](const Triangulo& t)   { return t.base * t.altura / 2; }   // NUEVO
    }, f);
}

int main() {
    // ---------- Parte 1 ----------
    std::vector<Figura> figuras{Circulo{2.0}, Rectangulo{3.0, 4.0}, Triangulo{5.0, 6.0}};

    for (const auto& f : figuras) {
        std::cout << "Área: " << area(f) << '\n';
    }

    if (auto* c = std::get_if<Circulo>(&figuras[0])) {
        std::cout << "La primera es un círculo de radio " << c->radio << '\n';
    }

    // ---------- Parte 2: rangos de C++20 ----------
    std::vector<int> nums{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    auto resultado = nums
        | std::views::filter([](int n) { return n % 2 == 0; })
        | std::views::transform([](int n) { return n * n; })
        | std::views::take(3);

    for (int x : resultado) std::cout << x << ' ';
    std::cout << '\n';

    // ---------- Ejercicio: figuras con área mayor a 12 ----------
    auto grandes = figuras
        | std::views::filter([](const Figura& f) { return area(f) > 12; });

    std::cout << "Figuras con área mayor a 12:\n";
    for (const auto& f : grandes) {
        std::cout << "  " << area(f) << '\n';
    }
}