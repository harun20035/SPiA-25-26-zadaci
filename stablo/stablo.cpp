#include <iostream>
#include <vector>

template<typename T>
class Stablo {

private:
    class Cvor {
    public:
        T m_vrijednost;
        Cvor* m_lijevi;
        Cvor* m_desni;
        
        Cvor(T vrijednost): 
            m_vrijednost(vrijednost), 
            m_lijevi(nullptr),
            m_desni(nullptr) {}
    };

    Cvor* m_glava;
public:
    Stablo(): m_glava(nullptr) {}

    void internoBrisiSve(Cvor* c) {
        if (c == nullptr) return;
        internoBrisiSve(c->m_lijevi);
        internoBrisiSve(c->m_desni);
        delete c;
    }

    
    ~Stablo() {
        internoBrisiSve(m_glava);
        m_glava = nullptr; // opcionalno
    }


    void Dodaj(T vrijednost) {
        Cvor* c = new Cvor(vrijednost);
        if (m_glava == nullptr) {
            m_glava = c;
            return;
        } 

        // m_glava != nullptr
        Cvor* tekuci = m_glava;
        while (true) {
            if (tekuci->m_vrijednost >= vrijednost) {
                // moram ici lijevo
                if (tekuci->m_lijevi == nullptr) {
                    tekuci->m_lijevi = c;
                    return;
                }
                tekuci = tekuci->m_lijevi;
            } else {
                // moram ici desno
                if (tekuci->m_desni == nullptr) {
                    tekuci->m_desni = c;
                    return;
                }
                tekuci = tekuci->m_desni;
            }
        }
    }

    void internoDodaj2(Cvor*& c, Cvor* novi) {
        if (c == nullptr) {
            c = novi;
        } else {
            if (c->m_vrijednost >= novi->m_vrijednost) 
                internoDodaj2(c->m_lijevi, novi);
            else
                internoDodaj2(c->m_desni, novi);
        }
    }

    void Dodaj2(T vrijednost) {
        internoDodaj2(m_glava, new Cvor(vrijednost));
    }

    void internoInfixIspisi(Cvor* c) {
        // infix - prvo lijeva strana, pa cvor, pa desna
        if (c == nullptr)
            return;

        internoInfixIspisi(c->m_lijevi);
        std::cout << c->m_vrijednost << " ";
        internoInfixIspisi(c->m_desni);
    }

    void InfixIspis() {
        internoInfixIspisi(m_glava);
        std::cout << "\n";
    }

    int internaVisinaCvora(Cvor* c) {
        if (c == nullptr) {
            return 0;
        }
        return 1 + std::max(internaVisinaCvora(c->m_lijevi), internaVisinaCvora(c->m_desni));

    }

    int VisinaStabla() {
        return internaVisinaCvora(m_glava);
    }

    bool internoDaLiPostoji(Cvor* c, T& vrijednost) {
        if (c == nullptr) 
            return false;
        
        if (c->m_vrijednost == vrijednost) 
            return true;
        
        if (c->m_vrijednost >= vrijednost) 
            return internoDaLiPostoji(c->m_lijevi, vrijednost);
        else
            return internoDaLiPostoji(c->m_desni, vrijednost);
    }

    bool DaLiPostoji(T vrijednost) {
        return internoDaLiPostoji(m_glava, vrijednost);
    }

    void Obrisi(T vrijednost) {
        Cvor* tekuci = m_glava;
        Cvor** pokazivac_na_tekuci = &m_glava;

        while (tekuci != nullptr) {
            if (tekuci->m_vrijednost == vrijednost) {
                break;
            }
            if (tekuci->m_vrijednost > vrijednost) {
                pokazivac_na_tekuci = &tekuci->m_lijevi;
                tekuci = tekuci->m_lijevi;
            }
            else {
                pokazivac_na_tekuci = &tekuci->m_desni;
                tekuci = tekuci->m_desni;
            }
        }

        if (tekuci == nullptr)
            throw std::runtime_error("Nisam nasao");

        // dakle, treba da brisemo tekuci
        if (tekuci->m_lijevi == nullptr && tekuci->m_desni == nullptr) {
            *pokazivac_na_tekuci = nullptr;
        } else if (tekuci->m_lijevi == nullptr) { // && tekuci->m_desni != nullptr) {
            // u ovom slucaju, tekuci->m_desni != nullptr
            *pokazivac_na_tekuci = tekuci->m_desni;
        } else if (tekuci->m_desni == nullptr) {
            *pokazivac_na_tekuci = tekuci->m_lijevi;
        } else {
            *pokazivac_na_tekuci = tekuci->m_desni;
            auto minimalni = tekuci->m_desni;
            // inicijalno, minimalni != nullptr
            while (minimalni->m_lijevi != nullptr)
                minimalni = minimalni->m_lijevi;

            minimalni->m_lijevi = tekuci->m_lijevi;
        }
        
        delete tekuci;
    }

    T Min() {
        if (m_glava == nullptr) 
            throw std::runtime_error("Stablo je prazno");

        Cvor* tekuci = m_glava;
        while (tekuci->m_lijevi != nullptr) 
            tekuci = tekuci->m_lijevi;

        // u ovom trenutku vrijedi: tekuci->m_lijevi == nullptr i tekuci != nullptr
        return tekuci->m_vrijednost;
    }

    T Max() {
        if (m_glava == nullptr) 
            throw std::runtime_error("Stablo je prazno");

        Cvor* tekuci = m_glava;
        while (tekuci->m_desni != nullptr) 
            tekuci = tekuci->m_desni;

        // u ovom trenutku vrijedi: tekuci->m_desni == nullptr i tekuci != nullptr
        return tekuci->m_vrijednost;
    }

    int Dijametar() {
        if (m_glava == nullptr) {
            return 0;
        }
        
    }

    T nadji_zdesna(bool (*f)(T)){
        return internoNadjiZdesna(f, m_glava);
    }

    void internoVratiListove(Cvor* c, std::vector<T>& v){
        if (c == nullptr){
            return;
        }
        if (c->m_lijevi == nullptr && c->m_desni == nullptr){
            v.push_back(c->m_vrijednost);
            return;
        }

        internoVratiListove(c->m_lijevi, v);
        internoVratiListove(c->m_desni, v);
    }

    std::vector<T> vrati_listove(){
        if (m_glava == nullptr){
            throw std::domain_error("Stablo je prazno");
        }
        std::vector<T> listovi;
        internoVratiListove(m_glava, listovi);
        return listovi;
    }

    void internoPreorderIspisi(Cvor* c){
        if (c == nullptr) return;
        std::cout << c->m_vrijednost << " ";
        internoPreorderIspisi(c->m_lijevi);
        internoPreorderIspisi(c->m_desni);
    }

    void PreorderIspis(){
        internoPreorderIspisi(m_glava);
        std::cout << std::endl;
    }

    void internoPostorderIspisi(Cvor* c){
        if (c == nullptr) return;
        internoPostorderIspisi(c->m_lijevi);
        internoPostorderIspisi(c->m_desni);
        std::cout << c->m_vrijednost << " ";
    }

    void PostorderIspis(){
        internoPostorderIspisi(m_glava);
        std::cout << std::endl;
    }


};

int main() {
    Stablo<int> s;
    s.Dodaj2(10);
    s.Dodaj2(50);
    s.Dodaj2(25);
    s.Dodaj2(30);
    s.Dodaj2(1);
    s.Dodaj2(45);
    s.Dodaj2(80);

    std::vector<int> listovi;
    listovi = s.vrati_listove();

    for (int i = 0; i < listovi.size(); i++){
        std::cout << listovi[i] << " ";
    }
    std::cout << std::endl;

    s.InfixIspis();

    s.Obrisi(10);

    s.InfixIspis();

    // std::cout << "\n" << s.VisinaStabla() << "\n" << "\n";

    // std::cout << s.DaLiPostoji(46) << "\n";

    // std::cout << "Minimum je " << s.Min() << "\n";
    // std::cout << "Maksimum je " << s.Max() << "\n";

    return 0;
}