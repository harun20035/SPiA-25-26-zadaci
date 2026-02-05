#include <iostream>
#include <string>

using namespace std;

class Cvor {
public:
    bool je_li_operacija;
    char operacija;
    int vrijednost;
    Cvor *lijevi, *desni;

    Cvor(bool jlo, char op, int vr){
        je_li_operacija = jlo;
        operacija = op;
        vrijednost = vr;

        lijevi = nullptr;
        desni = nullptr;
    }
};

class Stablo {
private:
    Cvor* glava;
public:
    Stablo() : glava(nullptr) {}

    void Postavi(Cvor* a_glava){
        glava = a_glava;
    }

    void unutrasnjaProcitaj(Cvor* c){
        if (c == nullptr){
            cout << "Nesto nisam dobro" << endl;
            return;
        }

        if (c->operacija == '~') {
            cout << "~";
            unutrasnjaProcitaj(c->lijevi);
            return;
        }

        if (c->je_li_operacija){
            unutrasnjaProcitaj(c->lijevi);
            cout << c->operacija;
            unutrasnjaProcitaj(c->desni);
        }
        else {
            cout << c->vrijednost;
        }
    }

    void procitaj(){
        unutrasnjaProcitaj(glava);
    }

    int unutrasnjaIzracunaj(Cvor* c){
        if (c->je_li_operacija){
            auto l = unutrasnjaIzracunaj(c->lijevi);
            if (c->operacija == '~'){
                return ~l;
            }
            else {
                auto d = unutrasnjaIzracunaj(c->desni);
                switch(c->operacija){
                    case '&':
                        return l & d;
                    case '|':
                        return l | d;
                    case '^':
                        return l ^ d;
                }
            }
            
        } else {
            return c->vrijednost;
        }

        return 0;
    }

    int izracunaj(){
        return unutrasnjaIzracunaj(glava);
    }
};


int main(){
    // listovi
    Cvor* a = new Cvor(false, 0, 5);
    Cvor* b = new Cvor(false, 0, 3);

    // čvor sa & operacijom
    Cvor* andCvor = new Cvor(true, '&', 0);
    andCvor->lijevi = a;
    andCvor->desni = b;

    // čvor sa ~ operacijom (unaran → samo lijevi)
    Cvor* negCvor = new Cvor(true, '~', 0);
    negCvor->lijevi = andCvor;
    negCvor->desni = nullptr; // bitno

    // stablo
    Stablo s;
    s.Postavi(negCvor);

    cout << "Infix: ";
    s.procitaj();
    cout << endl;

    cout << "Rezultat: " << s.izracunaj() << endl;

    return 0;
}