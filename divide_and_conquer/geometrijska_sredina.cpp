#include <iostream>
#include <vector>

using namespace std;

int nadji_rek(vector<int> &v, int p, int k){
    if (p == k){
        return 0;
    }
    if (p + 1 == k){
        return 0;
    }
    if (p + 2 == k){
        if (v[p + 1] * v[p + 1] == v[p] * v[k]){
            return 1;
        }
    }

    auto mid = (p + k) / 2;

    auto lijevi = nadji_rek(v, p, mid);
    auto desni = nadji_rek(v, mid + 1, k);

    auto ukupno = lijevi + desni;

    if ((p <= mid - 1) && (mid + 1 <= k)){
        if (v[mid] * v[mid] == v[mid - 1] * v[mid + 1]){
            ukupno++;
        }
    }

    if (mid + 2 <= k){
        if (v[mid + 1] * v[mid + 1] == v[mid] * v[mid + 2]){
            ukupno++;
        }
    }

    return ukupno;
}

int nadji(vector<int> &v){
    if (v.size() < 3){
        return 0;
    }

    return nadji_rek(v, 0, v.size() - 1);
}

int main(){
    vector<int> v{2,4,8};
    vector<int> v1{1,3,9,27};
    cout << nadji(v) << endl;
    cout << nadji(v1);
    return 0;
}