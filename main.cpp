#include <iostream>
using namespace std;

const int MIN_BATERIA = 20;


class IWypozyczalny {
    virtual double koszt(int minuty): double = 0;
    virtual void opis() : string = 0


    virtual ~IWypozyczalny();
};

class Pojazd {
    int id;
    string model;
    int bateria;
    static int licznikPojazdow;
public:
    const int MIN_BATERIA = 20;
    Pojazd(string, int);
    int getId() {return id;}
    string getModel() {return model;}
    int getBateria() {return bateria;}
    void setBateria(int bateria) {this->bateria = bateria;}
    bool czyDostepny();
};

Pojazd::Pojazd(string model, int bateria) :  model(model), bateria(bateria), licznikPojazdow(0) {
}

bool Pojazd::czyDostepny() {
    if (bateria < MIN_BATERIA) {}
        return false;
    return true;
}


int main() {





    return 0;
}
