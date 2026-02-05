#include <iostream>
#include <vector>

using namespace std;

void selection_sort(vector<int> &v){
    for (int i = 0; i < v.size() - 1; i++){
        auto index_najmanjeg = i;
        for (int j = i + 1; j < v.size(); j++){
            if (v[index_najmanjeg] > v[j]){
                index_najmanjeg = j;
            }
        }

        swap(v[i], v[index_najmanjeg]);
    }
}

int main(){
    vector<int> v = {5, 3, 4, 1, 2};

    selection_sort(v);

    for (int x : v) {
        cout << x << " ";
    }

    return 0;
}