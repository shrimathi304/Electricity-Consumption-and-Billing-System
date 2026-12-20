#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int consumerID;
    char month[20];
    double previousReading;
    double currentReading;
    double units;
} MeterReading;

typedef struct {
    int consumerID;
} Consumer;

Consumer consumers[MAX] = {
    {101}, {102}, {103}
};

int totalConsumers = 3;
int totalReadings = 0;

MeterReading readings[MAX];

int readInt(const char prompt[])
{
    int value;
    printf("%s", prompt);
    scanf("%d", &value);
    return value;
}

double readDouble(const char prompt[])
{
    double value;
    printf("%s", prompt);
    scanf("%lf", &value);
    return value;
}

int findConsumer(int id)
{
    int i;

    for (i = 0; i < totalConsumers; i++) {
        if (consumers[i].consumerID == id)
            return i;
    }

    return -1;
}

double calculateUnits(double previous, double current)
{
    return current - previous;
}

void saveReadings(void)
{
    FILE *fp = fopen("readings.dat", "wb");

    if (fp == NULL) {
        printf("Error saving meter readings.\n");
        return;
    }

    fwrite(&totalReadings, sizeof(int), 1, fp);
    fwrite(readings, sizeof(MeterReading),
           totalReadings, fp);

    fclose(fp);
}

void recordReading(void)
{
    int id, index;
    double previous, current, units;
    char month[20];

    if (totalReadings >= MAX) {
        printf("Reading storage is full.\n");
        return;
    }

    printf("\n--- Record Meter Reading ---\n");

    id = readInt("Enter Consumer ID: ");

    index = findConsumer(id);

    if (index == -1) {
        printf("Consumer not found. Register first.\n");
        return;
    }

    printf("Enter Billing Month: ");
    scanf(" %19[^\n]", month);

    previous = readDouble("Enter Previous Reading: ");
    current = readDouble("Enter Current Reading: ");

    if (previous < 0 || current < previous) {
        printf("Invalid meter readings.\n");
        return;
    }

    units = calculateUnits(previous, current);

    readings[totalReadings].consumerID = id;
    strcpy(readings[totalReadings].month, month);
    readings[totalReadings].previousReading = previous;
    readings[totalReadings].currentReading = current;
    readings[totalReadings].units = units;

    totalReadings++;

    saveReadings();

    printf("\nReading recorded successfully!\n");
    printf("Units Consumed: %.2f\n", units);
}

int main(void)
{
    int choice;

    do {
        printf("\n===== METER READING MODULE =====\n");
        printf("1. Record Meter Reading\n");
        printf("2. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                recordReading();
                break;

            case 2:
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 2);

    return 0;
}
