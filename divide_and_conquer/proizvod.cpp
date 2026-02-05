#include <iostream>
#include <vector>

using namespace std;

int proizvod_rekurzivno(vector<int> &v, int pocetak, int kraj){
    if (pocetak == kraj){
        return v[pocetak];
    }
    if (pocetak + 1 == kraj){
        return v[pocetak] * v[kraj];
    }

    auto mid = (pocetak + kraj) / 2;

    auto lijeviProizvod = proizvod_rekurzivno(v, pocetak, mid - 1);
    auto desniProizvod = proizvod_rekurzivno(v, mid + 1, kraj);

    return lijeviProizvod * v[mid] * desniProizvod;
}

int proizvod(vector<int> &v){
    if (v.size() == 0){
        return 0;
    }
    return proizvod_rekurzivno(v, 0, v.size() - 1);
}

int main() {
    vector<int> v{1,2,3,4,5,6,7,8,9,10};
    cout << proizvod(v) << endl;
    return 0;
}