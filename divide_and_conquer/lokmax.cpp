#include <iostream>
#include <vector>

using namespace std;

bool lok_max(vector<int> &v, int pocetak, int kraj, int &m){
    if (pocetak == kraj){
        return false;
    }
    if (pocetak + 1 == kraj){
        return false;
    }
    if (pocetak + 2 == kraj){
        if (v[pocetak + 1] > v[pocetak] && v[pocetak + 1] > v[kraj]){
            m = v[pocetak + 1];
            return true;
        }
    }

    auto mid = (pocetak + kraj) / 2;
    
    auto nasao = lok_max(v, pocetak, mid, m);

    if (nasao){
        return true;
    }

    nasao = lok_max(v, mid + 1, kraj, m);

    if (nasao){
        return true;
    }

    if (v[mid] > v[mid - 1] && v[mid] > v[mid + 1]){
        m = v[mid];
        return true;
    }

    if (v[mid + 1] > v[mid] && v[mid + 1] > v[mid + 2]){
        m = v[mid + 1];
        return true;
    }

    return false;
}

int main(){
    vector<int> v{2,5,7,4,6,2,9,8,7,10};

    int m;

    lok_max(v, 0, v.size() - 1, m);

    cout << m << endl;

    return 0;
}