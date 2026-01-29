#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

// Massivin düzülüb-düzülmədiyini yoxlayan funksiya
bool check(int n, const vector<int>& a, const vector<int>& b, int k, int min_val, int max_val) {
    // Tərpənə bilməyən "donmuş" dəyərlər bu aralıqdadır:
    // (max_val - k) < x < (min_val + k)
    // Çünki onların nə Min, nə də Max ilə fərqi k-ya çatmır.
    
    long long lower_limit = (long long)max_val - k;
    long long upper_limit = (long long)min_val + k;

    for (int i = 0; i < n; i++) {
        // Əgər ədəd bu aralığa düşürsə (donubsa)
        if (a[i] > lower_limit && a[i] < upper_limit) {
            // O mütləq öz doğru yerində (b[i]) olmalıdır
            if (a[i] != b[i]) {
                return false;
            }
        }
    }
    return true;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    int min_val = 1e9 + 7, max_val = -1;

    // Giriş və Min/Max tapılması
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (a[i] < min_val) min_val = a[i];
        if (a[i] > max_val) max_val = a[i];
    }

    // Massiv artıq sıralıdırsa, cavab sonsuzluq (-1)
    bool artiq_sirali = true;
    for (int i = 0; i < n - 1; i++) {
        if (a[i] > a[i+1]) {
            artiq_sirali = false;
            break;
        }
    }
    if (artiq_sirali) {
        cout << -1 << endl;
        return;
    }

    // Sıralanmış versiyanı (B massivi) yaradırıq
    vector<int> b = a;
    sort(b.begin(), b.end());

    // Binar Axtarış
    int sol = 0, sag = 1e9 + 7;
    int cavab = 0;

    while (sol <= sag) {
        int orta = sol + (sag - sol) / 2;
        if (check(n, a, b, orta, min_val, max_val)) {
            cavab = orta;
            sol = orta + 1; // Daha böyük k axtar
        } else {
            sag = orta - 1; // k çox böyükdür, azalt
        }
    }

    cout << cavab << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}