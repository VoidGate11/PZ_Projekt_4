#include "matrix.h"

#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
int liczba_testow = 0;
int liczba_bledow = 0;

void sprawdz(bool warunek, const char* opis) {
    ++liczba_testow;
    if (warunek) {
        std::cout << "[OK]    " << opis << '\n';
    } else {
        ++liczba_bledow;
        std::cout << "[BLAD]  " << opis << '\n';
    }
}

template <typename Wyjatek, typename Funkcja>
void sprawdz_wyjatek(Funkcja funkcja, const char* opis) {
    ++liczba_testow;
    try {
        funkcja();
        ++liczba_bledow;
        std::cout << "[BLAD]  " << opis << " (nie zgloszono wyjatku)\n";
    } catch (const Wyjatek&) {
        std::cout << "[OK]    " << opis << '\n';
    } catch (const std::exception& blad) {
        ++liczba_bledow;
        std::cout << "[BLAD]  " << opis << " (inny wyjatek: " << blad.what() << ")\n";
    }
}
}

int main() {
    std::cout << "Testy podstawowych funkcji klasy Matrix\n\n";

    Matrix pusta;
    sprawdz(pusta.size() == 0, "Konstruktor domyslny tworzy pusta macierz");
    sprawdz_wyjatek<std::out_of_range>([&pusta] { pusta.at(0, 0); },
                                      "Dostep do pustej macierzy zglasza wyjatek");

    Matrix macierz(3);
    sprawdz(macierz.size() == 3, "Konstruktor tworzy macierz o podanym rozmiarze");
    sprawdz(macierz.at(0, 0) == 0 && macierz.at(2, 2) == 0,
            "Nowe elementy macierzy maja wartosc zero");

    int dane[] = { 1, 2, 3, 4 };
    Matrix z_tablicy(2, dane);
    sprawdz(z_tablicy.at(0, 0) == 1 && z_tablicy.at(1, 1) == 4,
            "Konstruktor kopiuje dane z tablicy");
    dane[0] = 99;
    sprawdz(z_tablicy.at(0, 0) == 1, "Macierz nie zalezy od tablicy zrodlowej");

    Matrix kopia(z_tablicy);
    sprawdz(kopia.size() == 2 && kopia.at(1, 0) == 3,
            "Konstruktor kopiujacy kopiuje rozmiar i wartosci");
    kopia.at(0, 0) = 77;
    sprawdz(z_tablicy.at(0, 0) == 1, "Kopia jest niezalezna od oryginalu");

    Matrix przypisana;
    przypisana = z_tablicy;
    sprawdz(przypisana.size() == 2 && przypisana.at(1, 1) == 4,
            "Operator przypisania kopiuje macierz");
    przypisana.at(1, 1) = 88;
    sprawdz(z_tablicy.at(1, 1) == 4, "Przypisana macierz jest niezalezna od zrodla");
    przypisana = przypisana;
    sprawdz(przypisana.at(1, 1) == 88, "Przypisanie macierzy do samej siebie jest bezpieczne");

    macierz.at(0, 0) = 5;
    macierz.at(1, 1) = 6;
    macierz.alokuj(4);
    sprawdz(macierz.size() == 4, "alokuj() powieksza macierz");
    sprawdz(macierz.at(0, 0) == 5 && macierz.at(1, 1) == 6,
            "Powiekszenie zachowuje dotychczasowe wartosci");
    sprawdz(macierz.at(3, 3) == 0, "Nowe elementy po powiekszeniu sa wyzerowane");

    macierz.alokuj(2);
    sprawdz(macierz.size() == 4 && macierz.at(0, 0) == 5,
            "Proba zmniejszenia nie zmienia rozmiaru ani zawartosci");

    macierz.at(2, 3) = 42;
    sprawdz(macierz.at(2, 3) == 42, "at() zapisuje i odczytuje element");
    const Matrix& stala_macierz = macierz;
    sprawdz(stala_macierz.at(2, 3) == 42, "Stala wersja at() odczytuje element");

    sprawdz_wyjatek<std::out_of_range>([&macierz] { macierz.at(-1, 0); },
                                      "Ujemny indeks wiersza zglasza wyjatek");
    sprawdz_wyjatek<std::out_of_range>([&macierz] { macierz.at(0, 4); },
                                      "Indeks poza rozmiarem zglasza wyjatek");
    sprawdz_wyjatek<std::invalid_argument>([] { Matrix niepoprawna(0); },
                                          "Konstruktor odrzuca rozmiar zero");
    sprawdz_wyjatek<std::invalid_argument>([] { Matrix niepoprawna(-2); },
                                          "Konstruktor odrzuca ujemny rozmiar");
    sprawdz_wyjatek<std::invalid_argument>([] { Matrix niepoprawna(2, nullptr); },
                                          "Konstruktor odrzuca pusty wskaznik danych");
    sprawdz_wyjatek<std::invalid_argument>([&macierz] { macierz.alokuj(0); },
                                          "alokuj() odrzuca rozmiar zero");
    sprawdz_wyjatek<std::length_error>([] { Matrix za_duza((std::numeric_limits<int>::max)()); },
                                       "Konstruktor odrzuca rozmiar powodujacy przepelnienie");
    sprawdz_wyjatek<std::length_error>([&macierz] {
        macierz.alokuj((std::numeric_limits<int>::max)());
    }, "alokuj() odrzuca rozmiar powodujacy przepelnienie");

    std::cout << "\nWynik: " << (liczba_testow - liczba_bledow) << "/"
              << liczba_testow << " testow zaliczonych.\n";
    return liczba_bledow == 0 ? 0 : 1;
}
