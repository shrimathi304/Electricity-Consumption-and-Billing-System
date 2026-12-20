#include <stdio.h>

double calculateBill(double units)
{
    double bill = 0;

    if (units <= 100)
    {
        bill = units * 1.50;
    }
    else if (units <= 200)
    {
        bill = (100 * 1.50) +
               ((units - 100) * 2.50);
    }
    else if (units <= 300)
    {
        bill = (100 * 1.50) +
               (100 * 2.50) +
               ((units - 200) * 4.00);
    }
    else
    {
        bill = (100 * 1.50) +
               (100 * 2.50) +
               (100 * 4.00) +
               ((units - 300) * 6.00);
    }

    bill = bill + 50;

    return bill;
}

int main()
{
    int consumerID;
    double units, totalAmount;

    printf("Enter Consumer ID: ");
    scanf("%d", &consumerID);

    printf("Enter Units Consumed: ");
    scanf("%lf", &units);

    if (units < 0)
    {
        printf("Invalid units!\n");
        return 0;
    }

    totalAmount = calculateBill(units);

    printf("\n===== ELECTRICITY BILL =====\n");
    printf("Consumer ID : %d\n", consumerID);
    printf("Units       : %.2f\n", units);
    printf("Fixed Charge: Rs. 50.00\n");
    printf("Total Bill  : Rs. %.2f\n", totalAmount);

    return 0;
}