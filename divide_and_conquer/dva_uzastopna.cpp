#include <iostream>
#include <vector>

using namespace std;

bool uzastopni_rek(vector<int> &v, int p, int k){
    if (p == k){
        return 0;
    }

    if (p + 1 == k){
        if (v[p] == v[k]){
            return true;
        }
    }

    auto mid = (p + k) / 2;

    auto nasao = uzastopni_rek(v, p, mid);

    if (nasao) return true;

    nasao = uzastopni_rek(v, mid + 1, k);

    if (nasao) return true;

    if (v[mid] == v[mid + 1]) return true;

    return false;
}

bool uzastopni(vector<int> &v){
    if (v.size() < 2){
        return false;
    }

    return uzastopni_rek(v, 0, v.size() - 1);
}

int main(){
    vector<int> v{1,3,3,2};
    vector<int> v1{1,2,3,4};
    cout << uzastopni(v) << endl;
    cout << uzastopni(v1);
    return 0;
}