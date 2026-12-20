
#include <stdio.h>
#include <string.h>

#define MAX 100

/* Electricity Bill Structure */
typedef struct {
    int billNumber;
    int consumerID;
    char month[20];
    double units;
    double amount;
} ElectricityBill;

/* Global Variables */
int totalConsumers = 3;
int totalBills = 3;

ElectricityBill bills[MAX] = {
    {1001, 101, "December", 150, 325.00},
    {1002, 102, "December", 350, 1050.00},
    {1003, 103, "December", 80, 170.00}
};

/* Function Declarations */
void displayBills(void);
void generateReport(void);

/* Display All Generated Bills */
void displayBills(void)
{
    int i;

    printf("\n========== BILL DETAILS ==========\n");

    if (totalBills == 0) {
        printf("No bills generated.\n");
        return;
    }

    for (i = 0; i < totalBills; i++) {
        printf("\nBill Number    : %d\n", bills[i].billNumber);
        printf("Consumer ID    : %d\n", bills[i].consumerID);
        printf("Month          : %s\n", bills[i].month);
        printf("Units          : %.2f\n", bills[i].units);
        printf("Bill Amount    : Rs. %.2f\n", bills[i].amount);
    }
}

/* Generate Electricity Report */
void generateReport(void)
{
    int i, highConsumption = 0;
    double totalUnits = 0;
    double totalAmount = 0;

    printf("\n========== ELECTRICITY REPORT ==========\n");

    if (totalBills == 0) {
        printf("No billing records available.\n");
        return;
    }

    for (i = 0; i < totalBills; i++) {
        totalUnits += bills[i].units;
        totalAmount += bills[i].amount;

        if (bills[i].units > 300) {
            highConsumption++;

            printf("\nHigh Consumption Alert!\n");
            printf("Consumer ID : %d\n", bills[i].consumerID);
            printf("Month       : %s\n", bills[i].month);
            printf("Units       : %.2f\n", bills[i].units);
        }
    }

    printf("\nTotal Consumers       : %d\n", totalConsumers);
    printf("Total Bills Generated : %d\n", totalBills);
    printf("Total Units Consumed  : %.2f\n", totalUnits);
    printf("Total Revenue         : Rs. %.2f\n", totalAmount);
    printf("High Consumption Bills: %d\n", highConsumption);
}

/* Main Function */
int main(void)
{
    int choice;

    do {
        printf("\n========== MEMBER 4 : REPORTS ==========\n");
        printf("1. Display All Bills\n");
        printf("2. Generate Electricity Report\n");
        printf("3. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayBills();
                break;

            case 2:
                generateReport();
                break;

            case 3:
                printf("\nThank you!\n");
                break;

            default:
                printf("\nInvalid choice. Try again.\n");
        }

    } while (choice != 3);

    return 0;
}

