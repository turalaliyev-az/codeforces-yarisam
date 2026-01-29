#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    cin >> n;
    
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    
    string s;
    cin >> s;
    
    // waiting_list: Açar istifadə etdiyimiz qapıların "Qazancı" (Wait - Cost)
    // Qazanc = (Bu qapıda gözləməli olduğumuz vaxt) - (Açarı bura gətirmək üçün çəkdiyimiz əziyyət)
    priority_queue<long long, vector<long long>, greater<long long>> used_keys;
    
    long long current_time = 0;
    int keys = 0;
    
    for (int i = 0; i < n; ++i) {
        // 1. Yeni otağa keçdik (1 saniyə)
        current_time++;
        
        // 2. Açar tapdıqsa
        if (s[i] == '1') {
            keys++;
        }
        
        // 3. Qapıdakı potensial gözləmə vaxtı
        long long wait_time = max(0LL, a[i] - current_time);
        
        // 4. Açarın daşınma xərci (Fetch Cost)
        // Əgər bizdə birdən çox açar varsa, bu qapını açmaq üçün birini istifadə edirik,
        // digərlərini isə sonrakı otağa keçirmək üçün geri qayıdıb gətirməliyik.
        // Hər əlavə açar 2 saniyə itki deməkdir.
        // Cost = 2 * max(0, keys - 1)
        long long fetch_cost = 0;
        if (keys > 0) {
            fetch_cost = 2LL * (keys - 1);
        }
        
        // Strategiya:
        // A. Əgər açarımız varsa (keys > 0), onu istifadə etmək sərfəlidirmi?
        // B. Əgər açarımız yoxdursa, keçmişdə istifadə etdiyimiz bir açarı "geri qaytarıb" (swap) burada işlədə bilərikmi?
        
        // Biz həmişə cari qapı üçün ən yaxşı variantı (gözləmək vs açar işlətmək) seçirik
        // və gələcəkdə daha pis vəziyyət olsa, bu qərarı dəyişə bilərik (Priority Queue ilə).
        
        if (keys > 0) {
            // Açarımız var. İstifadə edirik.
            // Amma bu istifadənin "effektivliyini" yadda saxlayırıq.
            // Effektivlik = wait_time - fetch_cost.
            // Əgər gələcəkdə daha böyük wait_time olsa, bu açarı orda işlətmək üçün burdakı qərarı ləğv edərik.
            
            // Cari vaxta "daşıma xərci"ni əlavə edirik (çünki açarı bura qədər gətirdik və istifadə etdik)
            current_time += fetch_cost;
            keys--; // Açar istifadə olundu
            
            // Qazancımızı qeyd edirik
            used_keys.push(wait_time - fetch_cost);
        } else {
            // Açarımız yoxdur. İki seçim var:
            // 1. Gözləmək (wait_time qədər)
            // 2. Keçmişdən açar "oğurlamaq" (Swap)
            
            long long best_swap_gain = -1e18; // Mənfi sonsuzluq
            if (!used_keys.empty()) {
                best_swap_gain = used_keys.top();
            }
            
            // İndiki vəziyyətdə açar əldə etməyin xərci:
            // Swap etsək, keçmişdə qazandığımız best_swap_gain-i itiririk,
            // əvəzinə indiki wait_time-ı qazanırıq və fetch_cost (0) ödəyirik.
            // Yeni Qazanc = wait_time - 0 = wait_time.
            // Swap sərfəlidir əgər: wait_time > best_swap_gain.
            
            if (!used_keys.empty() && wait_time > best_swap_gain) {
                // Swap edirik! Keçmişdəki o qapıda gözləməli olacağıq, amma burda açar işlədirik.
                // Vaxt dəyişimi: best_swap_gain qədər artır (keçmiş borcu ödəyirik), wait_time qədər azalır (burda gözləmirik).
                // Riyazi olaraq: current_time += best_swap_gain (itirilən qazanc)
                // fetch_cost burada 0-dır, ona görə əlavə edilmir.
                
                current_time += best_swap_gain;
                used_keys.pop();
                used_keys.push(wait_time); // Yeni qazancı əlavə edirik
            } else {
                // Swap sərfəli deyil. Sadəcə gözləyirik.
                current_time += wait_time;
            }
        }
        
        cout << current_time << " ";
    }
    cout << endl;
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