
#include <stdio.h>
#include <string.h>

#define MAX 100

/* Union for Meter Information */
typedef union {
    char digitalMeterID[30];
    char conventionalMeterID[30];
} MeterInfo;

/* Structure for Consumer Details */
typedef struct {
    int consumerID;
    char name[50];
    char address[100];
    int meterType;
    MeterInfo meter;
} Consumer;

Consumer consumers[MAX];
int totalConsumers = 0;

/* Read String */
void readLine(char text[], int size)
{
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    }
}

/* Read Integer */
int readInt(const char prompt[])
{
    char input[100];
    int value;

    while (1) {
        printf("%s", prompt);
        readLine(input, sizeof(input));

        if (sscanf(input, "%d", &value) == 1)
            return value;

        printf("Invalid input. Enter a number.\n");
    }
}

/* Find Consumer */
int findConsumer(int id)
{
    int i;

    for (i = 0; i < totalConsumers; i++) {
        if (consumers[i].consumerID == id)
            return i;
    }

    return -1;
}

/* Register Consumer */
void registerConsumer(void)
{
    Consumer *ptr;
    int choice;

    if (totalConsumers >= MAX) {
        printf("Consumer storage is full.\n");
        return;
    }

    ptr = &consumers[totalConsumers];

    printf("\n--- Consumer Registration ---\n");

    ptr->consumerID = readInt("Enter Consumer ID: ");

    if (findConsumer(ptr->consumerID) != -1) {
        printf("Consumer ID already exists.\n");
        return;
    }

    printf("Enter Consumer Name: ");
    readLine(ptr->name, sizeof(ptr->name));

    printf("Enter Address: ");
    readLine(ptr->address, sizeof(ptr->address));

    printf("\nSelect Meter Type:\n");
    printf("1. Digital Meter\n");
    printf("2. Conventional Meter\n");

    choice = readInt("Enter choice: ");

    if (choice != 1 && choice != 2) {
        printf("Invalid meter type.\n");
        return;
    }

    ptr->meterType = choice;

    if (choice == 1) {
        printf("Enter Digital Meter ID: ");
        readLine(ptr->meter.digitalMeterID,
                 sizeof(ptr->meter.digitalMeterID));
    }
    else {
        printf("Enter Conventional Meter ID: ");
        readLine(ptr->meter.conventionalMeterID,
                 sizeof(ptr->meter.conventionalMeterID));
    }

    totalConsumers++;

    printf("\nConsumer registered successfully!\n");
}

/* Display Consumer Details */
void displayConsumers(void)
{
    int i;

    printf("\n========== CONSUMER DETAILS ==========\n");

    if (totalConsumers == 0) {
        printf("No consumers registered.\n");
        return;
    }

    for (i = 0; i < totalConsumers; i++) {

        printf("\nConsumer ID : %d\n",
               consumers[i].consumerID);

        printf("Name        : %s\n",
               consumers[i].name);

        printf("Address     : %s\n",
               consumers[i].address);

        if (consumers[i].meterType == 1) {
            printf("Meter Type  : Digital\n");
            printf("Meter ID    : %s\n",
                   consumers[i].meter.digitalMeterID);
        }
        else {
            printf("Meter Type  : Conventional\n");
            printf("Meter ID    : %s\n",
                   consumers[i].meter.conventionalMeterID);
        }
    }
}

/* Main Function for Individual Testing */
int main(void)
{
    int choice;

    do {
        printf("\n===== CONSUMER MANAGEMENT =====\n");
        printf("1. Register Consumer\n");
        printf("2. Display Consumers\n");
        printf("3. Search Consumer\n");
        printf("4. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                registerConsumer();
                break;

            case 2:
                displayConsumers();
                break;

            case 3: {
                int id, index;

                id = readInt("Enter Consumer ID: ");
                index = findConsumer(id);

                if (index != -1)
                    printf("Consumer found: %s\n",
                           consumers[index].name);
                else
                    printf("Consumer not found.\n");

                break;
            }

            case 4:
                printf("Exiting Consumer Management.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 4);

    return 0;
}

