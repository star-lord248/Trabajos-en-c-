#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>

class Buffer {
    std::string nombre_;
    int* datos_;
    std::size_t n_;

public:
    // Constructor normal
    Buffer(std::string nombre, std::size_t n)
        : nombre_(std::move(nombre)), datos_(new int[n]{}), n_(n) {
        std::cout << "[" << nombre_ << "] constructor\n";
    }

    // 1. Destructor
    ~Buffer() {
        if (datos_) std::cout << "[" << nombre_ << "] destructor\n";
        else        std::cout << "destructor (vacío)\n";
        delete[] datos_;
    }

    // 2. Constructor de copia: duplica los datos
    Buffer(const Buffer& o)
        : nombre_(o.nombre_ + "_copia"), datos_(new int[o.n_]), n_(o.n_) {
        std::copy(o.datos_, o.datos_ + n_, datos_);
        std::cout << "[" << nombre_ << "] copia\n";
    }

    // 3. Constructor de movimiento: roba los datos
    Buffer(Buffer&& o) noexcept
        : nombre_(std::move(o.nombre_)), datos_(o.datos_), n_(o.n_) {
        o.datos_ = nullptr;   // el origen queda vacío pero válido
        o.n_ = 0;
        std::cout << "[" << nombre_ << "] movimiento\n";
    }

    // 4. Asignación por copia
    Buffer& operator=(const Buffer& o) {
        if (this != &o) {
            int* nuevo = new int[o.n_];
            std::copy(o.datos_, o.datos_ + o.n_, nuevo);
            delete[] datos_;
            datos_ = nuevo;
            n_ = o.n_;
            nombre_ = o.nombre_ + "_copia";
            std::cout << "[" << nombre_ << "] asignación por copia\n";
        }
        return *this;
    }

    // 5. Asignación por movimiento
    Buffer& operator=(Buffer&& o) noexcept {
        if (this != &o) {
            delete[] datos_;
            nombre_ = std::move(o.nombre_);
            datos_ = o.datos_;
            n_ = o.n_;
            o.datos_ = nullptr;
            o.n_ = 0;
            std::cout << "[" << nombre_ << "] asignación por movimiento\n";
        }
        return *this;
    }

    std::size_t tamano() const { return n_; }
};

int main() {
    std::cout << "--- 1. crear ---\n";
    Buffer a("A", 5);

    std::cout << "--- 2. copiar ---\n";
    Buffer b = a;                      // 'a' es un lvalue -> copia

    std::cout << "--- 3. mover ---\n";
    Buffer c = std::move(a);           // 'a' se castea a rvalue -> movimiento
    std::cout << "tamaño de a: " << a.tamano() << ", de c: " << c.tamano() << '\n';

    std::cout << "--- 4. temporal ---\n";
    Buffer d = Buffer("D", 3);         // C++17: se construye directo, sin copia ni movimiento

    std::cout << "--- 5. vector ---\n";
    std::vector<Buffer> v;
    v.reserve(2);
    v.push_back(Buffer("E", 2));       // temporal -> movimiento
    v.push_back(c);                    // lvalue   -> copia

    std::cout << "--- fin de main ---\n";
}