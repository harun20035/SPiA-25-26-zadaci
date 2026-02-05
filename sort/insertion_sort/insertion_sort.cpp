#include <iostream>
#include <vector>

using namespace std;

void insertion_sort(vector<int> &v){
    for (int i = 1; i < v.size(); i++){
        int j = i;

        while (j > 0 && v[j - 1] > v[j]){
            swap(v[j - 1], v[j]);
            j--;
        }
    }
}

int main(){
    vector<int> v{2,4,3,1,5,6,9,10,12,11,15};
    insertion_sort(v);

    for (int i = 0; i < v.size(); i++){
        cout << v[i] << " ";
    }

    return 0;
}