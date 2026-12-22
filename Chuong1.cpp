
#include <bits/stdc++.h>
using namespace std;

long long memo[61][61];

// 1. Thap Ha Noi
void hanoi(int n, char A, char B, char C, long long &dem) {
    if (n == 1) {
        cout << "Buoc " << ++dem << ": " << A << " -> " << C << '\n';
        return;
    }
    hanoi(n - 1, A, C, B, dem);
    cout << "Buoc " << ++dem << ": " << A << " -> " << C << '\n';
    hanoi(n - 1, B, A, C, dem);
}

// 2. Tinh to hop bang memoization
long long toHop(int n, int k) {
    if (k == 0 || k == n) return 1;
    if (memo[n][k] != -1) return memo[n][k];
    return memo[n][k] = toHop(n - 1, k - 1) + toHop(n - 1, k);
}

// 3. Liet ke hoan vi bang quay lui
void hoanVi(int n, vector<int>& a, bool used[], long long &dem) {
    if (a.size() == n) {
        for (int x : a) cout << x << " ";
        cout << '\n';
        dem++;
        return;
    }

    for (int i = 1; i <= n; i++) {
        if (!used[i]) {
            used[i] = true;
            a.push_back(i);

            hoanVi(n, a, used, dem);

            a.pop_back();
            used[i] = false;
        }
    }
}

// 4. Tinh giai thua bang ngan xep
long long giaiThuaStack(int n) {
    stack<int> st;
    for (int i = n; i >= 1; i--) st.push(i);

    long long kq = 1;
    while (!st.empty()) {
        kq *= st.top();
        st.pop();
    }
    return kq;
}

int main() {
    int chon;

    do {
        cout << "\n===== MENU CHUONG 1 =====\n";
        cout << "1. Thap Ha Noi\n";
        cout << "2. Tinh to hop C(n,k)\n";
        cout << "3. Liet ke hoan vi\n";
        cout << "4. Giai thua bang ngan xep\n";
        cout << "0. Thoat\n";
        cout << "Chon bai: ";
        cin >> chon;

        if (chon == 1) {
            int n;
            cout << "Nhap so dia n (1-15): ";
            cin >> n;

            if (n < 1 || n > 15) {
                cout << "Du lieu khong hop le!\n";
                continue;
            }

            long long dem = 0;
            hanoi(n, 'A', 'B', 'C', dem);
            cout << "Tong so buoc: " << dem << '\n';
        }
        else if (chon == 2) {
            int n, k;
            cout << "Nhap n va k: ";
            cin >> n >> k;

            if (n < 0 || n > 60 || k < 0 || k > n) {
                cout << "Du lieu khong hop le!\n";
                continue;
            }

            memset(memo, -1, sizeof(memo));
            cout << "C(" << n << "," << k << ") = "
                 << toHop(n, k) << '\n';
        }
        else if (chon == 3) {
            int n;
            cout << "Nhap n (1-9): ";
            cin >> n;

            if (n < 1 || n > 9) {
                cout << "Du lieu khong hop le!\n";
                continue;
            }

            vector<int> a;
            bool used[10] = {};
            long long dem = 0;

            hoanVi(n, a, used, dem);
            cout << "Tong so hoan vi: " << dem << '\n';
        }
        else if (chon == 4) {
            int n;
            cout << "Nhap n (0-20): ";
            cin >> n;

            if (n < 0 || n > 20) {
                cout << "Du lieu khong hop le!\n";
                continue;
            }

            cout << n << "! = " << giaiThuaStack(n) << '\n';
        }
        else if (chon != 0) {
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);

    return 0;
}
