#include <iostream>
#include <vector>
#include <string>

using namespace std;

void hell_et() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    int onsuz_da_var = 0;
    vector<int> birlerin_indeksleri;

    // Mövcud tələbələrin sayını və yerlərini tapırıq
    for (int i = 0; i < n; i++) {
        if (s[i] == '1') {
            onsuz_da_var++;
            birlerin_indeksleri.push_back(i);
        }
    }

    // HAL 1: Əgər heç kim yoxdursa (Bütün sətir 0-dır)
    if (onsuz_da_var == 0) {
        // Hər 3 yerdən birini doldurmalıyıq (1-ci, 4-cü və s.)
        // Düstur: (n + 2) / 3
        cout << (n + 2) / 3 << endl;
        return;
    }

    // HAL 2 və 3: Aralıqlar və Kənarlar
    int elave_lazim = 0;

    // 2.1 Sol tərəfdəki boşluq (İlk 1-ə qədər olan hissə)
    int sol_bosluq = birlerin_indeksleri[0];
    elave_lazim += (sol_bosluq + 1) / 3;

    // 2.2 Sağ tərəfdəki boşluq (Sonuncu 1-dən sonrakı hissə)
    int sag_bosluq = n - 1 - birlerin_indeksleri.back();
    elave_lazim += (sag_bosluq + 1) / 3;

    // 2.3 Ortadakı boşluqlar
    for (size_t i = 0; i < birlerin_indeksleri.size() - 1; i++) {
        // İki 1 arasındakı məsafə
        int cari_indeks = birlerin_indeksleri[i];
        int novbeti_indeks = birlerin_indeksleri[i + 1];
        
        // Aradakı sıfırların sayı
        int ara_bosluq = novbeti_indeks - cari_indeks - 1;
        
        // Ortadakı boşluqlar üçün düstur: k / 3
        elave_lazim += ara_bosluq / 3;
    }

    // Cavab: Mövcud olanlar + Bizim əlavə etdiklərimiz
    cout << onsuz_da_var + elave_lazim << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        hell_et();
    }
    return 0;
}