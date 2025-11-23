#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_STUDENTS 3

typedef struct {
    char name[50];
    int age;
    float grade;
} Student;

void hienThiMenu(){
    printf("\n+---------------------MENU---------------------+\n");
    printf("|1. Nhap thong tin hoc sinh                   |\n");
    printf("|2. Hien thi thong tin hoc sinh               |\n");
    printf("|3. Tinh diem trung binh cua tat ca hoc sinh  |\n");
    printf("|4. Thoat chuong trinh                       |\n");
    printf("+----------------------------------------------+\n");
}

void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void input_students_infor(Student *s, int n){
    printf("\n---Nhap thong tin sinh vien thu %d---\n", n);

    printf("Nhap ten sinh vien: ");
    if (fgets(s->name, sizeof(s->name), stdin) != NULL) {
        size_t len = strlen(s->name);
        if (len > 0 && s->name[len - 1] == '\n') {
            s->name[len - 1] = '\0';
        }
    }

    do {
        printf("Nhap tuoi sinh vien: ");
        if (scanf("%d", &s->age) != 1 || s->age <= 0) {
            printf("Loi nhap lieu, vui long nhap lai!\n");
            clear_input();
            continue;
        }
        clear_input();
        break;
    } while (true);

    do {
        printf("Nhap diem sinh vien: ");
        if (scanf("%f", &s->grade) != 1 || s->grade < 0) {
            printf("Loi nhap lieu, vui long nhap lai!\n");
            clear_input();
            continue;
        }
        clear_input();
        break;
    } while (true);
}

void print_student_infor(const Student *s, int n){
    printf("\n---Thông tin sinh viên th? %d---\n", n);
    printf("Tên: %s\n", s->name);
    printf("Tu?i: %d\n", s->age);
    printf("Ði?m: %.2f\n", s->grade);
}

double sum_grade_student(const Student st[], int n){
    if (n == 0) return 0;

    double total = 0;
    for (int i = 0; i < n; i++) {
        total += st[i].grade;
    }
    return total / n;
}

int main() {
    int choice;
    Student student[MAX_STUDENTS];
    bool isEntered = false;

    do {
        hienThiMenu();
        
        do {
            printf("Moi ban nhap lua chon: ");
            if (scanf("%d", &choice) != 1 || choice < 1 || choice > 4) {
                printf("Loi nhap lieu, vui long nhap lai!\n");
                clear_input();
                continue;
            }
            clear_input();
            break;
        } while (true);

        switch (choice) {
            case 1:
                for (int i = 0; i < MAX_STUDENTS; i++) {
                    input_students_infor(&student[i], i + 1);
                }
                isEntered = true;
                break;

            case 2:
                if (!isEntered) {
                    printf("Ban chua nhap thong tin sinh vien!\n");
                    break;
                }
                for (int i = 0; i < MAX_STUDENTS; i++) {
                    print_student_infor(&student[i], i + 1);
                }
                break;

            case 3:
                if (!isEntered) {
                    printf("Ban chua nhap thong tin sinh vien!\n");
                    break;
                }
                printf("Ðiem trung binh cua sinh vien: %.2f\n",
                       sum_grade_student(student, MAX_STUDENTS));
                break;

            case 4:
                printf("Ket thec chuong trinh.\n");
                return 0;
        }
    } while (true);

    return 0;
}

