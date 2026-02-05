#include <iostream>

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

        ~CvorListe() {
            std::cout << "Poziv destruktor cvora " << m_vrijednost << std::endl;
            // m_sljedeci = nullptr;
        }
    };

    CvorListe* m_glava;
public:
    Lista():
        m_glava(nullptr) 
    {}

    ~Lista() {
        std::cout << "Poziv destruktor liste" << std::endl;

        auto pocetak = m_glava;
        while (pocetak != nullptr) {
            auto temp = pocetak->m_sljedeci;
            delete pocetak;
            pocetak = temp;
        }
        // ne treba m_glava = nullptr;
    }

    void dodaj(const T vrijednost) {
        auto cvor = new CvorListe(vrijednost);
        cvor->m_sljedeci = m_glava;
        m_glava = cvor;
    }

    void dodaj_na_kraj(const T vrijednost) {
        auto novi_cvor = new CvorListe(vrijednost);

        if (m_glava == nullptr) {
            m_glava = novi_cvor;
        } else {
            auto tekuci = m_glava;
            while (tekuci->m_sljedeci != nullptr)
                tekuci = tekuci->m_sljedeci;

            // ovdje tekuci pokazuje na posljednji cvor liste
            tekuci->m_sljedeci = novi_cvor;
        }
    }

    void dodaj_na_kraj2(const T vrijednost) {
        auto novi_cvor = new CvorListe(vrijednost);
        auto pokazivac_na_tekuci = &m_glava;
        auto tekuci = m_glava;

        while (tekuci != nullptr) {
            pokazivac_na_tekuci = &tekuci->m_sljedeci;
            tekuci = tekuci->m_sljedeci;
        }

        *pokazivac_na_tekuci = novi_cvor;
    }

    void obrisi(const T vrijednost) {
        auto tekuci = m_glava;
        auto pokazivac_na_prethodni = &m_glava;

        while (tekuci != nullptr) {
            if (tekuci->m_vrijednost == vrijednost) {
                // bingo! nasli smo nas element
                *pokazivac_na_prethodni = tekuci->m_sljedeci;
                delete tekuci;
                return;
            }

            pokazivac_na_prethodni = &tekuci->m_sljedeci;
            tekuci = tekuci->m_sljedeci;
        }

        throw std::invalid_argument("Ne postoji takav element");
    }


    void obrisi2(const T vrijednost) {
        auto tekuci = m_glava;
        CvorListe* prethodni = nullptr;

        while (tekuci != nullptr) {
            if (tekuci->m_vrijednost == vrijednost) {
                // bingo! nasli smo nas element
                if (prethodni == nullptr)
                    m_glava = tekuci->m_sljedeci;
                else
                    prethodni->m_sljedeci = tekuci->m_sljedeci;

                delete tekuci;
                return;
            }

            prethodni = tekuci;
            tekuci = tekuci->m_sljedeci;
        }

        throw std::invalid_argument("Ne postoji takav element");
    }


    void test() {
        auto pocetak = m_glava;
        while (pocetak != nullptr) {
            std::cout << pocetak->m_vrijednost << " ";
            pocetak = pocetak->m_sljedeci;
        }
        std::cout << std::endl;
    }

    class IteratorListe {
    private:
        CvorListe* m_cvor;
    public:
        IteratorListe(CvorListe* cvor):
            m_cvor(cvor) 
        {
        }

        IteratorListe& operator++() {
            if (m_cvor != nullptr)
                m_cvor = m_cvor->m_sljedeci;

            return *this;
        }

        T& operator*() {
            return m_cvor->m_vrijednost;
        }

        bool operator!=(IteratorListe& desni) {
            // lijeva strana nam je this
            return m_cvor != desni.m_cvor;
        }
    };

    IteratorListe begin() { return IteratorListe(m_glava); }
    IteratorListe end() { return IteratorListe(nullptr); }
};


int main() {
    Lista<int> l;
    l.dodaj(10);
    l.dodaj(20);
    l.dodaj(30);

    l.dodaj_na_kraj(123);
    l.dodaj_na_kraj(234);

    //l.dodaj_na_kraj2(345);

    for (auto x: l) 
        std::cout << x << " ";
    std::cout << std::endl;

    l.obrisi(123);
    l.obrisi(30);
    //l.obrisi2(345);

    l.test();
    std::cout << "Ispis -----" << std::endl;
    for (auto x: l) 
        std::cout << x << " ";
    std::cout << std::endl << "Kraj ispisa ------ " << std::endl;

    return 0;
}
