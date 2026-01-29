#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

long long MOD = 998244353;

// Xətt seqmentini təmsil edən struktur
// S = k * c + b, burada c [l, r] aralığındadır
struct Segment {
    long long k, b;
    long long l, r;
    
    // Sıralamaq üçün operator (Merge üçün lazımdır)
    bool operator<(const Segment& other) const {
        if (k != other.k) return k < other.k;
        if (b != other.b) return b < other.b;
        return l < other.l;
    }
};

void solve() {
    int n;
    long long x, y;
    cin >> n >> x >> y;
    string s;
    cin >> s;

    // Başlanğıc vəziyyət: c=0, S=0. Xətt: S = 0*c + 0, c in [0, 0]
    vector<Segment> segments;
    segments.push_back({0, 0, 0, 0});

    for (char ch : s) {
        vector<Segment> next_segments;
        
        // Mövcud seqmentləri emal edirik
        for (const auto& seg : segments) {
            // Əgər '0' və ya '?' olarsa
            if (ch == '0' || ch == '?') {
                // c_new = c + x
                // S_new = S + c_new = (k*c + b) + (c + x) 
                // c = c_new - x
                // S_new = k*(c_new - x) + b + c_new = (k+1)*c_new + (b - k*x)
                next_segments.push_back({seg.k + 1, seg.b - seg.k * x, seg.l + x, seg.r + x});
            }
            
            // Əgər '1' və ya '?' olarsa
            if (ch == '1' || ch == '?') {
                // c_new = y - c
                // S_new = S + c_new = (k*c + b) + c_new
                // c = y - c_new
                // S_new = k*(y - c_new) + b + c_new = (1-k)*c_new + (b + k*y)
                // İnterval [l, r] -> [y-r, y-l] (tərsinə çevrilir)
                next_segments.push_back({1 - seg.k, seg.b + seg.k * y, y - seg.r, y - seg.l});
            }
        }

        // Merge mərhələsi (Optimizasiya)
        if (next_segments.empty()) {
            segments = next_segments;
            continue;
        }

        sort(next_segments.begin(), next_segments.end());

        vector<Segment> merged;
        merged.push_back(next_segments[0]);

        for (size_t i = 1; i < next_segments.size(); ++i) {
            Segment& curr = merged.back();
            Segment& next = next_segments[i];

            // Eyni xətt üzərindədirsə və intervallar kəsişirsə və ya bitişikdirsə
            // Qeyd: Tam ədədlər olduğu üçün r + 1 >= l şərti bitişikliyi yoxlayır
            if (curr.k == next.k && curr.b == next.b && curr.r + 1 >= next.l) {
                curr.r = max(curr.r, next.r);
            } else {
                merged.push_back(next);
            }
        }
        segments = merged;
    }

    // Yekun nəticələri hesablamaq
    // İndi bizdə (c, S) əlaqələri var. Bizə yalnız S dəyərlərinin intervalları lazımdır.
    // S = k*c + b. c in [l, r].
    // S dəyərləri [k*l + b, k*r + b] (k > 0) və ya [k*r + b, k*l + b] (k < 0) olacaq.
    
    vector<pair<long long, long long>> sum_intervals;
    for (const auto& seg : segments) {
        long long s_start = seg.k * seg.l + seg.b;
        long long s_end = seg.k * seg.r + seg.b;
        
        if (s_start > s_end) swap(s_start, s_end);
        sum_intervals.push_back({s_start, s_end});
    }

    if (sum_intervals.empty()) {
        cout << 0 << endl;
        return;
    }

    sort(sum_intervals.begin(), sum_intervals.end());

    // Cəm intervallarını birləşdir
    vector<pair<long long, long long>> final_intervals;
    final_intervals.push_back(sum_intervals[0]);

    // Paritet yoxlanışı
    // Əgər x və y eyni paritetlidirsə, addım 2-dir (hamısı tək və ya hamısı cüt).
    // Əgər fərqlidirsə, addım 1-dir.
    // Lakin, "eyni paritet" halında belə, bütün mümkün S-lər eyni paritetə sahib olacaq.
    // Ona görə də intervalların birləşməsi (merge) məntiqi dəyişmir.
    // Sadəcə son cəmi hesablayarkən addımı nəzərə almalıyıq.
    
    long long step = 1;
    if ((x % 2 + 2) % 2 == (y % 2 + 2) % 2) {
        step = 2;
    }

    // QEYD: İntervalları birləşdirərkən diqqətli olmalıyıq.
    // Əgər step=2-dirsə, [10, 20] və [21, 31] birləşə bilməz, çünki arada 21 (tək) yoxdur.
    // Amma isbat olunub ki, step=2 halında bütün S-lər eyni paritetə malikdir.
    // Yəni 21 kimi ədəd heç vaxt yarana bilməz.
    // Ona görə də adi birləşdirmə (step nəzərə alaraq) kifayətdir.

    for (size_t i = 1; i < sum_intervals.size(); ++i) {
        auto& curr = final_intervals.back();
        auto& next = sum_intervals[i];

        // Əgər interval kəsişirsə və ya 'step' qədər yaxındırsa
        if (curr.second + step >= next.first) {
            curr.second = max(curr.second, next.second);
        } else {
            final_intervals.push_back(next);
        }
    }

    long long total_sum = 0;
    
    for (auto p : final_intervals) {
        long long L = p.first;
        long long R = p.second;
        
        // Sayı: (R - L) / step + 1
        long long count = (R - L) / step + 1;
        count %= MOD;
        
        // Silsilə cəmi: count * (L + R) / 2
        long long sum_first_last = (L % MOD + R % MOD) % MOD;
        // Mənfi ədədlər üçün modulu düzəldək
        sum_first_last = (sum_first_last + MOD) % MOD;

        long long current_segment_sum = (count * sum_first_last) % MOD;
        // Bölmə 2: (a * inv(2)) % MOD. inv(2) = (MOD+1)/2
        current_segment_sum = (current_segment_sum * ((MOD + 1) / 2)) % MOD;

        total_sum = (total_sum + current_segment_sum) % MOD;
    }

    cout << total_sum << endl;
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