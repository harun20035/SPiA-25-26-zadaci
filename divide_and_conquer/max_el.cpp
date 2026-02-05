#include <iostream>
#include <vector>

using namespace std;

int nadji_max(vector<int> &v, int p, int k){
    if (p == k){
        return v[p];
    }
    auto mid = (k + p) / 2;
    auto m1 = nadji_max(v, p, mid);
    auto m2 = nadji_max(v, mid + 1, k);

    if (m1 >= m2) return m1;
    else return m2;
}

int main(){
    vector<int> v{2,5,7,4,6,2,9,8,7,10};
    auto rez = nadji_max(v, 0, v.size() - 1);
    cout << rez << endl;
    return 0;
}