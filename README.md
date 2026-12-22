# CTDLGT

Mã nguồn thực hành môn **Cấu trúc dữ liệu và Giải thuật** (C++ và Python).

## Danh sách file

| File | Nội dung |
| :--- | :--- |
| `Chuong1.cpp` | Tháp Hà Nội, tính tổ hợp `C(n, k)` bằng memoization, liệt kê hoán vị bằng quay lui, tính giai thừa bằng ngăn xếp (`stack`). |
| `Chuong2.cpp` | Cài đặt và thống kê số phép so sánh/hoán đổi (dịch chuyển) cho Selection Sort, Insertion Sort, Bubble Sort, Quick Sort và chế độ so sánh trên mảng mẫu `{29, 10, 14, 37, 13}`. |
| `Chuong3.cpp` | Cài đặt Stack bằng mảng (`ArrayStack`) và danh sách liên kết (`LinkedStack`); chuyển biểu thức trung tố sang hậu tố (in từng bước) và tính giá trị biểu thức hậu tố/trung tố với toán tử `+ - * /` và ngoặc `()`. |
| `Phàn2.py` | Bài toán **Nhóm dã ngoại đồng nhất**: tìm nhóm lớn nhất gồm các người không xung đột nhau bằng ngăn xếp (`list`) và thuật toán quay lui. |

## Chi tiết từng chương trình

### `Chuong1.cpp`
Menu gồm 4 chức năng:
1. Tháp Hà Nội (`n` từ `1` đến `15`) — in từng bước và tổng số bước.
2. Tính tổ hợp `C(n, k)` (`0 <= n <= 60`, `0 <= k <= n`) bằng memoization.
3. Liệt kê hoán vị (`n` từ `1` đến `9`) bằng quay lui và đếm tổng số hoán vị.
4. Tính `n!` bằng `stack` (`n` từ `0` đến `20`).

### `Chuong2.cpp`
Menu gồm 5 chức năng:
1. Selection Sort (`0 <= n <= 1000`).
2. Insertion Sort (`0 <= n <= 1000`).
3. Bubble Sort có dừng sớm khi không còn hoán đổi (`0 <= n <= 1000`).
4. Quick Sort chọn pivot là phần tử cuối (`0 <= n <= 1000`).
5. So sánh 4 thuật toán trên dữ liệu mẫu `{29, 10, 14, 37, 13}`.

### `Chuong3.cpp`
Menu gồm 5 chức năng:
1. Thao tác Stack bằng mảng (`ArrayStack`, tối đa 100 phần tử).
2. Thao tác Stack bằng danh sách liên kết (`LinkedStack`).
3. Chuyển biểu thức trung tố sang hậu tố (hiển thị bảng trạng thái Stack và biểu thức hậu tố từng bước).
4. Tính giá trị biểu thức hậu tố (các token cách nhau bởi khoảng trắng).
5. Chuyển và tính giá trị biểu thức trung tố.

Hỗ trợ số nguyên không âm, toán tử `+`, `-`, `*`, `/` và dấu ngoặc `()`.

### `Phàn2.py`
- Đầu vào: số người `n` (`1`–`20`), số cặp không hợp nhau `m` (`0 <= m <= n*(n-1)/2`), và `m` cặp `u v` (`1 <= u, v <= n`, `u != v`).
- Đầu ra: số lượng và danh sách thành viên của nhóm đồng nhất lớn nhất.

## Cách chạy

### C++ (dùng `g++`)
> Lưu ý: `Chuong1.cpp` và `Chuong3.cpp` dùng `#include <bits/stdc++.h>` (GCC/MinGW).

```bash
g++ Chuong1.cpp -o Chuong1 && ./Chuong1
g++ Chuong2.cpp -o Chuong2 && ./Chuong2
g++ Chuong3.cpp -o Chuong3 && ./Chuong3
```

### Python
```bash
python Phàn2.py
```
