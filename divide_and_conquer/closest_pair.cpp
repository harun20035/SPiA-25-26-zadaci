#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

class Tacka {
private:
    double m_x, m_y;
public:
    Tacka(double x, double y){
        m_x = x;
        m_y = y;
    }

    Tacka(){
        m_x = 0.0;
        m_y = 0.0;
    }

    double getX() {
        return m_x;
    }

    double getY() {
        return m_y;
    }
};

double udaljenost(Tacka &a, Tacka &b){
    return sqrt(pow(a.getX() - b.getX(), 2) + pow(a.getY() - b.getY(), 2));
}

double najblizi_par_rek(vector<Tacka> &v, int odIndexa, int doIndexa, Tacka &prva, Tacka &druga){
    if (odIndexa == doIndexa){
        throw invalid_argument("Ovo se nebi smjelo desiti");
    }

    if (odIndexa + 1 == doIndexa){
        prva = v[odIndexa];
        druga = v[doIndexa];
        return udaljenost(prva, druga);
    }

    if (odIndexa + 2 == doIndexa){
        auto d1 = udaljenost(v[odIndexa], v[odIndexa + 1]);
        auto d2 = udaljenost(v[odIndexa], v[odIndexa + 2]);
        auto d3 = udaljenost(v[odIndexa + 1], v[odIndexa + 2]);

        if (d1 < d2 && d1 < d3){
            prva = v[odIndexa];
            druga = v[odIndexa + 1];
            return d1;
        }
        else if (d2 < d1 && d2 < d3){
            prva = v[odIndexa];
            druga = v[odIndexa + 2];
            return d2;
        }
        else {
            prva = v[odIndexa + 1];
            druga = v[odIndexa + 2];
            return d3;
        }
    }

    auto sredina = (odIndexa + doIndexa) / 2;
    Tacka l1, l2;
    Tacka r1, r2;

    auto lijeva = najblizi_par_rek(v, odIndexa, sredina, l1, l2);
    auto desna = najblizi_par_rek(v, sredina + 1, doIndexa, r1, r2);

    double duzina;

    if (lijeva < desna) {
        duzina = lijeva;
        prva = l1;
        druga = l2;
    } else {
        duzina = desna;
        prva = r1;
        druga = r2;
    }

    auto srednja = v[sredina];

    vector<Tacka> pojas;
    for (auto t : v){
        if (abs(t.getX() - srednja.getX()) < duzina){
            pojas.push_back(t);
        }
    }

    for (int i = 0; i < pojas.size() - 1; i++){
        for (int j = i + 1; j < pojas.size(); j++){
            auto d = udaljenost(pojas[i], pojas[j]);
            if (d < duzina){
                duzina = d;
                prva = pojas[i];
                druga = pojas[j];
            }
        }
    }

    return duzina;
}

double najblizi_par(vector<Tacka> &v, Tacka &prva, Tacka &druga){
    if (v.size() == 1){
        throw invalid_argument("Morate imati bar dvije tacke za ispitivanje");
    }

    sort(v.begin(), v.end(), [](Tacka &a, Tacka &b){ return a.getX() < b.getX(); });

    return najblizi_par_rek(v, 0, v.size() - 1, prva, druga);
}

int main(){
    vector<Tacka> v{
        Tacka(1,0), Tacka(2,2), Tacka(2,3), Tacka(4,6), Tacka(8,9), Tacka(8.5, 9),
        Tacka(1.1, 0), Tacka(2.2, 2)
    };

    Tacka a, b;

    std::cout << najblizi_par(v, a, b);
}