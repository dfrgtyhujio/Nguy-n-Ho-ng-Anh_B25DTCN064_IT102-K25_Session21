#include <stdio.h>
#include <string.h>

struct Book {
    char id[20];
    char name[100];
    char author[50];
    float price;
    char category[50];
};

void input(struct Book books[], int index) {
    printf("Ma sach: ");
    fgets(books[index].id, sizeof(books[index].id), stdin);
    books[index].id[strcspn(books[index].id, "\n")] = '\0';

    printf("Ten sach: ");
    fgets(books[index].name, sizeof(books[index].name), stdin);
    books[index].name[strcspn(books[index].name, "\n")] = '\0';

    printf("Tac gia: ");
    fgets(books[index].author, sizeof(books[index].author), stdin);
    books[index].author[strcspn(books[index].author, "\n")] = '\0';

    printf("Gia tien: ");
    scanf("%f", &books[index].price);
    getchar();

    printf("The loai: ");
    fgets(books[index].category, sizeof(books[index].category), stdin);
    books[index].category[strcspn(books[index].category, "\n")] = '\0';
	
}

void inputBooks(struct Book books[], int *n) {
    printf("\nNhap so luong sach: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++) {
        printf("\nNhap thong tin sach thu %d\n", i + 1);
		input(books, i);
    }
}

void displayBooks(struct Book books[], int n) {
    printf("\nDanh sach sach\n");

    for (int i = 0; i < n; i++) {
        printf("\nSach %d:\n", i + 1);
        printf("Ma sach: %s\n", books[i].id);
        printf("Ten sach: %s\n", books[i].name);
        printf("Tac gia: %s\n", books[i].author);
        printf("Gia: %.2f\n", books[i].price);
        printf("The loai: %s\n", books[i].category);
    }
}

void insertBook(struct Book books[], int *n) {
    int pos;
    printf("\nNhap vi tri muon them (0 - %d): ", *n);
    scanf("%d", &pos);
    getchar();

    if (pos < 0 || pos > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = *n; i > pos; i--) {
        books[i] = books[i - 1];
    }

    printf("\nNhap thong tin sach moi:\n");
	input(books, pos);
    (*n)++;
}

void deleteBook(struct Book books[], int *n) {
    char idDelete[20];
    printf("\nNhap ma sach can xoa: ");
    getchar();
    fgets(idDelete, sizeof(idDelete), stdin);
    idDelete[strcspn(idDelete, "\n")] = '\0';

    for (int i = 0; i < *n; i++) {
        if (strcmp(books[i].id, idDelete) == 0) {
            for (int j = i; j < *n - 1; j++) {
                books[j] = books[j + 1];
            }
            (*n)--;
            printf("Da xoa sach thanh cong\n");
            return;
        }
    }

    printf("Khong tim thay ma sach\n");
}

void updateBook(struct Book books[], int n) {
    char idUpdate[20];
    printf("\nNhap ma sach can cap nhat: ");
    getchar();
    fgets(idUpdate, sizeof(idUpdate), stdin);
    idUpdate[strcspn(idUpdate, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].id, idUpdate) == 0) {
            printf("\nCap nhat thong tin:\n");
            input(books, i);
            
            printf("Cap nhat thanh cong\n");
            return;
        }
    }
    printf("Khong tim thay ma sach\n");
}


void sortBooks(struct Book books[], int n) {
    int choice;
    printf("\n1. Tang dan\n2. Giam dan\nChon: ");
    scanf("%d", &choice);

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((choice == 1 && books[i].price > books[j].price) || 
			    (choice == 2 && books[i].price < books[j].price)) {
			    	
                struct Book temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }

    printf("Sap xep thanh cong\n");
}

void searchBook(struct Book books[], int n) {
    char searchName[100];
    printf("\nNhap ten sach can tim: ");
    getchar();
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strstr(books[i].name, searchName) != NULL) {
            printf("\n--- Tim thay sach ---\n");
            printf("Ma: %s\n", books[i].id);
            printf("Ten: %s\n", books[i].name);
            printf("Tac gia: %s\n", books[i].author);
            printf("Gia: %.2f\n", books[i].price);
            printf("The loai: %s\n", books[i].category);
            return;
        }
    }

    printf("Khong tim thay sach\n");
}

int main() {
    struct Book books[100];
    int n = 0;
    int choice;

    do {
        printf("\n========= MENU =========\n");
        printf("1. Nhap thong tin sach\n");
        printf("2. Hien thi sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma\n");
        printf("5. Cap nhat thong tin sach\n");
        printf("6. Sap xep sach theo gia\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("0. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
				inputBooks(books, &n); 
				break;
            case 2:
				displayBooks(books, n);
				break;
            case 3:
				insertBook(books, &n);
				break;
            case 4:
				deleteBook(books, &n);
				break;
            case 5:
				updateBook(books, n);
				break;
            case 6:
				sortBooks(books, n);
				break;
            case 7:
				searchBook(books, n);
				break;
            case 8:
				printf("Thoat chuong trinh...\n");
				break;
            default:
				printf("Lua chon khong hop le!\n");
        }

    } while (choice != 8);

    return 0;
}

