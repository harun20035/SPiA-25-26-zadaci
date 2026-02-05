#include <iostream>

using namespace std;

template<typename T>
class Lista {
private:
    class CvorListe {
    public:
        T m_vrijednost;
        CvorListe* m_sljedeci;

        CvorListe(T vrijednost):
            m_vrijednost(vrijednost),
            m_sljedeci(nullptr)
        {}

        ~CvorListe(){
            //cout << "Pozivam destruktor cvora";
        }
    };

    CvorListe* m_glava;
public:
    Lista():
        m_glava(nullptr)
    {}

    ~Lista(){
        auto pocetak = m_glava;
        while (pocetak != nullptr){
            auto temp = pocetak->m_sljedeci;
            delete pocetak;
            pocetak = temp;
        }
    }

    void dodaj(T vrijednost){
        auto cvor = new CvorListe(vrijednost);
        if (m_glava == nullptr || vrijednost < m_glava->m_vrijednost){
            cvor->m_sljedeci = m_glava;
            m_glava = cvor;
            return;
        }

        auto tekuci = m_glava;
        while (tekuci->m_sljedeci != nullptr && tekuci->m_sljedeci->m_vrijednost < vrijednost){
            tekuci = tekuci->m_sljedeci;
        }

        cvor->m_sljedeci = tekuci->m_sljedeci;
        tekuci->m_sljedeci = cvor;
    }

    void brisiVece(T v){
        auto pokazivac_na_prethodni = &m_glava;
        auto tekuci = m_glava;
        while (tekuci != nullptr){
            if (tekuci->m_vrijednost > v){
                *pokazivac_na_prethodni = tekuci->m_sljedeci;
                delete tekuci;
                tekuci = *pokazivac_na_prethodni;
            }
            else {
                pokazivac_na_prethodni = &tekuci->m_sljedeci;
                tekuci = tekuci->m_sljedeci;
            }
        }
    }

    void brisiVece_v2(T v){
        auto pokazivac_na_prethodni = &m_glava;
        auto tekuci = m_glava;
        while (tekuci != nullptr){
            if (tekuci->m_vrijednost > v){
                auto temp = tekuci;
                *pokazivac_na_prethodni = tekuci->m_sljedeci;
                tekuci = tekuci->m_sljedeci;
                delete temp;
            }
            else {
                pokazivac_na_prethodni = &tekuci->m_sljedeci;
                tekuci = tekuci->m_sljedeci;
            }
        }
    }

    void brisiManje(T v){
        auto pokazivac_na_prethodni = &m_glava;
        auto tekuci = m_glava;
        while (tekuci != nullptr){
            if (tekuci->m_vrijednost < v){
                *pokazivac_na_prethodni = tekuci->m_sljedeci;
                delete tekuci;
                tekuci = *pokazivac_na_prethodni;
            }
            else {
                pokazivac_na_prethodni = &tekuci->m_sljedeci;
                tekuci = tekuci->m_sljedeci;
            }
        }
    }

    void dodaj_na_kraj(T vrijednost){
        auto novi_cvor = new CvorListe(vrijednost);
        if (m_glava == nullptr){
            m_glava = novi_cvor;
        }
        else {
            auto tekuci = m_glava;
            while (tekuci->m_sljedeci != nullptr){
                tekuci = tekuci->m_sljedeci;
            }

            tekuci->m_sljedeci = novi_cvor;
        }
    }

    friend Lista<T> operator+(Lista<T> &l1, Lista<T> &l2){
        Lista<T> rezultat;
        auto ptr1 = l1.m_glava;
        auto ptr2 = l2.m_glava;
        while (ptr1 != nullptr && ptr2 != nullptr){
            if (ptr1->m_vrijednost < ptr2->m_vrijednost){
                rezultat.dodaj_na_kraj(ptr1->m_vrijednost);
                ptr1 = ptr1->m_sljedeci;
            }
            else {
                rezultat.dodaj_na_kraj(ptr2->m_vrijednost);
                ptr2 = ptr2->m_sljedeci;
            }
        }

        while (ptr1 != nullptr){
            rezultat.dodaj_na_kraj(ptr1->m_vrijednost);
            ptr1 = ptr1->m_sljedeci;
        }

        while (ptr2 != nullptr){
            rezultat.dodaj_na_kraj(ptr2->m_vrijednost);
            ptr2 = ptr2->m_sljedeci;
        }

        return rezultat;
    }

    /*friend Lista<T> operator+(Lista<T> &l1, Lista<T> &l2){
        Lista<T> rezultat;
        auto ptr1 = l1.m_glava;
        auto ptr2 = l2.m_glava;
        while (ptr1 != nullptr){
            rezultat.dodaj(ptr1->m_vrijednost);
            ptr1 = ptr1->m_sljedeci;
        }
        while (ptr2 != nullptr){
            rezultat.dodaj(ptr2->m_vrijednost);
            ptr2 = ptr2->m_sljedeci;
        }

        return rezultat;
    }*/

    Lista<T> okreni(){
        CvorListe* prethodni = nullptr;
        auto trenutni = m_glava;
        while (trenutni != nullptr){
            auto sljedeci = trenutni->m_sljedeci;
            trenutni->m_sljedeci = prethodni;
            prethodni = trenutni;
            trenutni = sljedeci;
        }
        m_glava = prethodni;

        return *this;
    }

    /*
    void okreni() {
        CvorListe* prethodni = nullptr;
        auto trenutni = m_glava;
        while (trenutni != nullptr){
            auto sljedeci = trenutni->m_sljedeci;
            trenutni->m_sljedeci = prethodni;
            prethodni = trenutni;
            trenutni = sljedeci;
        }
        m_glava = prethodni;
    }
    */

    void test(){
        auto tekuci = m_glava;
        while (tekuci != nullptr){
            cout << tekuci->m_vrijednost << " ";
            tekuci = tekuci->m_sljedeci;
        }

        cout << endl;
    }
};

int main(){
    Lista<int> l1;
    l1.dodaj(2);
    l1.dodaj(1);
    l1.dodaj(5);
    l1.dodaj(3);
    l1.dodaj(4);

    Lista<int> l2;
    l2.dodaj(11);
    l2.dodaj(7);
    l2.dodaj(8);
    l2.dodaj(9);
    l2.dodaj(10);

    Lista<int> l3 = l1 + l2;

    l3.test();

    Lista<int> l4 = l3.okreni();

    l4.test();

    //l.brisiVece(3);
    //l4.brisiManje(3);

    //l4.test();

    return 0;
}