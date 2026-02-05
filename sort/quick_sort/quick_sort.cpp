#include <iostream>
#include <vector>

using namespace std;

void quick_sort_rek(vector<int> &v, int pocetak, int kraj){
    if (pocetak >= kraj){
        return;
    }

    auto sredina = (pocetak + kraj) / 2;
    auto pivot = v[sredina];

    swap(v[sredina], v[kraj]);
    auto i = pocetak;
    auto j = kraj - 1;

    while (true){
        while (v[i] < pivot){
            i++;
        }

        while (j >= pocetak && v[j] >= pivot){
            j--;
        }

        if (i >= j){
            break;
        }

        swap(v[i], v[j]);

        i++;
        j--;
    }

    swap(v[i], v[kraj]);

    quick_sort_rek(v, pocetak, i - 1);
    quick_sort_rek(v, i + 1, kraj);
}

void quick_sort(vector<int> &v){
    quick_sort_rek(v, 0, v.size() - 1);
}

int main(){
    vector<int> v = {5, 3, 4, 1, 2};

    quick_sort(v);

    for (int x : v) {
        cout << x << " ";
    }

    return 0;
}