#include "matrix.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {
// Sprawdza wymiar i zabezpiecza obliczenie liczby elementów macierzy.
std::size_t sprawdz_liczbe_elementow(int wymiar) {
    if (wymiar <= 0) {
        throw std::invalid_argument("Rozmiar macierzy musi byc wiekszy od zera.");
    }

    const std::size_t n = static_cast<std::size_t>(wymiar);
    if (n > std::numeric_limits<std::size_t>::max() / n) {
        throw std::length_error("Rozmiar macierzy jest zbyt duzy.");
    }

    const std::size_t liczba_elementow = n * n;
    const std::size_t maksymalna_liczba_elementow =
        static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max()) / sizeof(int);
    if (liczba_elementow > maksymalna_liczba_elementow) {
        throw std::length_error("Rozmiar macierzy jest zbyt duzy.");
    }

    return liczba_elementow;
}
}

Matrix::Matrix()
    : n(0), elementy(nullptr) {
}

Matrix::Matrix(int rozmiar)
    : Matrix() {
    alokuj(rozmiar);
}

Matrix::Matrix(int rozmiar, int* t)
    : Matrix(rozmiar) {
    if (t == nullptr) {
        throw std::invalid_argument("Tablica z danymi nie moze byc pusta.");
    }

    std::copy_n(t, static_cast<std::size_t>(n) * n, elementy.get());
}

Matrix::Matrix(const Matrix& other)
    : n(other.n), elementy(nullptr) {
    if (other.elementy) {
        const std::size_t liczba_elementow = static_cast<std::size_t>(n) * n;
        elementy = std::make_unique<int[]>(liczba_elementow);
        std::copy_n(other.elementy.get(), liczba_elementow, elementy.get());
    }
}

Matrix::~Matrix() = default;

Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        Matrix kopia(other);
        elementy.swap(kopia.elementy);
        std::swap(n, kopia.n);
    }

    return *this;
}

Matrix& Matrix::alokuj(int rozmiar) {
    const std::size_t nowa_liczba_elementow = sprawdz_liczbe_elementow(rozmiar);
    if (!elementy || rozmiar > n) {
        auto nowe_elementy = std::make_unique<int[]>(nowa_liczba_elementow);

        // Zachowuje dotychczasowe wartości w części wspólnej obu macierzy.
        const int wspolny_wymiar = std::min(n, rozmiar);
        for (int wiersz = 0; wiersz < wspolny_wymiar; ++wiersz) {
            std::copy_n(elementy.get() + static_cast<std::size_t>(wiersz) * n,
                        wspolny_wymiar,
                        nowe_elementy.get() + static_cast<std::size_t>(wiersz) * rozmiar);
        }

        elementy = std::move(nowe_elementy);
        n = rozmiar;
    }

    return *this;
}

int Matrix::size() const noexcept {
    return n;
}

Matrix& Matrix::wstaw(int wiersz, int kolumna, int wartosc) {
    at(wiersz, kolumna) = wartosc;
    return *this;
}

int Matrix::pokaz(int x, int y) const {
    return at(x, y);
}

Matrix& Matrix::dowroc() {
    // Zamienia elementy po obu stronach przekątnej głównej.
    for (int wiersz = 0; wiersz < n; ++wiersz) {
        for (int kolumna = wiersz + 1; kolumna < n; ++kolumna) {
            std::swap(at(wiersz, kolumna), at(kolumna, wiersz));
        }
    }

    return *this;
}

int& Matrix::at(int wiersz, int kolumna) {
    if (wiersz < 0 || kolumna < 0 || wiersz >= n || kolumna >= n) {
        throw std::out_of_range("Indeks poza zakresem macierzy.");
    }

    return elementy[static_cast<std::size_t>(wiersz) * n + kolumna];
}

const int& Matrix::at(int wiersz, int kolumna) const {
    if (wiersz < 0 || kolumna < 0 || wiersz >= n || kolumna >= n) {
        throw std::out_of_range("Indeks poza zakresem macierzy.");
    }

    return elementy[static_cast<std::size_t>(wiersz) * n + kolumna];
}
