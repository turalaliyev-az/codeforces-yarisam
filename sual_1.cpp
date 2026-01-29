#include <iostream>
#include <vector>

using namespace std;

void hell_et() {
    int n;
    cin >> n;
    
    vector<int> p(n);
    int sol = 1;      // Ən kiçik ədəd (Left pointer)
    int sag = n;      // Ən böyük ədəd (Right pointer)
    
    // Massivi sondan əvvələ doğru doldururuq
    for (int i = n - 1; i >= 0; i--) {
        // Alqoritm: Bir dəfə sağdan, bir dəfə soldan götür
        // (n - 1 - i) ifadəsi bizə sondan neçənci addım olduğunu deyir.
        // Cüt addımlarda Sağdan, tək addımlarda Soldan götürürük.
        if ((n - 1 - i) % 2 == 0) {
            p[i] = sag;
            sag--;
        } else {
            p[i] = sol;
            sol++;
        }
    }
    
    // Nəticəni çap et
    for (int i = 0; i < n; i++) {
        cout << p[i] << " ";
    }
    cout << endl;
}

int main() {
    // Sürətli giriş-çıxış üçün
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        hell_et();
    }
    return 0;
}