#include <iostream>
#include <vector>

using namespace std;

int nadji_cifru_hex(int broj, int pozicija) {
    return (broj >> (pozicija * 4)) & 0x0F;
}

void radix_hex(vector<int> &v){
    vector<vector<int>> t(16);

    for (int i = 0; i <= 7; i++){
        for (auto x : v){
            int cifra = nadji_cifru_hex(x, i);
            t[cifra].push_back(x);
        }

        auto p = 0;
        for (auto &e : t){
            for (auto &x : e){
                v[p++] = x;
            }
            e.clear();
        }
    }
}

int main(){
    vector<int> v{225, 125, 23, 15, 31, 11};
    radix_hex(v);
    for (auto x : v) cout << x << " ";
    return 0;
}