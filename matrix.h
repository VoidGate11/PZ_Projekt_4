#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>

// Kwadratowa macierz liczb całkowitych.
class Matrix {
public:
    // Konstruktory i destruktor.
    Matrix();
    explicit Matrix(int n);
    Matrix(int n, int* t);
    Matrix(const Matrix& other);
    ~Matrix();

    // Podstawowe informacje i dostęp do elementów.
    int size() const noexcept;
    int& at(int wiersz, int kolumna);
    const int& at(int wiersz, int kolumna) const;

    // Przydziela pamięć dla macierzy o podanym rozmiarze.
    Matrix& alokuj(int n);

    // Metody do wypełniania i modyfikowania macierzy.
    Matrix& wstaw(int wiersz, int kolumna, int wartosc);
    int pokaz(int x, int y) const;
    Matrix& dowroc();
    Matrix& losuj();
    Matrix& losuj(int x);
    Matrix& diagonalna(int* t);
    Matrix& diagonalna_k(int k, int* t);
    Matrix& kolumna(int x, int* t);
    Matrix& wiersz(int y, int* t);
    Matrix& przekatna();
    Matrix& pod_przekatna();
    Matrix& nad_przekatna();
    Matrix& szachownica();

    // Operatory przypisania, działań arytmetycznych i porównania macierzy.
    Matrix& operator=(const Matrix& other);
    Matrix operator+(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Matrix operator+(int wartosc) const;
    Matrix operator*(int wartosc) const;
    Matrix operator-(int wartosc) const;
    Matrix operator++(int);
    Matrix operator--(int);
    Matrix& operator+=(int wartosc);
    Matrix& operator-=(int wartosc);
    Matrix& operator*=(int wartosc);
    Matrix& operator()(double wartosc);
    bool operator==(const Matrix& other) const;
    bool operator>(const Matrix& other) const;
    bool operator<(const Matrix& other) const;

    // Operatory z liczbą całkowitą po lewej stronie.
    friend Matrix operator+(int wartosc, const Matrix& macierz);
    friend Matrix operator*(int wartosc, const Matrix& macierz);
    friend Matrix operator-(int wartosc, const Matrix& macierz);

    // Wypisuje macierz do strumienia wyjściowego.
    friend std::ostream& operator<<(std::ostream& wyjscie, const Matrix& macierz);

private:
    int n;
    std::unique_ptr<int[]> elementy;
};
