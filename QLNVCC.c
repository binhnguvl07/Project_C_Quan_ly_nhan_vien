#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

// Struct
typedef struct {
    char empId[20];
    char name[50];
    char position[15];
    double baseSalary;
    int workDays;
} Employee;

typedef struct {
    char logId[20];
    char empId[20];
    char date[20];
    char status[10];
} TimeSheet;

// Utility Function
int valid;

void removeNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int isEmpty(char *str) {
    for (int i = 0; i < strlen(str); i++) {
        if (!isspace(str[i])) return 0;
    }
    return 1;
}

void clearBuffer() {
    while(getchar() != '\n');
}

void getString(char suggest[], char *string, int maxSize) {
    do {
        printf("%s: ", suggest);
        fgets(string, maxSize, stdin);
        removeNewline(string);
        
        if(isEmpty(string)) {
            printf("--> Please do not leave blank!\n");
            valid = 0;
        } else {
            valid = 1;
        }
    } while (!valid);
}

int getInt(char suggest[]) { 
    char input[100]; 
    int value; 
    do { 
        printf("%s: ", suggest); 
        fgets(input, 100, stdin); 
        removeNewline(input); 
        if(isEmpty(input)) { 
            printf("--> Please do not leave blank!\n"); 
            continue; 
        } 
        value = atoi(input); 
        if(value <= 0) { printf("--> Invalid!\n"); 
        } else {
             return value; 
        } 
    } while(1); 
}

double getDouble(char suggest[]) { 
    char input[100]; char *endPtr; 
    double value; 
    do { 
        printf("%s: ", suggest); 
        fgets(input, sizeof(input), stdin); 
        removeNewline(input); 
        if(isEmpty(input)) { 
            printf("--> Please do not leave blank!\n"); 
            continue;
        } 
        value = strtod(input, &endPtr); 
        if(*endPtr != '\0') { 
            printf("--> Invalid number format!\n"); 
        } else if(value <= 0) { 
            printf("--> Value must be greater than 0!\n"); 
        } else { 
            return value; 
        } 
    } while(1); 
}

int findEmployeeById(Employee empList[], int size, char *empId) {
    for(int i = 0; i < size; i++) {
        if(strcmp(empList[i].empId, empId) == 0) {
            return i;
        }
    }
    return -1;
}

int isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int isValidDateFunc(int day, int month, int year) {
    if (year < 1900 || year > 2100) return 0;
    if (month < 1 || month > 12) return 0;

    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month == 2 && isLeapYear(year)) {
        if (day >= 1 && day <= 29) return 1;
        else return 0;
    }

    if (day >= 1 && day <= daysInMonth[month]) return 1;

    return 0;
}


//F01: Add Employee
int addEmployee(Employee empList[], int size) {
    Employee newEmp;

    printf("\n+------------------------Add New Employee------------------------+\n");
    clearBuffer();

    do {
        getString("Employee ID", newEmp.empId, sizeof(newEmp.empId));
        if(findEmployeeById(empList, size, newEmp.empId) != -1) {
            printf("--> Employee ID already exists!\n");
        } else {
            break;
        }
    } while (1);

    getString("Employee name", newEmp.name, sizeof(newEmp.name));

    getString("Employee position", newEmp.position, sizeof(newEmp.position));

    newEmp.baseSalary = getDouble("Employee salary");

    newEmp.workDays = 0;

    empList[size] = newEmp;
    printf("\n--> Employee added successfully!\n");
    return size + 1;
}

//F02: Update Employee
void updateEmployee(Employee empList[], int size) {
    char empId[20];

    if(size == 0) {
        printf("\n--> The employee list is empty!\n");
        return;
    }

    printf("\n+---------------------Update Employee Profile--------------------+\n");
    clearBuffer();

    getString("Enter the employee ID to update", empId, sizeof(empId));

    int index = findEmployeeById(empList, size, empId);

    if(index == -1) {
        printf("\n--> No employee found with the ID %s!\n", empId);
        return;
    }

    printf("\n+--------------------Current Employee Profile--------------------+\n");
    printf("|Employee ID           : %-39s |\n", empList[index].empId);
    printf("|Name                  : %-39s |\n", empList[index].name);
    printf("|Position              : %-39s |\n", empList[index].position);
    printf("|Base salary           : %-39.2f |\n", empList[index].baseSalary);
    printf("|Number of working days: %-39d |\n", empList[index].workDays);

    printf("\n+-------------------Updated The New Information------------------+\n");

    getString("New position", empList[index].position, sizeof(empList[index].position));

    empList[index].baseSalary = getDouble("New salary");

    empList[index].workDays = getInt("New working days");

    printf("\n--> Updated successfully!\n");
}

//F03: Delete Employee
int deleteEmployee(Employee empList[], int size) {
    char empId[20];
    char confirm;

    if(size == 0) {
        printf("\n--> The employee list is empty!\n");
        return size;
    }

    printf("\n+--------------------Fire Employee-------------------+\n");
    clearBuffer();

    getString("Enter the employee ID to fire", empId, sizeof(empId));

    int index = findEmployeeById(empList, size, empId);

    if(index == -1) {
        printf("\n--> No employee found with the ID %s!\n", empId);
        return size;
    }

    printf("\n+-----------------Employee Infomation----------------+\n");
    printf("|Employee ID: %-38s |\n", empList[index].empId);
    printf("|Name       : %-38s |\n", empList[index].name);
    printf("|Position   : %-38s |", empList[index].position);
    printf("\n+----------------------------------------------------+\n");
    printf("Are you sure you want to fire this employee? (Y/N): ");
    scanf(" %c", &confirm);

    if(confirm == 'Y' || confirm == 'y') {
        for(int i = index; i < size - 1; i++) {
            empList[i] = empList[i + 1];
        }
        printf("\n--> Employee fired successfully!\n");
        return size - 1;
    } else if(confirm == 'N' || confirm == 'n') {
        printf("\n--> Operation cancelled!\n");
        return size;
    }  else {
        printf("\n--> Invalid!");
        return size;
    }
}

//F04: Display Employees
void displayEmployees(Employee empList[], int size) {
    if(size == 0) {
        printf("\n--> The employee list is empty!\n");
        return;
    }

    int pageSize = 5;
    int totalPages = (size + pageSize - 1) / pageSize;
    int currentPage = 1;

    while(1) {
        int start = (currentPage - 1) * pageSize;
        int end = start + pageSize;
        if(end > size) end = size;

        printf("\n+-------------------------Employee List--------------------------+\n");
        printf("Page %d/%d (Showing %d-%d of %d employees)\n", 
               currentPage, totalPages, start + 1, end, size);
        printf("=====================================================================================\n");
        printf("%-15s | %-25s | %-12s | %-12s | %s\n",
               "Employee ID", "Name", "Position", "Salary", "Work Days");
        printf("-------------------------------------------------------------------------------------\n");

        for(int i = start; i < end; i++) {
            printf("%-15s | %-25s | %-12s | %12.2f | %9d\n",
                   empList[i].empId,
                   empList[i].name,
                   empList[i].position,
                   empList[i].baseSalary,
                   empList[i].workDays);
        }

        printf("=====================================================================================\n");

        printf("\n");
        if(currentPage > 1) printf("[P] Previous page  ");
        if(currentPage < totalPages) printf("[N] Next page  ");
        printf("[Q] Back to menu\n");
        printf("Your choice: ");

        char choice;
        scanf(" %c", &choice);

        if(choice == 'q' || choice == 'Q') {
            break;
        } else if((choice == 'n' || choice == 'N') && currentPage < totalPages) {
            currentPage++;
        } else if((choice == 'p' || choice == 'P') && currentPage > 1) {
            currentPage--;
        } else if((choice == 'n' || choice == 'N') && currentPage >= totalPages) {
            printf("\n--> This is the last page!\n");
            printf("--> Enter to continue...");
            clearBuffer();
        } else if((choice == 'p' || choice == 'P') && currentPage <= 1) {
            printf("\n--> This is the first page!\n");
            printf("--> Enter to continue...");
            clearBuffer();
        } else {
            printf("\n--> Invalid choice!\n");
            printf("--> Enter to continue...");
            clearBuffer();
        }
    }
}

//F05: Search Employee
void searchEmployee(Employee empList[], int size) {
    char keyword[50];
    int found = 0;

    if(size == 0) {
        printf("\n--> The employee list is empty!\n");
        return;
    }

    printf("\n+------------------------Search Employee-------------------------+\n");
    clearBuffer();
    getString("Enter keyword to search (name)", keyword, sizeof(keyword));

    printf("\n+---------------------------Search Results-----------------------+\n");
    printf("Keyword: \"%s\"\n", keyword);
    printf("=====================================================================================\n");
    printf("%-15s | %-25s | %-12s | %-12s | %s\n",
           "Employee ID", "Name", "Position", "Salary", "Work Days");
    printf("-------------------------------------------------------------------------------------\n");

    for(int i = 0; i < size; i++) {
        if(strstr(empList[i].name, keyword) != NULL) {
            printf("%-15s | %-25s | %-12s | %12.2f | %9d\n",
                   empList[i].empId,
                   empList[i].name,
                   empList[i].position,
                   empList[i].baseSalary,
                   empList[i].workDays);
            found++;
        }
    }

    printf("=====================================================================================\n");

    if(found == 0) {
        printf("--> No employee found with keyword \"%s\"!\n", keyword);
    } else {
        printf("--> Found %d employee(s).\n", found);
    }

    printf("\nPress Enter to continue...");
    clearBuffer();
}

//F06: Sort Employees
void sortEmployees(Employee empList[], int size) {
    int sortBy, order;

    if(size == 0) {
        printf("\n--> The employee list is empty!\n");
        return;
    }

    printf("\n+------------------------Sort Employees--------------------------+\n");
    printf("|Sort by:                                                        |\n");
    printf("|1. Base Salary                                                  |\n");
    printf("|2. Work Days                                                    |\n");
    printf("+----------------------------------------------------------------+\n");  
    printf("Enter your choice: ");
    clearBuffer();

    if(scanf("%d", &sortBy) != 1 || (sortBy != 1 && sortBy != 2)) {
        printf("\n--> Invalid choice!\n");
        clearBuffer();
        return;
    }

    printf("\n+----------------------------Order-------------------------------+\n");
    printf("|1. Ascending (Increasing)                                       |\n");
    printf("|2. Descending (Decreasing)                                      |\n");
    printf("+----------------------------------------------------------------+\n");
    printf("Enter your choice: ");
    clearBuffer();

    if(scanf("%d", &order) != 1 || (order != 1 && order != 2)) {
        printf("\n--> Invalid choice!\n");
        clearBuffer();
        return;
    }

    for(int i = 0; i < size - 1; i++) {
        for(int j = i + 1; j < size; j++) {
            int shouldSwap = 0;

            if(sortBy == 1) {
                if(order == 1) {
                    shouldSwap = empList[i].baseSalary > empList[j].baseSalary;
                } else {
                    shouldSwap = empList[i].baseSalary < empList[j].baseSalary;
                }
            } else {
                if(order == 1) {
                    shouldSwap = empList[i].workDays > empList[j].workDays;
                } else {
                    shouldSwap = empList[i].workDays < empList[j].workDays;
                }
            }

            if(shouldSwap) {
                Employee temp = empList[i];
                empList[i] = empList[j];
                empList[j] = temp;
            }
        }
    }

    printf("\n--> Sorted successfully!\n");
    
    printf("\nPress Enter to view sorted list...");
    clearBuffer();
    displayEmployees(empList, size);
}

//F07: Time Keeping
int timeKeepingEdit(Employee empList[], int empCount, TimeSheet tsList[], int tsCount) {
    char empId[20];
    char checkInDate[20];
    
    if(empCount == 0) {
        printf("\n--> The employee list is empty!\n");
        return tsCount;
    }
    
    printf("\n+------------------------Time Keeping----------------------------+\n");
    clearBuffer();
    
    getString("Enter employee ID", empId, sizeof(empId));
    
    int empIndex = findEmployeeById(empList, empCount, empId);
    if(empIndex == -1) {
        printf("\n--> No employee found with the ID %s!\n", empId);
        return tsCount;
    }
    
    int isValidDate = 0;
    do {
        getString("Enter date (dd/mm/yyyy)", checkInDate, sizeof(checkInDate));
        
        int day, month, year;
        if(sscanf(checkInDate, "%d/%d/%d", &day, &month, &year) == 3) {
            if (isValidDateFunc(day, month, year)) {
                isValidDate = 1;
            } else {
                printf("--> Invalid date!\n");
            }
        } else {
            printf("--> Invalid date format! Use dd/mm/yyyy\n");
        }
    } while(!isValidDate);
    
    for(int i = 0; i < tsCount; i++) {
        if(strcmp(tsList[i].empId, empId) == 0 && strcmp(tsList[i].date, checkInDate) == 0) {
            printf("\n--> Employee %s has already clocked in on %s!\n", empId, checkInDate);
            return tsCount;
        }
    }
    

    sprintf(tsList[tsCount].logId, "LOG%04d", tsCount + 1);
    strcpy(tsList[tsCount].empId, empId);
    strcpy(tsList[tsCount].date, checkInDate);
    strcpy(tsList[tsCount].status, "Worked");
    

    empList[empIndex].workDays++;
    
    printf("\n+------------------------Time Keeping Success--------------------+\n");
    printf("|Log ID     : %-50s |\n", tsList[tsCount].logId);
    printf("|Employee ID: %-50s |\n", empId);
    printf("|Name       : %-50s |\n", empList[empIndex].name);
    printf("|Date       : %-50s |\n", checkInDate);
    printf("|Status     : %-50s |\n", "Worked");
    printf("|Work Days  : %-50d |\n", empList[empIndex].workDays);
    printf("+----------------------------------------------------------------+\n");
    
    return tsCount + 1;
}

//F08: View Personal TimeSheet
void viewEmployeeTimeSheet(Employee empList[], int empCount, TimeSheet tsList[], int tsCount) {
    char empId[20];
    int found = 0;
    
    if(empCount == 0) {
        printf("\n--> The employee list is empty!\n");
        return;
    }
    
    printf("\n+-------------------View Personal TimeSheet---------------------+\n");
    clearBuffer();
    
    getString("Enter employee ID", empId, sizeof(empId));
    
    int empIndex = findEmployeeById(empList, empCount, empId);
    if(empIndex == -1) {
        printf("\n--> No employee found with the ID %s!\n", empId);
        return;
    }
    
    printf("\n+--------------------Employee Information------------------------+\n");
    printf("|Employee ID: %-50s |\n", empList[empIndex].empId);
    printf("|Name       : %-50s |\n", empList[empIndex].name);
    printf("|Position   : %-50s |\n", empList[empIndex].position);
    printf("|Total Work Days: %-46d |\n", empList[empIndex].workDays);
    printf("+----------------------------------------------------------------+\n");
    
    printf("\n+------------------------TimeSheet Records-----------------------+\n");
    printf("%-15s | %-15s | %-15s | %-15s\n", "Log ID", "Employee ID", "Date", "Status");
    printf("----------------------------------------------------------------\n");
    
    for(int i = 0; i < tsCount; i++) {
        if(strcmp(tsList[i].empId, empId) == 0) {
            printf("%-15s | %-15s | %-15s | %-15s\n",
                   tsList[i].logId,
                   tsList[i].empId,
                   tsList[i].date,
                   tsList[i].status);
            found++;
        }
    }
    
    printf("================================================================\n");
    
    if(found == 0) {
        printf("--> No timesheet records found for employee %s!\n", empId);
    } else {
        printf("--> Found %d timesheet record(s).\n", found);
    }
    
    printf("\nPress Enter to continue...");
    getchar();
}

//F07: timekeeping for employee
int timeKeeping(Employee empList[], int empCount, TimeSheet tsList[], int tsCount) {
    char empId[20];
    char checkInDate[20];
    
    if(empCount == 0) {
        printf("\n--> The employee list is empty!\n");
        return tsCount;
    }
    
    printf("\n+------------------------Time Keeping----------------------------+\n");
    clearBuffer();
    
    getString("Enter employee ID", empId, sizeof(empId));
    
    int empIndex = findEmployeeById(empList, empCount, empId);
    if(empIndex == -1) {
        printf("\n--> No employee found with the ID %s!\n", empId);
        return tsCount;
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    sprintf(checkInDate, "%02d/%02d/%04d",
            t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);

    for(int i = 0; i < tsCount; i++) {
        if(strcmp(tsList[i].empId, empId) == 0 && strcmp(tsList[i].date, checkInDate) == 0) {
            printf("\n--> Employee %s has already clocked in on %s!\n", empId, checkInDate);
            return tsCount;
        }
    }

    sprintf(tsList[tsCount].logId, "LOG%04d", tsCount + 1);
    strcpy(tsList[tsCount].empId, empId);
    strcpy(tsList[tsCount].date, checkInDate);
    strcpy(tsList[tsCount].status, "Worked");

    empList[empIndex].workDays++;
    
    printf("\n+------------------------Time Keeping Success--------------------+\n");
    printf("|Log ID     : %-50s |\n", tsList[tsCount].logId);
    printf("|Employee ID: %-50s |\n", empId);
    printf("|Name       : %-50s |\n", empList[empIndex].name);
    printf("|Date       : %-50s |\n", checkInDate);
    printf("|Status     : %-50s |\n", "Worked");
    printf("|Work Days  : %-50d |\n", empList[empIndex].workDays);
    printf("+----------------------------------------------------------------+\n");
    
    return tsCount + 1;
}

// Main Menu
int main() {
    Employee empList[100] = {   
        {"NV01", "Nguyen Minh Duc", "Coder", 18000, 0},
        {"NV02", "Rocky Skibidi", "Yapper", 0, 0},
        {"NV03", "Teu an xoi", "Jobibi", 33000, 0},
        {"NV04", "De choat", "Rapper", 5000, 0},
        {"NV05", "Luffy", "Vua bien ca", 30000000, 0},
        {"NV06", "Nguyen Van Tru", "Coder", 20000, 0},
        {"NV07", "Nguyen Van Duc", "Artist", 3000, 0},
    };
    TimeSheet tsList[1000];
    int empCount = 7;
    int tsCount = 0;
    int menuChoice, adminChoice, employeeChoice;

    do {
        printf("\n+---------------------Main Menu----------------------+\n");
        printf("|1. Admin menu                                       |\n");
        printf("|2. Employee menu                                    |\n");
        printf("|3. Quit                                             |\n");
        printf("+----------------------------------------------------+\n");
        printf("Enter your choice: ");

        if(scanf("%d", &menuChoice) != 1) {
            clearBuffer();
            printf("\n--> Please, enter number from 1 to 3!\n");
            continue;
        }

        switch(menuChoice) {
            case 1:
                do {
                    printf("\n+---------------------Admin Menu---------------------+\n");
                    printf("|1. Add an employee                                  |\n");
                    printf("|2. Update employee profile                          |\n");
                    printf("|3. Fire employee                                    |\n");
                    printf("|4. Show employees list                              |\n");
                    printf("|5. Employee search                                  |\n");
                    printf("|6. Sort employees                                   |\n");
                    printf("|7. Employee timesheet                               |\n");
                    printf("|8. View employee time sheet                         |\n");
                    printf("|9. Back to main menu                                |\n");
                    printf("+----------------------------------------------------+\n");
                    printf("Enter your choice: ");

                    if(scanf("%d", &adminChoice) != 1) {
                        clearBuffer();
                        printf("\n--> Please, enter number from 1 to 9!\n");
                        continue;
                    }

                    switch(adminChoice) {
                        case 1: empCount = addEmployee(empList, empCount); break;
                        case 2: updateEmployee(empList, empCount); break;
                        case 3: empCount = deleteEmployee(empList, empCount); break;
                        case 4: displayEmployees(empList, empCount); break;
                        case 5: searchEmployee(empList, empCount); break;
                        case 6: sortEmployees(empList, empCount); break;
                        case 7: tsCount = timeKeepingEdit(empList, empCount, tsList, tsCount); break;
                        case 8: viewEmployeeTimeSheet(empList, empCount, tsList, tsCount); break;
                        case 9: printf("\n--> Returning to main menu...\n"); break;
                        default: printf("\n--> Please, enter number from 1 to 9!\n");
                    }
                } while(adminChoice != 9);
                break;
            
            case 2: 
                    do {
                        printf("\n+--------------------Employee Menu-------------------+\n");
                        printf("|1. Timekeeping                                      |\n");
                        printf("|2. Back to main menu                                |\n");
                        printf("+----------------------------------------------------+\n");
                        printf("Enter your choice: ");

                        if(scanf("%d", &employeeChoice) != 1) {
                            clearBuffer();
                            printf("\n--> Please, enter number from 1 to 2!\n");
                            continue;
                        }

                        switch(employeeChoice) {
                            case 1: printf("\n--> Coming soon...\n"); break;
                            case 2: printf("\n--> Returning to main menu...\n"); break;
                            default: printf("\n--> Please, enter number from 1 to 2!\n");
                        }
                    } while(employeeChoice != 2);
                break;
                
            case 3: 
                printf("\n--> Thank you for using the program!\n"); 
                break;
                
            default: 
                printf("\n--> Please, enter number from 1 to 3!\n");
        }

    } while(menuChoice != 3);

    return 0;
}