#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int najveca_razlika_rek(vector<int> &v, int p, int k){
    if (p == k){
        return 0;
    }
    if (p + 1 == k){
        return abs(v[p] - v[k]);
    }

    auto mid = (p + k) / 2;

    auto najveca_lijevo = najveca_razlika_rek(v, p, mid);
    auto najveca_desno = najveca_razlika_rek(v, mid + 1, k);

    auto najveca = max(najveca_lijevo, najveca_desno);

    if (abs(v[mid] - v[mid + 1]) > najveca){
        najveca = abs(v[mid] - v[mid + 1]);
    }

    return najveca;
}

int najveca_razlika(vector<int> &v){
    if (v.size() < 2){
        return 0;
    }

    return najveca_razlika_rek(v, 0, v.size() - 1);
}

int main(){
    vector<int> v{5,1,3,10};
    cout << najveca_razlika(v);
    return 0;
}