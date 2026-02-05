#include <iostream>
#include <vector>
#include <string>

using namespace std;

void radix_sort(vector<string> &v){
    vector<vector<string>> t(256);

    int max_duzina = v[0].size();

    for (int i = 0; i < max_duzina; i++){
        for (auto x : v){
            auto index = x[max_duzina - i - 1];
            t[index].push_back(x);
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
    vector<string> v{"Abc", "Def", "Aba", "Cba", "DND", 
    "SOS", "Tst"};
    radix_sort(v);
    for (auto x : v) cout << x << " ";
    return 0;
}