#include <stdio.h>
#include <string.h>

struct SinhVien {
    int id;
    char name[50];
    int age;
    char phoneNumber[15];
};

int main() {
    struct SinhVien sv[50] = {
        {1, "Nguyen Van An", 20, "0123456789"},
        {2, "Le Thi Bui", 21, "0987654321"},
        {3, "Tran Van Cao", 19, "0912345678"},
        {4, "Pham Thi Dung", 22, "0909090909"},
        {5, "Nguyen Hoang Van", 20, "0888888888"}
    };

    int idCanSua;
    int found = -1;

    printf("Nhap id sinh vien can sua: ");
    scanf("%d", &idCanSua);
    getchar();

    for (int i = 0; i < 5; i++) {
        if (sv[i].id == idCanSua) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("\nKhong tim thay sinh vien co id = %d\n", idCanSua);
    } else {
        printf("\nNhap thong tin moi cho sinh vien co id = %d:\n", idCanSua);

        printf("Nhap ten moi: ");
        fgets(sv[found].name, sizeof(sv[found].name), stdin);

        printf("Nhap tuoi moi: ");
        scanf("%d", &sv[found].age);
        getchar();

        printf("\nDa cap nhat thong tin thanh cong!\n");
    }

    printf("\n----------DANH SACH SINH VIEN----------\n");
    for (int i = 0; i < 5; i++) {
        printf("\nSinh vien %d:\n", i + 1);
        printf("ID: %d\n", sv[i].id);
        printf("Ho ten: %s", sv[i].name);
        printf("Tuoi: %d\n", sv[i].age);
        printf("So dien thoai: %s\n", sv[i].phoneNumber);
    }

    return 0;
}

