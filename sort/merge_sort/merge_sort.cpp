#include <iostream>
#include <vector>

using namespace std;

void merge_sort(vector<int> &v){
    auto duzina = v.size();

    if (duzina == 1){
        return;
    }

    auto duzina_prvog = v.size() / 2;
    vector<int> v1(duzina_prvog);
    vector<int> v2(duzina - duzina_prvog);

    auto p = 0;
    while (p < v1.size()){
        v1[p] = v[p];
        p++;
    }

    while (p < v.size()){
        v2[p - duzina_prvog] = v[p];
        p++;
    }

    merge_sort(v1);
    merge_sort(v2);

    p = 0;
    auto p1 = 0; auto p2 = 0;

    while (p1 < v1.size() && p2 < v2.size()){
        if (v1[p1] < v2[p2]){
            v[p++] = v1[p1];
            p1++;
        }
        else {
            v[p++] = v2[p2];
            p2++;
        }
    }

    while (p1 < v1.size()){
        v[p++] = v1[p1++];
    }

    while (p2 < v2.size()){
        v[p++] = v2[p2++];
    }
}

int main(){
    vector<int> v{1, 9, 2, 10, 3, 11, 4, 12, 5, 13, 6, 14, 7, 15, 8, 16};
    merge_sort(v);

    for (int i = 0; i < v.size(); i++){
        cout << v[i] << " ";
    }
    return 0;
}