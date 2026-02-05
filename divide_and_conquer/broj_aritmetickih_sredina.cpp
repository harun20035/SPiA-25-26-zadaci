#include <iostream>
#include <vector>

using namespace std;

int broj_aritmetickih_rek(vector<int> &v, int pocetak, int kraj){
    if (kraj - pocetak <= 1) {
        return 0;
    } else if (pocetak + 2 == kraj){
            if (2 * v[pocetak + 1] == v[pocetak] + v[kraj]){
             return 1;
            }
            return 0;
        }

    auto mid = pocetak + kraj / 2;

    auto brojLijevo = broj_aritmetickih_rek(v, pocetak, mid);
    auto brojDesno = broj_aritmetickih_rek(v, mid + 1, kraj);
    auto ukupanBroj = brojLijevo + brojDesno;

    if (2 * v[mid] == v[mid - 1] + v[mid + 1]){
        ukupanBroj++;
    }

    if (2 * v[mid + 1] == v[mid] + v[mid + 2]){
        ukupanBroj++;
    }

    return ukupanBroj;

}

int broj_aritmetickih(vector<int> &v){
    if (v.size() < 3){
        return 0;
    }
    return broj_aritmetickih_rek(v, 0, v.size() - 1);
}

int main(){
    vector<int> v{0,2,4,3,5,7,2};
    vector<int> v2{1,2,3,4,5,6};

    cout << broj_aritmetickih(v) << endl;
    cout << broj_aritmetickih(v2);
}