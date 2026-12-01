#include "matrix.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <ostream>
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

// Inicjalizuje generator tylko raz, aby kolejne wywołania nie powtarzały sekwencji.
void zainicjuj_generator_losowy() {
    static bool zainicjalizowany = false;
    if (!zainicjalizowany) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        zainicjalizowany = true;
    }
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

Matrix& Matrix::losuj() {
    if (n == 0 || !elementy) {
        throw std::logic_error("Nie mozna losowac w niezainicjalizowanej macierzy.");
    }

    zainicjuj_generator_losowy();

    const std::size_t liczba_elementow = static_cast<std::size_t>(n) * n;
    for (std::size_t i = 0; i < liczba_elementow; ++i) {
        elementy[i] = std::rand() % 10;
    }

    return *this;
}

Matrix& Matrix::losuj(int x) {
    if (x < 0) {
        throw std::invalid_argument("Liczba losowanych pozycji nie moze byc ujemna.");
    }
    if (x == 0) {
        return *this;
    }
    if (n == 0 || !elementy) {
        throw std::logic_error("Nie mozna losowac w niezainicjalizowanej macierzy.");
    }

    const std::size_t liczba_pol = static_cast<std::size_t>(n) * n;
    if (static_cast<std::size_t>(x) > liczba_pol) {
        throw std::invalid_argument("Liczba pozycji przekracza liczbe pol macierzy.");
    }

    zainicjuj_generator_losowy();

    // Mieszanie indeksów bez powtórzeń pozwala wybrać dokładnie x różnych pól.
    auto pozycje = std::make_unique<std::size_t[]>(liczba_pol);
    for (std::size_t i = 0; i < liczba_pol; ++i) {
        pozycje[i] = i;
    }

    for (int i = 0; i < x; ++i) {
        const std::size_t indeks = static_cast<std::size_t>(i);
        const std::size_t pozostale = liczba_pol - indeks;
        const std::size_t wylosowany = indeks + static_cast<std::size_t>(std::rand()) % pozostale;
        std::swap(pozycje[indeks], pozycje[wylosowany]);
        elementy[pozycje[indeks]] = std::rand() % 10;
    }

    return *this;
}

Matrix& Matrix::diagonalna(int* t) {
    if (n == 0 || !elementy) {
        throw std::logic_error("Macierz nie ma przydzielonej pamieci.");
    }
    if (t == nullptr) {
        throw std::invalid_argument("Tablica wartosci nie moze byc pusta.");
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            at(i, j) = 0;
        }
        at(i, i) = t[i];
    }

    return *this;
}

Matrix& Matrix::diagonalna_k(int k, int* t) {
    if (n == 0 || !elementy) {
        throw std::logic_error("Macierz nie ma przydzielonej pamieci.");
    }
    if (k <= -n || k >= n) {
        throw std::out_of_range("Przesuniecie przekatnej jest poza macierza.");
    }
    if (t == nullptr) {
        throw std::invalid_argument("Tablica wartosci nie moze byc pusta.");
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            at(i, j) = 0;
        }
    }

    int indeks_tablicy = 0;
    if (k >= 0) {
        for (int wiersz = 0; wiersz < n - k; ++wiersz) {
            at(wiersz, wiersz + k) = t[indeks_tablicy];
            ++indeks_tablicy;
        }
    } else {
        for (int wiersz = -k; wiersz < n; ++wiersz) {
            at(wiersz, wiersz + k) = t[indeks_tablicy];
            ++indeks_tablicy;
        }
    }

    return *this;
}

Matrix& Matrix::kolumna(int x, int* t) {
    if (n == 0 || !elementy) {
        throw std::logic_error("Macierz nie ma przydzielonej pamieci.");
    }
    if (x < 0 || x >= n) {
        throw std::out_of_range("Indeks kolumny jest poza macierza.");
    }
    if (t == nullptr) {
        throw std::invalid_argument("Tablica wartosci nie moze byc pusta.");
    }

    for (int i = 0; i < n; ++i) {
        at(i, x) = t[i];
    }

    return *this;
}

Matrix& Matrix::wiersz(int y, int* t) {
    if (n == 0 || !elementy) {
        throw std::logic_error("Macierz nie ma przydzielonej pamieci.");
    }
    if (y < 0 || y >= n) {
        throw std::out_of_range("Indeks wiersza jest poza macierza.");
    }
    if (t == nullptr) {
        throw std::invalid_argument("Tablica wartosci nie moze byc pusta.");
    }

    for (int i = 0; i < n; ++i) {
        at(y, i) = t[i];
    }

    return *this;
}

Matrix& Matrix::przekatna() {
    if (n == 0 || !elementy) {
        throw std::logic_error("Macierz nie ma przydzielonej pamieci.");
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            at(i, j) = (i == j) ? 1 : 0;
        }
    }

    return *this;
}

Matrix& Matrix::pod_przekatna() {
    if (n == 0 || !elementy) {
        throw std::logic_error("Macierz nie ma przydzielonej pamieci.");
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            at(i, j) = (i > j) ? 1 : 0;
        }
    }

    return *this;
}

Matrix& Matrix::nad_przekatna() {
    if (n == 0 || !elementy) {
        throw std::logic_error("Macierz nie ma przydzielonej pamieci.");
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            at(i, j) = (i < j) ? 1 : 0;
        }
    }

    return *this;
}

Matrix& Matrix::szachownica() {
    if (n == 0 || !elementy) {
        throw std::logic_error("Macierz nie ma przydzielonej pamieci.");
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            at(i, j) = ((i + j) % 2 == 0) ? 0 : 1;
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

Matrix Matrix::operator+(const Matrix& other) const {
    if (n != other.n) {
        throw std::invalid_argument("Macierze musza miec takie same wymiary.");
    }
    if (n == 0 || !elementy || !other.elementy) {
        throw std::invalid_argument("Nie mozna dodawac pustych macierzy.");
    }

    Matrix wynik(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            wynik.at(i, j) = at(i, j) + other.at(i, j);
        }
    }

    return wynik;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (n != other.n) {
        throw std::invalid_argument("Macierze musza miec takie same wymiary.");
    }
    if (n == 0 || !elementy || !other.elementy) {
        throw std::invalid_argument("Nie mozna mnozyc pustych macierzy.");
    }

    Matrix wynik(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            wynik.at(i, j) = 0;
            for (int k = 0; k < n; ++k) {
                wynik.at(i, j) += at(i, k) * other.at(k, j);
            }
        }
    }

    return wynik;
}

Matrix Matrix::operator+(int wartosc) const {
    Matrix wynik(*this);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            wynik.at(i, j) = at(i, j) + wartosc;
        }
    }

    return wynik;
}

Matrix Matrix::operator*(int wartosc) const {
    Matrix wynik(*this);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            wynik.at(i, j) = at(i, j) * wartosc;
        }
    }

    return wynik;
}

Matrix Matrix::operator-(int wartosc) const {
    Matrix wynik(*this);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            wynik.at(i, j) = at(i, j) - wartosc;
        }
    }

    return wynik;
}

Matrix operator+(int wartosc, const Matrix& macierz) {
    return macierz + wartosc;
}

Matrix operator*(int wartosc, const Matrix& macierz) {
    return macierz * wartosc;
}

Matrix operator-(int wartosc, const Matrix& macierz) {
    Matrix wynik(macierz.n);
    for (int i = 0; i < macierz.n; ++i) {
        for (int j = 0; j < macierz.n; ++j) {
            wynik.at(i, j) = wartosc - macierz.at(i, j);
        }
    }

    return wynik;
}

Matrix Matrix::operator++(int) {
    Matrix poprzednia_wartosc(*this);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            ++at(i, j);
        }
    }

    return poprzednia_wartosc;
}

Matrix Matrix::operator--(int) {
    Matrix poprzednia_wartosc(*this);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            --at(i, j);
        }
    }

    return poprzednia_wartosc;
}

Matrix& Matrix::operator+=(int wartosc) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            at(i, j) += wartosc;
        }
    }

    return *this;
}

Matrix& Matrix::operator-=(int wartosc) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            at(i, j) -= wartosc;
        }
    }

    return *this;
}

Matrix& Matrix::operator*=(int wartosc) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            at(i, j) *= wartosc;
        }
    }

    return *this;
}

Matrix& Matrix::operator()(double wartosc) {
    if (!std::isfinite(wartosc)) {
        throw std::invalid_argument("Wartosc musi byc liczba skonczona.");
    }

    const long double wartosc_calkowita = static_cast<long double>(wartosc);
    if (wartosc_calkowita < std::numeric_limits<int>::min() ||
        wartosc_calkowita > std::numeric_limits<int>::max()) {
        throw std::out_of_range("Czesc calkowita wartosci nie miesci sie w typie int.");
    }

    const int przyrost = static_cast<int>(wartosc);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            at(i, j) += przyrost;
        }
    }

    return *this;
}

std::ostream& operator<<(std::ostream& wyjscie, const Matrix& macierz) {
    for (int i = 0; i < macierz.n; ++i) {
        for (int j = 0; j < macierz.n; ++j) {
            if (j > 0) {
                wyjscie << ' ';
            }
            wyjscie << macierz.at(i, j);
        }
        if (i + 1 < macierz.n) {
            wyjscie << '\n';
        }
    }

    return wyjscie;
}

bool Matrix::operator==(const Matrix& other) const {
    if (n != other.n) {
        return false;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (at(i, j) != other.at(i, j)) {
                return false;
            }
        }
    }

    return true;
}

bool Matrix::operator>(const Matrix& other) const {
    if (n != other.n) {
        return false;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (at(i, j) <= other.at(i, j)) {
                return false;
            }
        }
    }

    return true;
}

bool Matrix::operator<(const Matrix& other) const {
    if (n != other.n) {
        return false;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (at(i, j) >= other.at(i, j)) {
                return false;
            }
        }
    }

    return true;
}
