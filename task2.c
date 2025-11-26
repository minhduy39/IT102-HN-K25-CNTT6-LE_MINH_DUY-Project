#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_EMPLOYEES 100        
#define MAX_TIMESHEETS 1000      

// Cau truc Employee - Luu tru thong tin nhan vien
struct Employee {
    char empId[20];              
    char name[50];               
    char position[15];           // Chuc vu
    double baseSalary;           // Luong co ban
    int workDay;                
};

struct TimeSheet {
    char logId[20];              // Ma log cham cong
    char empId[20];              
    char date[20];               
    char status[10];             
};


struct Employee employees[MAX_EMPLOYEES];    
struct TimeSheet timesheets[MAX_TIMESHEETS];
int employeeCount = 0;          
int timesheetCount = 0;          

// KHAI BAO NGUYEN MAU HAM (Function prototypes)
void clearInputBuffer();
int isValidDate(const char* date);
int isEmployeeIdUnique(const char* empId);
int findEmployeeById(const char* empId);
int isTimesheetExists(const char* empId, const char* date);
void generateLogId(char* logId);
void addEmployee();
void updateEmployee();
void deleteEmployee();
void displayEmployees();
void searchEmployee();
void sortEmployees();
void timekeeping();
void viewTimesheet();
void displayMenu();

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    int choice;  
    
    printf("Khoi tao he thong Quan ly Nhan vien & Cham cong...\n");
    
    do {
        displayMenu();           
        scanf("%d", &choice);    
        clearInputBuffer();      
        
        switch (choice) {
            case 1:
                addEmployee();       
                break;
            case 2:
                updateEmployee();   
                break;
            case 3:
                deleteEmployee();    
                break;
            case 4:
                displayEmployees();  
                break;
            case 5:
                searchEmployee();   
                break;
            case 6:
                sortEmployees();     
                break;
            case 7:
                timekeeping();       
                break;
            case 8:
                viewTimesheet();     
                break;
            case 9:
                printf("Cam on ban da su dung chuong trinh. Hen gap lai!\n");
                break;
            default:
                printf("Lua chon khong hop le! Vui long chon tu 1-9.\n");
        }
        
        if (choice != 9) {
            printf("\nNhan phim Enter de tiep tuc...");
            getchar();
        }
        
    } while (choice != 9);  // Sua thanh 9

    return 0;  
}

int isValidDate(const char* date) {
    if (strlen(date) != 10) return 0;
    if (date[2] != '/' || date[5] != '/') return 0;
    
    int i;
    for ( i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;  
        if (!isdigit(date[i])) return 0;  
    }
    return 1;  
}

int isEmployeeIdUnique(const char* empId) {
    int i;
    for ( i = 0; i < employeeCount; i++) {
        if (strcmp(employees[i].empId, empId) == 0) {
            return 0; 
        }
    }
    return 1; 
}

int findEmployeeById(const char* empId) {
    int i;
    for ( i = 0; i < employeeCount; i++) {
        if (strcmp(employees[i].empId, empId) == 0) {
            return i; 
        }
    }
    return -1;  
}

int isTimesheetExists(const char* empId, const char* date) {
    int i;
    for ( i = 0; i < timesheetCount; i++) {
        if (strcmp(timesheets[i].empId, empId) == 0 && 
            strcmp(timesheets[i].date, date) == 0) {
            return 1;  
        }
    }
    return 0;  
}

// Ham tao ma log tu dong
void generateLogId(char* logId) {
    sprintf(logId, "LOG%04d", timesheetCount + 1);  // Dinh dang LOG0001, LOG0002,...
}

void displayMenu() {
    printf("\n=== HE THONG QUAN LY NHAN VIEN & CHAM CONG ===\n");
    printf("1. Them nhan vien moi\n");
    printf("2. Cap nhat ho so nhan vien\n");
    printf("3. Xoa nhan vien\n");
    printf("4. Hien thi danh sach nhan vien\n");
    printf("5. Tim kiem nhan vien\n");
    printf("6. Sap xep danh sach nhan vien\n");
    printf("7. Cham cong ngay\n");
    printf("8. Xem bang cong\n");
    printf("9. Thoat chuong trinh\n");
    printf("===============================================\n");
    printf("Chon chuc nang: ");
}

//1: Them nhan vien moi
void addEmployee() {
    if (employeeCount >= MAX_EMPLOYEES) {
        printf("Danh sach nhan vien da day! Khong the them moi.\n");
        return;
    }

    struct Employee newEmp;  // Tao nhan vien moi
    
    printf("\n=== THEM NHAN VIEN MOI ===\n");
    
    do {
        printf("Nhap ma nhan vien: ");
        fgets(newEmp.empId, sizeof(newEmp.empId), stdin);
        newEmp.empId[strcspn(newEmp.empId, "\n")] = 0; 
    
        if (strlen(newEmp.empId) == 0) {
            printf("Ma nhan vien khong duoc rong!\n");
        } else if (!isEmployeeIdUnique(newEmp.empId)) {
            printf("Ma nhan vien da ton tai! Vui long nhap ma khac.\n");
        } else {
            break;  
        }
    } while (1);

    do {
        printf("Nhap ten nhan vien: ");
        fgets(newEmp.name, sizeof(newEmp.name), stdin);
        newEmp.name[strcspn(newEmp.name, "\n")] = 0;
        
        if (strlen(newEmp.name) == 0) {
            printf("Ten nhan vien khong duoc rong!\n");
        } else {
            break;
        }
    } while (1);

    do {
        printf("Nhap chuc vu: ");
        fgets(newEmp.position, sizeof(newEmp.position), stdin);
        newEmp.position[strcspn(newEmp.position, "\n")] = 0;
        
        if (strlen(newEmp.position) == 0) {
            printf("Chuc vu khong duoc rong!\n");
        } else {
            break;
        }
    } while (1);

    do {
        printf("Nhap luong co ban: ");
        if (scanf("%lf", &newEmp.baseSalary) != 1 || newEmp.baseSalary <= 0) {
            printf("Luong co ban phai la so duong!\n");
            clearInputBuffer();
        } else {
            clearInputBuffer();
            break;
        }
    } while (1);
    newEmp.workDay = 0;
    employees[employeeCount] = newEmp;
    employeeCount++;
    printf("Them nhan vien thanh cong!\n");
}

//2: Cap nhat ho so nhan vien
void updateEmployee() {
    char empId[20]; 
    
    printf("\n=== CAP NHAT HO SO NHAN VIEN ===\n");
    printf("Nhap ma nhan vien can cap nhat: ");
    fgets(empId, sizeof(empId), stdin);
    empId[strcspn(empId, "\n")] = 0;

    int index = findEmployeeById(empId);
    if (index == -1) {
        printf("Khong tim thay nhan vien voi ma: %s\n", empId);
        return;
    }

    printf("Tim thay nhan vien: %s - %s\n", employees[index].empId, employees[index].name);
    printf("Chuc vu hien tai: %s\n", employees[index].position);
    printf("Luong co ban hien tai: %.2lf\n", employees[index].baseSalary);

    do {
        printf("Nhap chuc vu moi: ");
        fgets(employees[index].position, sizeof(employees[index].position), stdin);
        employees[index].position[strcspn(employees[index].position, "\n")] = 0;
        
        if (strlen(employees[index].position) == 0) {
            printf("Chuc vu khong duoc rong!\n");
        } else {
            break;
        }
    } while (1);

    do {
        printf("Nhap luong co ban moi: ");
        if (scanf("%lf", &employees[index].baseSalary) != 1 || employees[index].baseSalary <= 0) {
            printf("Luong co ban phai la so duong!\n");
            clearInputBuffer();
        } else {
            clearInputBuffer();
            break;
        }
    } while (1);

    printf("Cap nhat ho so thanh cong!\n");
}

void deleteEmployee() {
	char empId[20];
    char confirm; 
    
    printf("\n=== XOA NHAN VIEN ===\n");
    printf("Nhap ma nhan vien can xoa: ");
    fgets(empId, sizeof(empId), stdin);
    empId[strcspn(empId, "\n")] = 0;

    int index = findEmployeeById(empId);
    if (index == -1) {
        printf("Khong tim thay nhan vien voi ma: %s\n", empId);
        return;
    }

    printf("Tim thay nhan vien: %s - %s\n", employees[index].empId, employees[index].name);
    printf("Ban co chac chan muon xoa nhan vien nay? (y/n): ");
    scanf("%c", &confirm);
    clearInputBuffer();

    if (confirm == 'y' || confirm == 'Y') {
        int i;
        for ( i = index; i < employeeCount - 1; i++) {
            employees[i] = employees[i + 1];
        }
        employeeCount--;
        printf("Xoa nhan vien thanh cong!\n");
    } else {
        printf("Huy thao tac xoa.\n");
    }
}

void displayEmployees() {
	printf("\n========================= DANH SACH NHAN VIEN =========================\n");
    
    if (employeeCount == 0) {
        printf("Danh sach nhan vien rong!\n");
        return;
    }

    printf("%-10s %-20s %-15s %-12s %-10s\n", 
           "Ma NV", "Ten", "Chuc vu", "Luong co ban", "Ngay cong");
    printf("-----------------------------------------------------------------------\n");
    
    int i;
    for ( i = 0; i < employeeCount; i++) {
        printf("%-10s %-20s %-15s %-12.2lf %-10d\n", 
               employees[i].empId,
               employees[i].name,
               employees[i].position,
               employees[i].baseSalary,
               employees[i].workDay);
    }
}

void searchEmployee() {
}

void sortEmployees() {
}

void timekeeping() {
}

void viewTimesheet() {
}
