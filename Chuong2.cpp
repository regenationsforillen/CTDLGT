
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct ThongKe {
    int soSanh = 0;
    int thaoTac = 0;
};

void inMang(vector<int> a) {
    for (int x : a) cout << x << " ";
    cout << '\n';
}

// 1. Selection Sort
ThongKe selectionSort(vector<int>& a, bool hienThi = true) {
    ThongKe kq;
    int n = a.size();

    for (int i = 0; i < n - 1; i++) {
        int min = i;

        for (int j = i + 1; j < n; j++) {
            kq.soSanh++;
            if (a[j] < a[min]) min = j;
        }

        if (min != i) {
            swap(a[i], a[min]);
            kq.thaoTac++;
        }

        if (hienThi) {
            cout << "Luot " << i + 1 << ": ";
            inMang(a);
        }
    }
    return kq;
}

// 2. Insertion Sort
ThongKe insertionSort(vector<int>& a, bool hienThi = true) {
    ThongKe kq;
    int n = a.size();

    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;

        while (j >= 0) {
            kq.soSanh++;
            if (a[j] > key) {
                a[j + 1] = a[j];
                kq.thaoTac++;
                j--;
            } else break;
        }

        a[j + 1] = key;

        if (hienThi) {
            cout << "Luot " << i << ": ";
            inMang(a);
        }
    }
    return kq;
}

// 3. Bubble Sort
ThongKe bubbleSort(vector<int>& a, bool hienThi = true) {
    ThongKe kq;
    int n = a.size();

    for (int i = 0; i < n - 1; i++) {
        bool daDoiCho = false;

        for (int j = 0; j < n - 1 - i; j++) {
            kq.soSanh++;

            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                kq.thaoTac++;
                daDoiCho = true;
            }
        }

        if (hienThi) {
            cout << "Luot " << i + 1 << ": ";
            inMang(a);
        }

        if (!daDoiCho) break;
    }
    return kq;
}

// 4. Quick Sort
int partition(vector<int>& a, int low, int high, ThongKe& kq) {
    int pivot = a[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        kq.soSanh++;

        if (a[j] <= pivot) {
            i++;
            if (i != j) {
                swap(a[i], a[j]);
                kq.thaoTac++;
            }
        }
    }

    if (i + 1 != high) {
        swap(a[i + 1], a[high]);
        kq.thaoTac++;
    }

    return i + 1;
}

void quickSort(vector<int>& a, int low, int high,
               ThongKe& kq, bool hienThi = true) {
    if (low < high) {
        int p = partition(a, low, high, kq);

        if (hienThi) {
            cout << "Pivot = " << a[p] << ": ";
            inMang(a);
        }

        quickSort(a, low, p - 1, kq, hienThi);
        quickSort(a, p + 1, high, kq, hienThi);
    }
}

// 5. So sanh 4 thuat toan
void soSanh() {
    vector<int> goc = {29, 10, 14, 37, 13};
    vector<int> a;
    ThongKe kq;

    cout << "\nDU LIEU BAN DAU: ";
    inMang(goc);

    a = goc;
    kq = selectionSort(a, false);
    cout << "\nSelection Sort: ";
    inMang(a);
    cout << "So sanh: " << kq.soSanh
         << " | Hoan doi: " << kq.thaoTac << '\n';

    a = goc;
    kq = insertionSort(a, false);
    cout << "\nInsertion Sort: ";
    inMang(a);
    cout << "So sanh: " << kq.soSanh
         << " | Dich chuyen: " << kq.thaoTac << '\n';

    a = goc;
    kq = bubbleSort(a, false);
    cout << "\nBubble Sort: ";
    inMang(a);
    cout << "So sanh: " << kq.soSanh
         << " | Hoan doi: " << kq.thaoTac << '\n';

    a = goc;
    kq = {};
    quickSort(a, 0, (int)a.size() - 1, kq, false);
    cout << "\nQuick Sort: ";
    inMang(a);
    cout << "So sanh: " << kq.soSanh
         << " | Hoan doi: " << kq.thaoTac << '\n';
}

int main() {
    int chon;

    do {
        cout << "\n========== CHUONG 2: SAP XEP ==========\n";
        cout << "1. Selection Sort\n";
        cout << "2. Insertion Sort\n";
        cout << "3. Bubble Sort\n";
        cout << "4. Quick Sort\n";
        cout << "5. So sanh 4 thuat toan\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";
        cin >> chon;

        if (chon >= 1 && chon <= 4) {
            int n;
            cout << "Nhap so phan tu: ";
            cin >> n;

            if (n < 0 || n > 1000) {
                cout << "Du lieu khong hop le!\n";
                continue;
            }

            vector<int> a(n);
            cout << "Nhap mang: ";
            for (int i = 0; i < n; i++) cin >> a[i];

            ThongKe kq;

            cout << "\nMang ban dau: ";
            inMang(a);

            if (chon == 1) kq = selectionSort(a);
            if (chon == 2) kq = insertionSort(a);
            if (chon == 3) kq = bubbleSort(a);
            if (chon == 4) {
                quickSort(a, 0, n - 1, kq);
            }

            cout << "Mang sau sap xep: ";
            inMang(a);

            cout << "So phep so sanh: " << kq.soSanh << '\n';
            cout << "So hoan doi/dich chuyen: "
                 << kq.thaoTac << '\n';
        }
        else if (chon == 5) {
            soSanh();
        }
        else if (chon != 0) {
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);

    return 0;
}
