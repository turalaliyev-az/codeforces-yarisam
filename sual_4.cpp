#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

// Namizədlər siyahısını yaradan funksiya
vector<long long> get_candidates(long long n) {
    vector<long long> candidates;
    candidates.push_back(n);
    candidates.push_back(0);
    
    // 0-dan 30-cu bitə qədər yoxlayırıq (ədədlər 2^30-dan kiçikdir)
    for (int i = 0; i <= 30; ++i) {
        // Aşağı bitləri (0..i-1) təmizləmək üçün maska
        // Məsələn i=2 üçün maska ...111100 olur
        long long mask = ~((1LL << i) - 1);
        
        // Seçim 1: Truncate (Aşağı bitləri sadəcə sıfırla)
        long long lower_cleared = n & mask;
        candidates.push_back(lower_cleared);
        
        // Seçim 2: Round Up (Aşağı bitləri sıfırla və yuxarı qaldır)
        // Bu, növbəti 2^i qatına qaldırır
        long long rounded_up = lower_cleared + (1LL << i);
        candidates.push_back(rounded_up);
        
        // Seçim 3: One Less (Kəsilmiş versiyadan 1 çıx)
        // Bu çox vacibdir! Məsələn, 4 (100) -> 3 (011) keçidini təmin edir.
        if (lower_cleared > 0) {
            candidates.push_back(lower_cleared - 1);
        }
    }
    return candidates;
}

void solve() {
    long long x, y;
    cin >> x >> y;

    // x və y üçün bütün mümkün namizədləri yaradırıq
    vector<long long> cand_x = get_candidates(x);
    vector<long long> cand_y = get_candidates(y);

    long long min_cost = -1;
    long long best_p = 0, best_q = 0;

    // Bütün kombinasiyaları yoxlayırıq
    // Namizəd sayı hər biri üçün təxminən 90-dır, 90*90 = 8100 əməliyyat (çox sürətli)
    for (long long p : cand_x) {
        for (long long q : cand_y) {
            // Şərt: p və q ortaq bitə sahib olmamalıdır
            if ((p & q) == 0) {
                long long current_cost = abs(x - p) + abs(y - q);
                
                // Minimumu yenilə
                if (min_cost == -1 || current_cost < min_cost) {
                    min_cost = current_cost;
                    best_p = p;
                    best_q = q;
                }
            }
        }
    }

    cout << best_p << " " << best_q << endl;
}

int main() {
    // Sürətli giriş-çıxış
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}