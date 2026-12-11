#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <type_traits>

class Buffer {
    std::string nombre_;
    std::vector<int> datos_;   // el vector se encarga de la memoria

public:
    Buffer(std::string nombre, std::size_t n)
        : nombre_(std::move(nombre)), datos_(n) {}

    std::size_t tamano() const { return datos_.size(); }

    // Ya no hay destructor, ni copia, ni movimiento: el compilador los genera bien.
};

// El compilador generó un movimiento seguro (noexcept) por nosotros
static_assert(std::is_nothrow_move_constructible_v<Buffer>);

int main() {
    Buffer a("A", 9);

    Buffer b = a;                // copia
    std::cout << "tras copiar -> a: " << a.tamano() << ", b: " << b.tamano() << '\n';

    Buffer c = std::move(a);     // movimiento
    std::cout << "tras mover  -> a: " << a.tamano() << ", c: " << c.tamano() << '\n';

    Buffer d("D", 3);
    std::cout << "d: " << d.tamano() << '\n';

    std::vector<Buffer> v;
    v.reserve(2);
    v.push_back(Buffer("E", 2));   // temporal -> movimiento
    v.push_back(c);                // lvalue   -> copia
    std::cout << "v[0]: " << v[0].tamano() << ", v[1]: " << v[1].tamano()
              << ", c sigue en: " << c.tamano() << '\n';
}