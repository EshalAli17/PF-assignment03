#include <stdio.h>
#include <string.h>

struct Employee {
    int employeeID;
    char name[50];
    char designation[50];
    float salary;
};

void displayEmployees(struct Employee emp[], int n){
    int i;
    printf("\nEmployee Records\n");
    printf("ID\tName\t\tDesignation\t\tSalary\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%-10s\t%-12s\t%.2f\n",
               emp[i].employeeID,
               emp[i].name,
               emp[i].designation,
               emp[i].salary);
    }
}

void findHighestSalary(struct Employee emp[], int n){
    int i, index = 0;
    float maxSalary = emp[0].salary;

    for (i = 1; i < n; i++)
    {
        if (emp[i].salary > maxSalary)
        {
            maxSalary = emp[i].salary;
            index = i;
        }
    }

    printf("\nEmployee with Highest Salary:\n");
    printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
            emp[index].employeeID,
            emp[index].name,
            emp[index].designation,
            emp[index].salary);
}

void searchEmployee(struct Employee emp[], int n){
    int choice;
    printf("\nSearch by:\n1. ID\n2. Name\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1){
        int id, i, found = 0;
        printf("Enter ID: ");
        scanf("%d", &id);

        for (i = 0; i < n; i++){
            if (emp[i].employeeID == id) {
                printf("Record Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       emp[i].employeeID,
                       emp[i].name,
                       emp[i].designation,
                       emp[i].salary);
                found = 1;
                break;
          }
        }

        if (!found)
            printf("Employee not found.\n");
}

    else if (choice == 2){
        char searchName[50];
        int i, found = 0;
        printf("Enter Name: ");
        scanf("%s", searchName);

        for (i = 0; i < n; i++){
            if (strcmp(emp[i].name, searchName) == 0){  // case-sensitive
                printf("Record Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %.2f\n",
                       emp[i].employeeID,
                       emp[i].name,
                       emp[i].designation,
                       emp[i].salary);
                found = 1;
                break;
            }
        }

        if (!found)
            printf("Employee not found.\n");
    }

    else
        printf("Invalid choice.\n");
}

int main(){
    int n, i;
    printf("How many employees? ");
    scanf("%d", &n);

    struct Employee emp[n];

    // input loop
    for (i = 0; i < n; i++){
        printf("\nEnter details for employee %d:\n", i + 1);
        printf("ID: ");
        scanf("%d", &emp[i].employeeID);

        printf("Name: ");
        scanf("%s", emp[i].name);

        printf("Designation: ");
        scanf("%s", emp[i].designation);

        printf("Salary: ");
        scanf("%f", &emp[i].salary);
    }

    displayEmployees(emp, n);
    findHighestSalary(emp, n);
    searchEmployee(emp, n);

    return 0;
}
//To implement a direct salary update function, you'll define a new function, such as adjustCompensation(), 
//that accepts the array of employee structures and the size (n) as parameters. 
//Since arrays are passed by reference (via a pointer to the first element), 
//the function gains direct access to the original data in memory. 
//Inside this function, you use a simple for loop to iterate through the array, check a specific condition (e.g., job role or tenure), 
//and then mutably modify the emp[i].salary field, ensuring the change is permanent in the main program's data set.

