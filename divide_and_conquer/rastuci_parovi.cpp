#include <iostream>
#include <vector>

using namespace std;

int broj_parova_rek(vector<int> &v, int p, int k){
    if (p == k){
        return 0;
    }
    if (p + 1 == k){
        if (v[p] < v[k]){
            return 1;
        }
    }

    auto mid = (p + k) / 2;
    auto broj_lijevo = broj_parova_rek(v, p, mid - 1);
    auto broj_desno = broj_parova_rek(v, mid + 1, k);

    auto ukupno = broj_lijevo + broj_desno;

    if (p < mid){
        if (v[mid - 1] < v[mid]){
            ukupno++;
        }
    }

    if (mid < k){
        if (v[mid] < v[mid + 1]){
            ukupno++;
        }
    }

    return ukupno;
     
}

int broj_parova(vector<int> &v){
    if (v.size() < 2){
        return 0;
    }

    return broj_parova_rek(v, 0, v.size() - 1);
}

int main(){
    vector<int> v{1,5, 6, 7, 4, 2, 3, 4};
    cout << broj_parova(v);
    return 0;
}