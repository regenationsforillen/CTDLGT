
# ==========================================
# DE TAI: NHOM DA NGOAI DONG NHAT
# CAU TRUC DU LIEU: NGAN XEP (STACK)
# THUAT TOAN: QUAY LUI (BACKTRACKING)
# ==========================================

# Kiem tra nguoi x co the tham gia nhom khong
def hop_le(x, stack, a):
    for y in stack:
        if a[x][y] == 1:
            return False
    return True


# Ham tim nhom dong nhat bang quay lui
def tim_nhom(i, n, stack, a, best_group):
    # Neu da xet het n nguoi
    if i > n:
        if len(stack) > len(best_group):
            best_group.clear()
            best_group.extend(stack)
        return

    # Truong hop 1: Chon nguoi i
    if hop_le(i, stack, a):
        stack.append(i)       # PUSH
        tim_nhom(i + 1, n, stack, a, best_group)
        stack.pop()           # POP

    # Truong hop 2: Khong chon nguoi i
    tim_nhom(i + 1, n, stack, a, best_group)


# Chuong trinh chinh
def main():
    print("====================================")
    print("      NHOM DA NGOAI DONG NHAT")
    print("====================================")

    # Nhap so nguoi
    n = int(input("Nhap so nguoi tham gia (1-20): "))

    if n < 1 or n > 20:
        print("So nguoi khong hop le!")
        return

    # Nhap so cap khong hop nhau
    m = int(input("Nhap so cap khong hop nhau: "))

    if m < 0 or m > n * (n - 1) // 2:
        print("So cap khong hop khong hop le!")
        return

    # Khoi tao ma tran
    a = [[0] * (n + 1) for _ in range(n + 1)]

    print("\nNhap cac cap nguoi khong hop nhau:")

    for i in range(m):
        u, v = map(int, input(f"Cap {i + 1}: ").split())

        if u < 1 or u > n or v < 1 or v > n or u == v:
            print("Cap nguoi khong hop le!")
            return

        a[u][v] = 1
        a[v][u] = 1

    # Khoi tao Stack va nhom tot nhat
    stack = []
    best_group = []

    # Goi ham tim kiem
    tim_nhom(1, n, stack, a, best_group)

    # Xuat ket qua
    print("\n====================================")
    print("             KET QUA")
    print("====================================")

    print("So nguoi trong nhom dong nhat:", len(best_group))
    print("Danh sach nguoi duoc chon:", best_group)

    print("\nChuong trinh ket thuc!")


# Chay chuong trinh
if __name__ == "__main__":
    main()
