#include <iostream>
#include <vector>

using namespace std;

void counting_sort(vector<int> &v){
    vector<int> korpa(100, 0);

    for (auto e : v){
        korpa[e]++;
    }

    auto p = 0;
    for (int i = 0; i < 100; i++){
        auto e = korpa[i];
        for (int j = 0; j < e; j++){
            v[p++] = i;
        }
    }
}

int main(){
    vector<int> v = {5, 3, 4, 1, 2};

    counting_sort(v);

    for (int x : v) {
        cout << x << " ";
    }

    return 0;
}