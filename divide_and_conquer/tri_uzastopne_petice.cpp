#include <iostream>
#include <vector>

using namespace std;

bool postoje_li_tri_uzastopne_petice_rek(vector<int> &v, int p, int k){
    if (p == k){
        return false;
    }

    if (p + 1 == k){
        return false;
    }

    if (p + 2 == k){
        if (v[p] == 5 && v[p+1] == 5 && v[k] == 5){
            return true;
        }
    }

    auto mid = (p + k) / 2;

    auto nasao = postoje_li_tri_uzastopne_petice_rek(v, p, mid);
    if (nasao){
        return true;
    }
    nasao = postoje_li_tri_uzastopne_petice_rek(v, mid + 1, k);
    if (nasao){
        return true;
    }

    if (mid - 1 >= p && mid + 1 <= k){
        if (v[mid - 1] == 5 && v[mid] == 5 && v[mid + 1] == 5){
            return true;
        }
    }
    if (mid - 2 >= p){
        if (v[mid - 2] == 5  && v[mid - 1] == 5 && v[mid] == 5){
            return true;
        }
    }
    if (mid + 2 <= k){
        if (v[mid] == 5  && v[mid + 1] == 5 && v[mid + 2] == 5){
            return true;
        }
    }

    return false;
}

bool postoje_li_tri_uzastopne_petice(vector<int> &v){
    if (v.size() < 3){
        throw invalid_argument("Niz mora imati 3 ili više elemenata");
    }

    return postoje_li_tri_uzastopne_petice_rek(v, 0, v.size() - 1);
}

int main(){
    try{
        vector<int>v{5,1,5,5,5};
        cout<<postoje_li_tri_uzastopne_petice(v);
    }catch(const char* msg){cout<<msg;}
return 0;}