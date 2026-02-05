#include <iostream>
#include <vector>

using namespace std;

int nadji_cifru(int broj, int pozicija){
    for (int i = 0; i < pozicija; i++){
        broj /= 10;
    }

    return broj % 10;
}

void radixsort(vector<int> &A) {
    vector<vector<int>> t(10);
    //vector<vector<int>> t(16); // idemo hex

    // bilo 9 umjesto 7 
    // u hex prikazu za standardni int imamo 8 hex cifara
    for (int k = 0; k <= 9; k++) {
        
        for (auto v: A) {
            // int cifra = nadji_cifru(v,k);
            int cifra = nadji_cifru(v,k);
            t[cifra].push_back(v);
        }

        int pozicija_kopiranja = 0;
        for (auto& korpa: t)  {
            for (auto v: korpa) 
                A[pozicija_kopiranja++] = v;

            korpa.clear();
        }

        /*std::cout << "k=" << k;
        std::cout << ",A=" << A;
        std::cout << std::endl;*/
    }
}

int main(){
    vector<int> v = {170, 45, 75, 90, 802, 24, 2, 66};

    radixsort(v);

    cout << "Sortiran niz: ";
    for (int x : v) cout << x << " ";
    cout << endl;

    return 0;
}