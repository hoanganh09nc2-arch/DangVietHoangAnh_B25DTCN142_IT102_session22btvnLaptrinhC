#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_CONTACTS 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 15
#define EMAIL_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char phoneNumber[PHONE_LENGTH];
    char email[EMAIL_LENGTH];
} Contact;

void clear_input();
void hienThiMenu();
void add_contact(Contact contacts[], int *n);
void display_all_contacts(const Contact contacts[], int n);
int find_index_by_name(const Contact contacts[], int n, const char *search_name);
void search_contact(const Contact contacts[], int n);
void delete_contact(Contact contacts[], int *n);

int main() {
    Contact contact_list[MAX_CONTACTS];
    int num_contacts = 0;
    int choice;
    bool running = true;

    while (running) {
        hienThiMenu();

        printf("Nhap lua chon cua ban: ");
        if (scanf("%d", &choice) != 1 || choice < 1 || choice > 5) {
            printf("[Loi] Vui long nhap so hop le (1-5).\n");
            clear_input();
            continue;
        }
        clear_input();

        switch (choice) {
            case 1:
                add_contact(contact_list, &num_contacts);
                break;
            case 2:
                display_all_contacts(contact_list, num_contacts);
                break;
            case 3:
                search_contact(contact_list, num_contacts);
                break;
            case 4:
                delete_contact(contact_list, &num_contacts);
                break;
            case 5:
                printf("Da thoat chuong trinh. Tam biet!\n");
                running = false;
                break;
        }
    }

    return 0;
}

void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void hienThiMenu() {
    printf("\n+---------------------MENU---------------------+\n");
    printf("|1. Them lien he moi                           |\n");
    printf("|2. Hien thi tat ca lien he                    |\n");
    printf("|3. Tim kiem theo ten                          |\n");
    printf("|4. Xoa lien he theo ten                       |\n");
    printf("|5. Thoat chuong trinh                         |\n");
    printf("+----------------------------------------------+\n");
}

void add_contact(Contact contacts[], int *n) {
    if (*n >= MAX_CONTACTS) {
        printf("Danh ba da day! Khong the them.\n");
        return;
    }

    printf("\n=== THEM LIEN HE MOI ===\n");

    char temp_name[NAME_LENGTH];
    printf("  Nhap Ten: ");
    fgets(temp_name, NAME_LENGTH, stdin);
    temp_name[strcspn(temp_name, "\n")] = '\0';

    // kiem tra trung ten
    if (find_index_by_name(contacts, *n, temp_name) != -1) {
        printf("[Loi] Lien he co ten '%s' da ton tai.\n", temp_name);
        return;
    }

    strcpy(contacts[*n].name, temp_name);

    printf("  Nhap So dien thoai: ");
    fgets(contacts[*n].phoneNumber, PHONE_LENGTH, stdin);
    contacts[*n].phoneNumber[strcspn(contacts[*n].phoneNumber, "\n")] = '\0';

    printf("  Nhap Email: ");
    fgets(contacts[*n].email, EMAIL_LENGTH, stdin);
    contacts[*n].email[strcspn(contacts[*n].email, "\n")] = '\0';

    (*n)++;

    printf("=> Da them lien he '%s' thanh cong!\n", temp_name);
}

void display_all_contacts(const Contact contacts[], int n) {
    if (n == 0) {
        printf("=> Danh ba hien dang rong.\n");
        return;
    }

    printf("\n| %-4s | %-20s | %-15s | %-35s |\n", "STT", "TEN", "SÐT", "EMAIL");
    for (int i = 0; i < n; i++) {
        printf("| %-4d | %-20s | %-15s | %-35s |\n",
               i + 1, contacts[i].name, contacts[i].phoneNumber, contacts[i].email);
    }
}

int find_index_by_name(const Contact contacts[], int n, const char *search_name) {
    char lower_search[NAME_LENGTH];
    char lower_current[NAME_LENGTH];

    // chuyen search_name thanh chu thuong
    for (int i = 0; i < NAME_LENGTH; i++) {
        lower_search[i] = tolower(search_name[i]);
        if (search_name[i] == '\0') break;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < NAME_LENGTH; j++) {
            lower_current[j] = tolower(contacts[i].name[j]);
            if (contacts[i].name[j] == '\0') break;
        }

        if (strcmp(lower_current, lower_search) == 0) {
            return i;
        }
    }
    return -1;
}

void search_contact(const Contact contacts[], int n) {
    char search_name[NAME_LENGTH];

    printf("\n=> TIM KIEM LIEN HE THEO TEN\n");
    printf("Nhap Ten can tim: ");
    fgets(search_name, NAME_LENGTH, stdin);
    search_name[strcspn(search_name, "\n")] = '\0';

    int index = find_index_by_name(contacts, n, search_name);

    if (index != -1) {
        printf("\n--- KET QUA TIM KIEM ---\n");
        printf("  Ten: %s\n", contacts[index].name);
        printf("  SDT: %s\n", contacts[index].phoneNumber);
        printf("  Email: %s\n", contacts[index].email);
    } else {
        printf("[Thong bao] Khong tim thay lien he '%s'.\n", search_name);
    }
}

void delete_contact(Contact contacts[], int *n) {
    if (*n == 0) {
        printf("[Loi] Danh ba rong. Khong co gi de xoa.\n");
        return;
    }

    char name_to_delete[NAME_LENGTH];
    printf("\n=> XOA LIEN HE\n");
    printf("Nhap Ten can xoa: ");
    fgets(name_to_delete, NAME_LENGTH, stdin);
    name_to_delete[strcspn(name_to_delete, "\n")] = '\0';

    int index = find_index_by_name(contacts, *n, name_to_delete);

    if (index == -1) {
        printf("[Loi] Khong tim thay lien he '%s'.\n", name_to_delete);
        return;
    }

    for (int i = index; i < *n - 1; i++) {
        contacts[i] = contacts[i + 1];
    }

    (*n)--;

    printf("=> Da xoa lien he '%s' thanh cong.\n", name_to_delete);
}

