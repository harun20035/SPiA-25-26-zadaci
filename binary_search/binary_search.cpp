#include <iostream>
#include <vector>

using namespace std;

// VERZIJA KADA NE UKLJUČUJEMO SREDINU U REKURZIJU I TADA NAM TREBAJU DVA DODATNA IF-A JER SE MOŽE DESITI nadji_rekurzivno(v, 0, -1, element) kad je
// pocetak = 0 i kraj = 0 jer sredina (odnosno kraj sa lijeve strane je 0 pa je 0 - 1 = -1)
bool nadji_rekurzivno(vector<int> &v, int pocetak, int kraj, int element){
    auto sredina = (pocetak + kraj) / 2;

    if (v[sredina] == element){
        return true;
    }

    if (v[sredina] > element){
        if (sredina > pocetak)
            return nadji_rekurzivno(v, pocetak, sredina - 1, element);
    }
    else if (v[sredina] < element){
        if (sredina < kraj)
            return nadji_rekurzivno(v, sredina + 1, kraj, element);
    }

    return false;
}

// NEŠTO SPORIJA VERZIJA KADA UKLJUČUJEMO SREDINU U REKURZIJU I NE TREBAMO DODATNE IF-OVE
bool nadji_rekurzivno_sa_sredinom(vector<int> &v, int pocetak, int kraj, int element){
    if (pocetak == kraj){
        if (v[pocetak] == element) return true;
        return false;
    }
    
    auto sredina = (pocetak + kraj) / 2;
    
    if (v[sredina] == element) return true;
    
    if (v[sredina] > element){
        return nadji_rekurzivno(v, pocetak, sredina, element);
    }
    else {
        return nadji_rekurzivno(v, sredina + 1, kraj, element);
    }
}

bool nadji(vector<int> &v, int element){
    if (v.size() == 0){
        return false;
    }
    return nadji_rekurzivno(v, 0, v.size() - 1, element);
}

int main(){
    std::vector<int> v{1, 5, 8, 10, 25, 33, 46, 65, 89};

    std::cout << nadji(v, 47);

    return 0;
}