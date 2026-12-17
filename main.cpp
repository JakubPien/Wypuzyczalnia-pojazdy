#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class IWypozyczalny {
public:
    virtual double koszt(int minuty) const = 0;
    virtual string opis() const = 0;

    virtual ~IWypozyczalny() {}
};

class Pojazd : public IWypozyczalny {
    int id;
    string model;
    int bateria;
    static int licznikPojazdow;

public:
    static const int MIN_BATERIA = 20;

    Pojazd(string model, int bateria);

    int getId() const { return id; }
    string getModel() const { return model; }
    int getBateria() const { return bateria; }

    void setBateria(int bateria) {
        if (bateria < 0)
            bateria = 0;

        if (bateria > 100)
            bateria = 100;

        this->bateria = bateria;
    }

    bool czyDostepny() const;

    string opis() const override;

    static int ilePojazdow();
};

int Pojazd::licznikPojazdow = 0;
const int Pojazd::MIN_BATERIA;

Pojazd::Pojazd(string model, int bateria) : model(model) {
    licznikPojazdow++;
    id = licznikPojazdow;
    setBateria(bateria);
}

bool Pojazd::czyDostepny() const {
    if (bateria >= MIN_BATERIA)
        return true;

    return false;
}

string Pojazd::opis() const {
    return "#" + to_string(id) + " " + model +
           ", bateria " + to_string(bateria) + "%";
}

int Pojazd::ilePojazdow() {
    return licznikPojazdow;
}

class Hulajnoga : public Pojazd {
public:
    Hulajnoga(string model, int bateria) : Pojazd(model, bateria) {}

    double koszt(int minuty) const override {
        return 2.50 + 0.75 * minuty;
    }

    string opis() const override {
        return "Hulajnoga " + Pojazd::opis();
    }
};

class RowerElektryczny : public Pojazd {
public:
    RowerElektryczny(string model, int bateria) : Pojazd(model, bateria) {}

    double koszt(int minuty) const override {
        double cena = 0.40 * minuty;

        if (cena < 4.00)
            cena = 4.00;

        return cena;
    }

    string opis() const override {
        return "Rower elektryczny " + Pojazd::opis();
    }
};

/*
    Nazwa funkcji: wypiszRachunek
    Opis: Wypisuje rachunek za wypożyczenie pojazdu.
    Parametry:
        pojazd - wypożyczany pojazd
        minuty - czas wypożyczenia
    Zwracany typ: double - koszt wypożyczenia
Autor: Jakub Pieniężny 4p nr. 16
*/

double wypiszRachunek(const IWypozyczalny& pojazd, int minuty) {
    double cena = pojazd.koszt(minuty);

    cout << pojazd.opis() << " | "
         << minuty << " min | koszt: "
         << cena << " zl" << endl;

    return cena;
}

int main() {
    cout << fixed << setprecision(2);

    Hulajnoga h1("Volt S1", 85);
    Hulajnoga h2("Volt S2", 15);
    RowerElektryczny r1("EkoBike City", 120);
    RowerElektryczny r2("EkoBike Trek", 60);

    Pojazd* flota[4] = { &h1, &h2, &r1, &r2 };

    int czasy[4] = { 20, 10, 8, 45 };

    double suma = 0;

    cout << "=== Wypozyczalnia pojazdow elektrycznych ===" << endl;
    cout << "Liczba pojazdow: " << Pojazd::ilePojazdow() << endl;
    cout << endl;

    for (int i = 0; i < 4; i++) {
        if (flota[i]->czyDostepny()) {
            suma += wypiszRachunek(*flota[i], czasy[i]);
        }
        else {
            cout << "Pojazd #" << flota[i]->getId()
                 << " " << flota[i]->getModel()
                 << " niedostepny - bateria "
                 << flota[i]->getBateria()
                 << "% (minimum "
                 << Pojazd::MIN_BATERIA << "%)" << endl;
        }
    }

    cout << endl;
    cout << "Suma: " << suma << " zl" << endl;

    // Pojazd p("Model", 50);
    // Nie mozna utworzyc obiektu klasy abstrakcyjnej Pojazd.

    return 0;
}