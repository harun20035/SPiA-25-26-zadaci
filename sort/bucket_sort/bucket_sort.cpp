#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void bucket_sort(vector<int>& A) {
    int n = A.size();
    int broj_korpi = 10;              // npr. 10 korpi
    int max_vrijednost = 100;         // pretpostavka: 0–99

    vector<vector<int>> korpe(broj_korpi);

    // 1. Raspodjela elemenata u korpe
    for (int x : A) {
        int indeks = (x * broj_korpi) / max_vrijednost;
        if (indeks == broj_korpi) indeks--; // sigurnost
        korpe[indeks].push_back(x);
    }

    // 2. Sortiranje svake korpe
    for (auto& korpa : korpe) {
        sort(korpa.begin(), korpa.end()); // može i insertion sort
    }

    // 3. Spajanje korpi nazad u A
    int p = 0;
    for (auto& korpa : korpe) {
        for (int x : korpa) {
            A[p++] = x;
        }
    }
}

int main() {
    vector<int> v = {42, 5, 33, 17, 88, 1, 23, 59, 10};

    bucket_sort(v);

    for (int x : v)
        cout << x << " ";

    return 0;
}
