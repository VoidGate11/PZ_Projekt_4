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

    Matrix test_wstaw(3);
    Matrix& wynik_wstaw = test_wstaw.wstaw(0, 0, 11);
    test_wstaw.wstaw(1, 2, 22).wstaw(2, 1, 33);
    sprawdz(&wynik_wstaw == &test_wstaw && test_wstaw.at(0, 0) == 11 &&
                test_wstaw.at(1, 2) == 22 && test_wstaw.at(2, 1) == 33,
            "wstaw() zmienia wartosci w roznych miejscach i zwraca biezacy obiekt");
    sprawdz(test_wstaw.pokaz(0, 0) == 11 && test_wstaw.pokaz(1, 2) == 22 &&
                test_wstaw.pokaz(2, 1) == 33,
            "pokaz() odczytuje wskazane elementy");

    Matrix test_transpozycji(3);
    test_transpozycji.wstaw(0, 0, 1).wstaw(0, 1, 2).wstaw(0, 2, 3)
        .wstaw(1, 0, 4).wstaw(1, 1, 5).wstaw(1, 2, 6)
        .wstaw(2, 0, 7).wstaw(2, 1, 8).wstaw(2, 2, 9);
    Matrix& wynik_transpozycji = test_transpozycji.dowroc();
    sprawdz(&wynik_transpozycji == &test_transpozycji &&
                test_transpozycji.pokaz(0, 0) == 1 && test_transpozycji.pokaz(0, 1) == 4 &&
                test_transpozycji.pokaz(0, 2) == 7 && test_transpozycji.pokaz(1, 0) == 2 &&
                test_transpozycji.pokaz(1, 1) == 5 && test_transpozycji.pokaz(1, 2) == 8 &&
                test_transpozycji.pokaz(2, 0) == 3 && test_transpozycji.pokaz(2, 1) == 6 &&
                test_transpozycji.pokaz(2, 2) == 9,
            "dowroc() poprawnie transponuje macierz z roznymi wartosciami");

    Matrix test_1x1(1);
    test_1x1.wstaw(0, 0, 17);
    test_1x1.dowroc();
    sprawdz(test_1x1.size() == 1 && test_1x1.pokaz(0, 0) == 17,
            "Transpozycja macierzy 1x1 pozostawia jej element bez zmian");

    sprawdz_wyjatek<std::out_of_range>([&test_wstaw] { test_wstaw.wstaw(-1, 0, 5); },
                                      "wstaw() odrzuca ujemny indeks");
    sprawdz_wyjatek<std::out_of_range>([&test_wstaw] { test_wstaw.wstaw(0, 3, 5); },
                                      "wstaw() odrzuca indeks poza macierza");
    sprawdz_wyjatek<std::out_of_range>([&test_wstaw] { test_wstaw.pokaz(3, 0); },
                                      "pokaz() odrzuca indeks poza macierza");
    sprawdz_wyjatek<std::out_of_range>([&test_wstaw] { test_wstaw.pokaz(0, -1); },
                                      "pokaz() odrzuca ujemny indeks");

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

    Matrix a(2);
    a.wstaw(0, 0, 1).wstaw(0, 1, 2).wstaw(1, 0, 3).wstaw(1, 1, 4);
    Matrix b(2);
    b.wstaw(0, 0, 5).wstaw(0, 1, 6).wstaw(1, 0, 7).wstaw(1, 1, 8);

    Matrix suma = a + b;
    sprawdz(suma.pokaz(0, 0) == 6 && suma.pokaz(0, 1) == 8 &&
                suma.pokaz(1, 0) == 10 && suma.pokaz(1, 1) == 12,
            "Dodawanie macierzy wykonuje dzialania element po elemencie");

    Matrix iloczyn = a * b;
    sprawdz(iloczyn.pokaz(0, 0) == 19 && iloczyn.pokaz(0, 1) == 22 &&
                iloczyn.pokaz(1, 0) == 43 && iloczyn.pokaz(1, 1) == 50,
            "Mnozenie macierzy stosuje klasyczny wzor");

    Matrix suma_skalar = a + 3;
    sprawdz(suma_skalar.pokaz(0, 0) == 4 && suma_skalar.pokaz(1, 1) == 7,
            "Macierz + liczba dodaje liczbe do kazdego elementu");

    Matrix iloczyn_skalar = a * 3;
    sprawdz(iloczyn_skalar.pokaz(0, 0) == 3 && iloczyn_skalar.pokaz(1, 1) == 12,
            "Macierz * liczba mnozy kazdy element");

    Matrix roznica_skalar = a - 3;
    sprawdz(roznica_skalar.pokaz(0, 0) == -2 && roznica_skalar.pokaz(1, 1) == 1,
            "Macierz - liczba odejmuje liczbe od kazdego elementu");

    Matrix suma_lewostronna = 3 + a;
    sprawdz(suma_lewostronna.pokaz(0, 0) == 4 && suma_lewostronna.pokaz(1, 1) == 7,
            "Liczba + macierz dodaje liczbe do kazdego elementu");

    Matrix iloczyn_lewostronny = 3 * a;
    sprawdz(iloczyn_lewostronny.pokaz(0, 0) == 3 && iloczyn_lewostronny.pokaz(1, 1) == 12,
            "Liczba * macierz mnozy kazdy element");

    Matrix roznica_lewostronna = 3 - a;
    sprawdz(roznica_lewostronna.pokaz(0, 0) == 2 && roznica_lewostronna.pokaz(0, 1) == 1 &&
                roznica_lewostronna.pokaz(1, 0) == 0 && roznica_lewostronna.pokaz(1, 1) == -1,
            "Liczba - macierz oblicza liczbe minus kazdy element");

    sprawdz(a.pokaz(0, 0) == 1 && a.pokaz(1, 1) == 4 &&
                b.pokaz(0, 0) == 5 && b.pokaz(1, 1) == 8,
            "Operatory arytmetyczne nie zmieniaja operandow");

    Matrix inny_rozmiar(1);
    sprawdz_wyjatek<std::invalid_argument>([&a, &inny_rozmiar] { (void)(a + inny_rozmiar); },
                                          "Dodawanie odrzuca macierze o roznych wymiarach");
    sprawdz_wyjatek<std::invalid_argument>([&a, &inny_rozmiar] { (void)(a * inny_rozmiar); },
                                          "Mnozenie odrzuca macierze o roznych wymiarach");

    std::cout << "\nWynik: " << (liczba_testow - liczba_bledow) << "/"
              << liczba_testow << " testow zaliczonych.\n";
    return liczba_bledow == 0 ? 0 : 1;
}
