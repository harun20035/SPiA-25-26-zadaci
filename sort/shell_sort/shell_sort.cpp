#include <iostream>
#include <vector>

using namespace std;

void shell_sort(vector<int> &v){
    auto gap = v.size() / 2;
    while (gap != 0){
        for (int i = gap; i < v.size(); i++){
            int j = i;

            while ((j >= gap) && (v[j - gap] > v[j])){
                swap(v[j - gap], v[j]);
                j -= gap;
            }
        }
        gap /= 2;
    }
}

int main(){
    vector<int> v{2,4,3,1,5,6,9,10,12,11,15};
    shell_sort(v);

    for (int i = 0; i < v.size(); i++){
        cout << v[i] << " ";
    }

    return 0;
}