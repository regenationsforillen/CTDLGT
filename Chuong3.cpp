
#include <bits/stdc++.h>
using namespace std;

// ===== 1. STACK BANG MANG =====
class ArrayStack {
    int a[100], top = -1;
public:
    bool push(int x) {
        if (top == 99) return false;
        a[++top] = x;
        return true;
    }

    bool pop(int &x) {
        if (top == -1) return false;
        x = a[top--];
        return true;
    }

    bool peek(int &x) {
        if (top == -1) return false;
        x = a[top];
        return true;
    }

    bool empty() { return top == -1; }

    void display() {
        if (empty()) {
            cout << "Stack rong!\n";
            return;
        }
        for (int i = 0; i <= top; i++) cout << a[i] << " ";
        cout << "\n";
    }
};

// ===== 2. STACK BANG DANH SACH LIEN KET =====
class LinkedStack {
    struct Node {
        int data;
        Node *next;
    };
    Node *top = nullptr;

public:
    LinkedStack() = default;
    ~LinkedStack() { clear(); }
    LinkedStack(const LinkedStack&) = delete;
    LinkedStack& operator=(const LinkedStack&) = delete;

    bool push(int x) {
        Node *p = new(nothrow) Node{x, top};
        if (!p) return false;
        top = p;
        return true;
    }

    bool pop(int &x) {
        if (empty()) return false;
        Node *p = top;
        x = p->data;
        top = top->next;
        delete p;
        return true;
    }

    bool peek(int &x) {
        if (empty()) return false;
        x = top->data;
        return true;
    }

    bool empty() { return top == nullptr; }

    void display() {
        if (empty()) {
            cout << "Stack rong!\n";
            return;
        }
        for (Node *p = top; p; p = p->next)
            cout << p->data << " ";
        cout << "\n";
    }

    void clear() {
        while (top) {
            Node *p = top;
            top = top->next;
            delete p;
        }
    }
};

// Menu thao tac Stack dung chung
template<class T>
void menuStack(T &st) {
    int chon, x;

    do {
        cout << "\n1. Push\n2. Pop\n3. Peek\n";
        cout << "4. Display\n5. Kiem tra rong\n0. Quay lai\n";
        cout << "Chon: ";
        cin >> chon;

        switch (chon) {
            case 1:
                cout << "Nhap gia tri: ";
                cin >> x;
                cout << (st.push(x) ? "Push thanh cong\n"
                                    : "Stack day/het bo nho\n");
                break;

            case 2:
                if (st.pop(x)) cout << "Lay ra: " << x << "\n";
                else cout << "Stack rong!\n";
                break;

            case 3:
                if (st.peek(x)) cout << "Dinh Stack: " << x << "\n";
                else cout << "Stack rong!\n";
                break;

            case 4:
                st.display();
                break;

            case 5:
                cout << (st.empty() ? "Stack rong\n" : "Stack khong rong\n");
                break;
        }
    } while (chon != 0);
}

// ===== 3. CHUYEN TRUNG TO SANG HAU TO =====
int uuTien(char op) {
    if (op == '*' || op == '/') return 2;
    return 1;
}
// In trang thai Stack va bieu thuc hau to
void inBuoc(string kyTu, stack<char> st,
            vector<string> out, string thaoTac) {

    cout << "\n" << left
         << setw(15) << kyTu;

    // In Stack
    stack<char> temp = st;
    vector<char> ds;

    while (!temp.empty()) {
        ds.push_back(temp.top());
        temp.pop();
    }

    cout << setw(20);
    if (ds.empty()) cout << "Rong";
    else {
        for (int i = ds.size() - 1; i >= 0; i--)
            cout << ds[i];
    }

    // In hau to
    cout << setw(25);
    if (out.empty()) cout << "Rong";
    else {
        for (string x : out)
            cout << x << " ";
    }

    cout << thaoTac << "\n";
}
bool infixToPostfix(string s, vector<string> &out, string &err) {
    stack<char> st;
    bool choToanHang = true, coToken = false;
    out.clear();

    cout << "\n========== CAC BUOC CHUYEN TRUNG TO SANG HAU TO ==========\n";

    cout << left
         << setw(15) << "Ky tu"
         << setw(20) << "Stack"
         << setw(25) << "Hau to"
         << "Thao tac\n";

    cout << string(85, '-') << "\n";

    for (int i = 0; i < (int)s.size();) {

        if (isspace((unsigned char)s[i])) {
            i++;
            continue;
        }

        // 1. Neu gap so
        if (isdigit((unsigned char)s[i])) {

            if (!choToanHang) {
                err = "Thieu toan tu giua hai toan hang";
                return false;
            }

            string num;

            while (i < (int)s.size() &&
                   isdigit((unsigned char)s[i]))
                num += s[i++];

            out.push_back(num);
            choToanHang = false;
            coToken = true;

            inBuoc(num, st, out, "Them so vao hau to");
        }

        // 2. Neu gap ngoac mo
        else if (s[i] == '(') {

            if (!choToanHang) {
                err = "Thieu toan tu truoc ngoac mo";
                return false;
            }

            st.push('(');
            i++;
            coToken = true;

            inBuoc("(", st, out, "Day ngoac mo vao Stack");
        }

        // 3. Neu gap ngoac dong
        else if (s[i] == ')') {

            if (choToanHang) {
                err = "Thieu toan hang truoc ngoac dong";
                return false;
            }

            bool gap = false;

            while (!st.empty()) {

                if (st.top() == '(') {
                    st.pop();
                    gap = true;
                    break;
                }

                char op = st.top();
                st.pop();

                out.push_back(string(1, op));

                inBuoc(")", st, out, "Dua toan tu ra hau to");
            }

            if (!gap) {
                err = "Ngoac dong khong co ngoac mo";
                return false;
            }

            i++;
            choToanHang = false;
            coToken = true;

            inBuoc(")", st, out, "Loai bo ngoac mo");
        }

        // 4. Neu gap toan tu
        else if (string("+-*/").find(s[i]) != string::npos) {

            char op = s[i];

            if (choToanHang) {
                err = "Thieu toan hang ben trai";
                return false;
            }

            while (!st.empty() && st.top() != '(' &&
                   uuTien(st.top()) >= uuTien(op)) {

                char x = st.top();
                st.pop();

                out.push_back(string(1, x));
            }

            st.push(op);
            i++;

            choToanHang = true;
            coToken = true;

            inBuoc(string(1, op), st, out,
                   "Day toan tu vao Stack");
        }

        else {
            err = "Ky tu khong hop le";
            return false;
        }
    }

    if (!coToken) {
        err = "Bieu thuc rong";
        return false;
    }

    if (choToanHang) {
        err = "Bieu thuc bi thieu toan hang";
        return false;
    }

    // 5. Dua cac toan tu con lai ra hau to
    while (!st.empty()) {

        if (st.top() == '(') {
            err = "Thieu ngoac dong";
            return false;
        }

        char op = st.top();
        st.pop();

        out.push_back(string(1, op));

        inBuoc("Ket thuc", st, out,
               "Dua toan tu con lai ra hau to");
    }

    cout << string(85, '-') << "\n";
    cout << "Bieu thuc hau to: ";

    for (string x : out)
        cout << x << " ";

    cout << "\n==========================================================\n";

    return true;
}
// ===== 4. TINH GIA TRI BIEU THUC HAU TO =====
bool laSo(string s) {
    if (s.empty()) return false;
    for (char c : s)
        if (!isdigit((unsigned char)c)) return false;
    return true;
}

bool tinhHauTo(vector<string> tokens, long long &kq, string &err) {
    stack<long long> st;

    for (string t : tokens) {
        if (laSo(t)) {
            try {
                st.push(stoll(t));
            }
            catch (...) {
                err = "So vuot gioi han long long";
                return false;
            }
        }
        else if (t.size() == 1 &&
                 string("+-*/").find(t[0]) != string::npos) {

            if (st.size() < 2) {
                err = "Thieu toan hang";
                return false;
            }

            long long b = st.top(); st.pop();
            long long a = st.top(); st.pop();
            long long v = 0;

            switch (t[0]) {
                case '+': v = a + b; break;
                case '-': v = a - b; break;
                case '*': v = a * b; break;
                case '/':
                    if (b == 0) {
                        err = "Loi chia cho 0";
                        return false;
                    }
                    v = a / b;
                    break;
            }

            st.push(v);
        }
        else {
            err = "Token khong hop le: " + t;
            return false;
        }
    }

    if (st.size() != 1) {
        err = "Bieu thuc hau to khong hop le";
        return false;
    }

    kq = st.top();
    return true;
}

// ===== 5. CHUONG TRINH CHINH =====
int main() {
    int chon;

    do {
        cout << "\n===== CHUONG 3: STACK VA BIEU THUC =====\n";
        cout << "1. Stack bang mang\n";
        cout << "2. Stack bang danh sach lien ket\n";
        cout << "3. Chuyen trung to sang hau to\n";
        cout << "4. Tinh gia tri hau to\n";
        cout << "5. Chuyen va tinh bieu thuc trung to\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";
        cin >> chon;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (chon == 1) {
            ArrayStack st;
            menuStack(st);
        }
        else if (chon == 2) {
            LinkedStack st;
            menuStack(st);
        }
        else if (chon == 3 || chon == 5) {
            string s, err;
            vector<string> postfix;

            cout << "Nhap bieu thuc trung to: ";
            getline(cin, s);

            if (infixToPostfix(s, postfix, err)) {
                cout << "Bieu thuc hau to: ";
                for (string t : postfix) cout << t << " ";
                cout << "\n";

                if (chon == 5) {
                    long long kq;
                    if (tinhHauTo(postfix, kq, err))
                        cout << "Gia tri = " << kq << "\n";
                    else cout << err << "\n";
                }
            }
            else cout << "Loi: " << err << "\n";
        }
        else if (chon == 4) {
            string s, t, err;
            vector<string> tokens;

            cout << "Nhap hau to (cac token cach nhau boi khoang trang): ";
            getline(cin, s);

            stringstream ss(s);
            while (ss >> t) tokens.push_back(t);

            long long kq;
            if (tinhHauTo(tokens, kq, err))
                cout << "Gia tri = " << kq << "\n";
            else cout << "Loi: " << err << "\n";
        }
        else if (chon != 0) {
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);

    return 0;
}
