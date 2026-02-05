#include <iostream>
#include <vector>

using namespace std;

void bubble_sort(vector<int>& v){
    for (int i = 0; i < v.size() - 1; i++){
        for (int j = 0; j < v.size() - 1 - i; j++){
            if (v[j] > v[j + 1]){
                swap(v[j], v[j+1]);
            }
        }
    }
}

int main(){
    vector<int> v = {5, 3, 8, 1, 2};
    bubble_sort(v);

    for (int x : v)
        cout << x << " ";

    return 0;
}