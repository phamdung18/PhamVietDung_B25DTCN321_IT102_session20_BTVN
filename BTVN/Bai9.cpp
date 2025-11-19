#include <stdio.h>
#include <string.h>

struct Dish {
    int id;
    char name[50];
    float price;
};

void printMenu(struct Dish menu[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d. ID: %d | Name: %s | Price: %.2f\n",
               i, menu[i].id, menu[i].name, menu[i].price);
    }
}

int main() {
    struct Dish menu[100] = {
        {1, "Com rang", 25000},
        {2, "Pho bo", 35000},
        {3, "My xao", 30000},
        {4, "Tra sua", 25000},
        {5, "Banh mi", 15000}
    };

    int size = 5;
    int choice, pos;
    char searchName[50];

    do {
        printf("\n--------------MENU--------------\n");
        printf("1. In ra danh sach mon an\n");
        printf("2. Them phan tu vao vi tri\n");
        printf("3. Sua phan tu o vi tri chi dinh\n");
        printf("4. Xoa phan tu o vi tri chi dinh\n");
        printf("5. Sap xep cac phan tu theo price\n");
        printf("6. Tim kiem phan tu theo name\n");
        printf("7. Thoat\n");
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
        case 1: 
            printMenu(menu, size);
            break;

        case 2: 
            printf("Nhap vi tri muon chen (0 - %d): ", size);
            scanf("%d", &pos);
            getchar();

            if (pos < 0 || pos > size) {
                printf("Vi tri khong hop le!\n");
                break;
            }

            for (int i = size; i > pos; i--) {
                menu[i] = menu[i - 1];
            }

            printf("Nhap id: ");
            scanf("%d", &menu[pos].id);
            getchar();

            printf("Nhap ten mon: ");
            fgets(menu[pos].name, sizeof(menu[pos].name), stdin);
            menu[pos].name[strcspn(menu[pos].name, "\n")] = '\0';

            printf("Nhap gia: ");
            scanf("%f", &menu[pos].price);

            size++;
            printf("Da them thanh cong!\n");
            break;

        case 3: 
            printf("Nhap vi tri muon sua (0 - %d): ", size - 1);
            scanf("%d", &pos);
            getchar();

            if (pos < 0 || pos >= size) {
                printf("Vi tri khong hop le!\n");
                break;
            }

            printf("Nhap ten moi: ");
            fgets(menu[pos].name, sizeof(menu[pos].name), stdin);
            menu[pos].name[strcspn(menu[pos].name, "\n")] = '\0';

            printf("Nhap gia moi: ");
            scanf("%f", &menu[pos].price);

            printf("Sua thanh cong!\n");
            break;

        case 4: 
            printf("Nhap vi tri muon xoa (0 - %d): ", size - 1);
            scanf("%d", &pos);

            if (pos < 0 || pos >= size) {
                printf("Vi tri khong hop le!\n");
                break;
            }

            for (int i = pos; i < size - 1; i++) {
                menu[i] = menu[i + 1];
            }

            size--;
            printf("Xoa thanh cong!\n");
            break;

        case 5: { 
            int subChoice;
            printf("\n--- MENU SAP XEP ---\n");
            printf("1. Giam dan theo price\n");
            printf("2. Tang dan theo price\n");
            printf("Nhap lua chon: ");
            scanf("%d", &subChoice);

            if (subChoice == 1) {
                for (int i = 0; i < size - 1; i++)
                    for (int j = i + 1; j < size; j++)
                        if (menu[i].price < menu[j].price) {
                            struct Dish temp = menu[i];
                            menu[i] = menu[j];
                            menu[j] = temp;
                        }
            } else if (subChoice == 2) { 
                for (int i = 0; i < size - 1; i++)
                    for (int j = i + 1; j < size; j++)
                        if (menu[i].price > menu[j].price) {
                            struct Dish temp = menu[i];
                            menu[i] = menu[j];
                            menu[j] = temp;
                        }
            } else {
                printf("Lua chon khong hop le!\n");
            }

            printf("Sap xep thanh cong!\n");
            break;
        }

        case 6: { 
            int subChoice;
            printf("\n--- MENU TIM KIEM ---\n");
            printf("1. Tuyen tinh\n");
            printf("2. Nhi phan\n");
            printf("Nhap lua chon: ");
            scanf("%d", &subChoice);
            getchar();

            printf("Nhap name can tim: ");
            fgets(searchName, sizeof(searchName), stdin);
            searchName[strcspn(searchName, "\n")] = '\0';

            if (subChoice == 1) {  
                int found = 0;
                for (int i = 0; i < size; i++) {
                    if (strcmp(menu[i].name, searchName) == 0) {
                        printf("Tim thay tai vi tri %d:\n", i);
                        printf("ID: %d | Name: %s | Price: %.2f\n\n",
                               menu[i].id, menu[i].name, menu[i].price);
                        found = 1;
                    }
                }
                if (!found) printf("Khong tim thay!\n");

            } else if (subChoice == 2) {
                for (int i = 0; i < size - 1; i++)
                    for (int j = i + 1; j < size; j++)
                        if (strcmp(menu[i].name, menu[j].name) > 0) {
                            struct Dish temp = menu[i];
                            menu[i] = menu[j];
                            menu[j] = temp;
                        }

                int left = 0, right = size - 1, mid, found = 0;
                while (left <= right) {
                    mid = (left + right) / 2;
                    int cmp = strcmp(menu[mid].name, searchName);

                    if (cmp == 0) {
                        printf("Tim thay tai vi tri %d:\n", mid);
                        printf("ID: %d | Name: %s | Price: %.2f\n",
                               menu[mid].id, menu[mid].name, menu[mid].price);
                        found = 1;
                        break;
                    } else if (cmp < 0)
                        left = mid + 1;
                    else
                        right = mid - 1;
                }

                if (!found) printf("Khong tim thay!\n");

            } else {
                printf("Lua chon sai!\n");
            }
            break;
        }

        case 7:
            printf("Thoat chuong trinh...\n");
            break;

        default:
            printf("Lua chon khong hop le!\n");
        }

    } while (choice != 7);

    return 0;
}

