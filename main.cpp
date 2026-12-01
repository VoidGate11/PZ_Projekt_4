#include "matrix.h"

#include <cstddef>
#include <exception>
#include <iostream>
#include <limits>
#include <sstream>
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

    Matrix modyfikowana(a);
    Matrix stara_wartosc = modyfikowana++;
    sprawdz(modyfikowana.pokaz(0, 0) == 2 && modyfikowana.pokaz(1, 1) == 5 &&
                stara_wartosc.pokaz(0, 0) == 1 && stara_wartosc.pokaz(1, 1) == 4,
            "Postfix ++ zwieksza elementy i zwraca poprzednia macierz");

    Matrix stara_wartosc_dekrementacji = modyfikowana--;
    sprawdz(modyfikowana.pokaz(0, 0) == 1 && modyfikowana.pokaz(1, 1) == 4 &&
                stara_wartosc_dekrementacji.pokaz(0, 0) == 2 &&
                stara_wartosc_dekrementacji.pokaz(1, 1) == 5,
            "Postfix -- zmniejsza elementy i zwraca poprzednia macierz");

    Matrix& wynik_dodawania_przypisujacego = (modyfikowana += 3);
    sprawdz(&wynik_dodawania_przypisujacego == &modyfikowana &&
                modyfikowana.pokaz(0, 0) == 4 && modyfikowana.pokaz(1, 1) == 7,
            "operator += modyfikuje elementy i zwraca referencje");

    Matrix& wynik_odejmowania_przypisujacego = (modyfikowana -= 2);
    sprawdz(&wynik_odejmowania_przypisujacego == &modyfikowana &&
                modyfikowana.pokaz(0, 0) == 2 && modyfikowana.pokaz(1, 1) == 5,
            "operator -= modyfikuje elementy i zwraca referencje");

    Matrix& wynik_mnozenia_przypisujacego = (modyfikowana *= 2);
    sprawdz(&wynik_mnozenia_przypisujacego == &modyfikowana &&
                modyfikowana.pokaz(0, 0) == 4 && modyfikowana.pokaz(1, 1) == 10,
            "operator *= modyfikuje elementy i zwraca referencje");

    Matrix& wynik_wywolania = modyfikowana(2.9);
    sprawdz(&wynik_wywolania == &modyfikowana &&
                modyfikowana.pokaz(0, 0) == 6 && modyfikowana.pokaz(1, 1) == 12,
            "operator() dodaje czesc calkowita liczby double");

    std::ostringstream tekst_macierzy;
    tekst_macierzy << a;
    sprawdz(tekst_macierzy.str() == "1 2\n3 4",
            "operator << wypisuje wiersze z elementami oddzielonymi spacjami");

    sprawdz_wyjatek<std::invalid_argument>([&modyfikowana] {
        modyfikowana(std::numeric_limits<double>::infinity());
    }, "operator() odrzuca nieskonczona wartosc");
    sprawdz_wyjatek<std::out_of_range>([&modyfikowana] {
        modyfikowana(std::numeric_limits<double>::max());
    }, "operator() odrzuca czesc calkowita poza zakresem int");

    Matrix rowna_a(a);
    sprawdz(a == rowna_a, "operator== zwraca true dla identycznych macierzy");
    rowna_a.wstaw(1, 0, 30);
    sprawdz(!(a == rowna_a), "operator== wykrywa rozny element");
    sprawdz(!(a == inny_rozmiar), "operator== zwraca false dla roznych wymiarow");

    Matrix wieksza(2);
    wieksza.wstaw(0, 0, 2).wstaw(0, 1, 3).wstaw(1, 0, 4).wstaw(1, 1, 5);
    sprawdz(wieksza > a, "operator> zwraca true, gdy kazdy element jest wiekszy");
    Matrix nie_wieksza(a);
    nie_wieksza.wstaw(0, 0, 2);
    sprawdz(!(nie_wieksza > a), "operator> zwraca false, gdy choc jeden element nie jest wiekszy");
    sprawdz(!(a > inny_rozmiar), "operator> zwraca false dla roznych wymiarow");

    Matrix mniejsza(2);
    mniejsza.wstaw(0, 0, 0).wstaw(0, 1, 1).wstaw(1, 0, 2).wstaw(1, 1, 3);
    sprawdz(mniejsza < a, "operator< zwraca true, gdy kazdy element jest mniejszy");
    Matrix nie_mniejsza(a);
    nie_mniejsza.wstaw(1, 1, 5);
    sprawdz(!(nie_mniejsza < a), "operator< zwraca false, gdy choc jeden element nie jest mniejszy");
    sprawdz(!(a < inny_rozmiar), "operator< zwraca false dla roznych wymiarow");

    Matrix losowa(4);
    Matrix& wynik_losuj = losowa.losuj();
    bool cyfry_w_zakresie = true;
    for (int i = 0; i < losowa.size(); ++i) {
        for (int j = 0; j < losowa.size(); ++j) {
            if (losowa.at(i, j) < 0 || losowa.at(i, j) > 9) {
                cyfry_w_zakresie = false;
            }
        }
    }
    sprawdz(&wynik_losuj == &losowa && cyfry_w_zakresie,
            "losuj() wypelnia macierz cyframi od 0 do 9");

    Matrix losowe_pola(4);
    for (int i = 0; i < losowe_pola.size(); ++i) {
        for (int j = 0; j < losowe_pola.size(); ++j) {
            losowe_pola.at(i, j) = 10;
        }
    }
    Matrix& wynik_losuj_x = losowe_pola.losuj(7);
    int liczba_zmienionych_pol = 0;
    bool wylosowane_cyfry_w_zakresie = true;
    for (int i = 0; i < losowe_pola.size(); ++i) {
        for (int j = 0; j < losowe_pola.size(); ++j) {
            const int wartosc = losowe_pola.at(i, j);
            if (wartosc != 10) {
                ++liczba_zmienionych_pol;
                if (wartosc < 0 || wartosc > 9) {
                    wylosowane_cyfry_w_zakresie = false;
                }
            }
        }
    }
    sprawdz(&wynik_losuj_x == &losowe_pola && liczba_zmienionych_pol == 7 &&
                wylosowane_cyfry_w_zakresie,
            "losuj(x) zmienia dokladnie x roznych pol na cyfry od 0 do 9");
    sprawdz_wyjatek<std::invalid_argument>([&losowe_pola] { losowe_pola.losuj(-1); },
                                          "losuj(x) odrzuca ujemna liczbe pol");
    sprawdz_wyjatek<std::invalid_argument>([&losowe_pola] { losowe_pola.losuj(17); },
                                          "losuj(x) odrzuca liczbe pol wieksza od macierzy");
    sprawdz_wyjatek<std::logic_error>([&pusta] { pusta.losuj(); },
                                     "losuj() odrzuca pusta macierz");
    sprawdz_wyjatek<std::logic_error>([&pusta] { pusta.losuj(1); },
                                     "losuj(x) odrzuca pusta macierz");

    Matrix diagonalna_test(3);
    int wartosci_diagonalne[] = { 2, 4, 6 };
    Matrix& wynik_diagonalna = diagonalna_test.diagonalna(wartosci_diagonalne);
    bool diagonalna_poprawna = true;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            const int oczekiwana = (i == j) ? wartosci_diagonalne[i] : 0;
            if (diagonalna_test.at(i, j) != oczekiwana) {
                diagonalna_poprawna = false;
            }
        }
    }
    sprawdz(&wynik_diagonalna == &diagonalna_test && diagonalna_poprawna,
            "diagonalna(t) ustawia glowna przekatna i zeruje pozostale elementy");
    sprawdz_wyjatek<std::invalid_argument>([&diagonalna_test] {
        diagonalna_test.diagonalna(nullptr);
    }, "diagonalna(t) odrzuca pusty wskaznik");

    Matrix przekatna_k(3);
    int wartosci_k0[] = { 1, 2, 3 };
    int wartosci_kplus[] = { 4, 5 };
    int wartosci_kminus[] = { 6, 7 };
    przekatna_k.diagonalna_k(0, wartosci_k0);
    bool k0_poprawna = true;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            const int oczekiwana = (i == j) ? wartosci_k0[i] : 0;
            if (przekatna_k.at(i, j) != oczekiwana) {
                k0_poprawna = false;
            }
        }
    }
    sprawdz(k0_poprawna, "diagonalna_k(0, t) ustawia glowna przekatna");

    przekatna_k.diagonalna_k(1, wartosci_kplus);
    bool kplus_poprawna = true;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            const int oczekiwana = (j == i + 1) ? wartosci_kplus[i] : 0;
            if (przekatna_k.at(i, j) != oczekiwana) {
                kplus_poprawna = false;
            }
        }
    }
    sprawdz(kplus_poprawna, "diagonalna_k(k dodatnie, t) przesuwa przekatna w gore");

    przekatna_k.diagonalna_k(-1, wartosci_kminus);
    bool kminus_poprawna = true;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            const int oczekiwana = (i == j + 1) ? wartosci_kminus[j] : 0;
            if (przekatna_k.at(i, j) != oczekiwana) {
                kminus_poprawna = false;
            }
        }
    }
    sprawdz(kminus_poprawna, "diagonalna_k(k ujemne, t) przesuwa przekatna w dol");
    sprawdz_wyjatek<std::out_of_range>([&przekatna_k, &wartosci_k0] {
        przekatna_k.diagonalna_k(3, wartosci_k0);
    }, "diagonalna_k() odrzuca przesuniecie poza macierza");
    sprawdz_wyjatek<std::invalid_argument>([&przekatna_k] {
        przekatna_k.diagonalna_k(0, nullptr);
    }, "diagonalna_k() odrzuca pusty wskaznik");

    Matrix ustawienia(3);
    int wartosci_kolumny[] = { 7, 8, 9 };
    Matrix& wynik_kolumny = ustawienia.kolumna(1, wartosci_kolumny);
    sprawdz(&wynik_kolumny == &ustawienia && ustawienia.at(0, 1) == 7 &&
                ustawienia.at(1, 1) == 8 && ustawienia.at(2, 1) == 9,
            "kolumna(x, t) wstawia wartosci do wskazanej kolumny");
    int wartosci_wiersza[] = { 3, 5, 7 };
    Matrix& wynik_wiersza = ustawienia.wiersz(2, wartosci_wiersza);
    sprawdz(&wynik_wiersza == &ustawienia && ustawienia.at(2, 0) == 3 &&
                ustawienia.at(2, 1) == 5 && ustawienia.at(2, 2) == 7,
            "wiersz(y, t) wstawia wartosci do wskazanego wiersza");
    sprawdz_wyjatek<std::out_of_range>([&ustawienia, &wartosci_kolumny] {
        ustawienia.kolumna(3, wartosci_kolumny);
    }, "kolumna() odrzuca indeks poza macierza");
    sprawdz_wyjatek<std::out_of_range>([&ustawienia, &wartosci_wiersza] {
        ustawienia.wiersz(-1, wartosci_wiersza);
    }, "wiersz() odrzuca ujemny indeks");
    sprawdz_wyjatek<std::invalid_argument>([&ustawienia] {
        ustawienia.kolumna(0, nullptr);
    }, "kolumna() odrzuca pusty wskaznik");
    sprawdz_wyjatek<std::invalid_argument>([&ustawienia] {
        ustawienia.wiersz(0, nullptr);
    }, "wiersz() odrzuca pusty wskaznik");

    Matrix wzorzec(4);
    wzorzec.przekatna();
    bool glowna_przekatna_poprawna = true;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (wzorzec.at(i, j) != ((i == j) ? 1 : 0)) {
                glowna_przekatna_poprawna = false;
            }
        }
    }
    sprawdz(glowna_przekatna_poprawna, "przekatna() tworzy macierz z jedynkami na przekatnej");

    wzorzec.pod_przekatna();
    bool pod_przekatna_poprawna = true;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (wzorzec.at(i, j) != ((i > j) ? 1 : 0)) {
                pod_przekatna_poprawna = false;
            }
        }
    }
    sprawdz(pod_przekatna_poprawna, "pod_przekatna() ustawia jedynki ponizej przekatnej");

    wzorzec.nad_przekatna();
    bool nad_przekatna_poprawna = true;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (wzorzec.at(i, j) != ((i < j) ? 1 : 0)) {
                nad_przekatna_poprawna = false;
            }
        }
    }
    sprawdz(nad_przekatna_poprawna, "nad_przekatna() ustawia jedynki powyzej przekatnej");

    Matrix szachownica(4);
    szachownica.szachownica();
    const int oczekiwana_szachownica[4][4] = {
        { 0, 1, 0, 1 },
        { 1, 0, 1, 0 },
        { 0, 1, 0, 1 },
        { 1, 0, 1, 0 }
    };
    bool szachownica_poprawna = true;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (szachownica.at(i, j) != oczekiwana_szachownica[i][j]) {
                szachownica_poprawna = false;
            }
        }
    }
    sprawdz(szachownica_poprawna, "szachownica() tworzy naprzemienny wzor zer i jedynek");

    Matrix duza(30);
    for (int i = 0; i < duza.size(); ++i) {
        for (int j = 0; j < duza.size(); ++j) {
            duza.at(i, j) = i + j;
        }
    }
    Matrix duza_kopia = duza + 2;
    bool duza_poprawna = duza.size() == 30 && duza_kopia.size() == 30;
    for (int i = 0; i < duza.size(); ++i) {
        for (int j = 0; j < duza.size(); ++j) {
            if (duza.at(i, j) != i + j || duza_kopia.at(i, j) != i + j + 2) {
                duza_poprawna = false;
            }
        }
    }
    sprawdz(duza_poprawna, "Macierz 30x30 zachowuje poprawne wartosci podczas operacji");
    sprawdz(a.pokaz(0, 0) == 1 && b.pokaz(0, 0) == 5 &&
                szachownica.pokaz(0, 0) == 0 && duza.pokaz(0, 0) == 0,
            "Operacje na macierzach nie zmieniaja niezaleznych obiektow");

    std::cout << "\nWynik: " << (liczba_testow - liczba_bledow) << "/"
              << liczba_testow << " testow zaliczonych.\n";
    return liczba_bledow == 0 ? 0 : 1;
}
