#include <stdio.h>

struct Product
{
    char name[30];
    float price, amount;
    int qty;
};

// Function 1: Input Details
void input(struct Product p[], int n)
{
    int i;
    for(i = 0; i < n; i++)
    {
        printf("\nEnter Product Name: ");
        scanf("%s", p[i].name);

        printf("Enter Price: ");
        scanf("%f", &p[i].price);

        printf("Enter Quantity: ");
        scanf("%d", &p[i].qty);

        p[i].amount = p[i].price * p[i].qty;
    }
}

// Function 2: Calculate Total
float total(struct Product p[], int n)
{
    int i;
    float sum = 0;

    for(i = 0; i < n; i++)
        sum = sum + p[i].amount;

    return sum;
}

// Function 3: Calculate Discount
float discount(float sum)
{
    if(sum >= 5000)
        return sum * 0.05;
    else
        return 0;
}

// Function 4: Calculate Final Amount
float finalAmount(float sum, float dis)
{
    return sum - dis;
}

// Function 5: Display Bill
void display(struct Product p[], int n, float sum, float dis, float grand)
{
    int i;

    printf("\n------ SUPERMARKET BILL ------");
    printf("\nName\tPrice\tQty\tAmount");

    for(i = 0; i < n; i++)
    {
        printf("\n%s\t%.2f\t%d\t%.2f",
        p[i].name, p[i].price, p[i].qty, p[i].amount);
    }

    printf("\nSubtotal = %.2f", sum);
    printf("\nDiscount = %.2f", dis);
    printf("\nGrand Total = %.2f", grand);
}

// Function 6: Save Bill
void saveBill(float grand)
{
    FILE *fp;

    fp = fopen("bill.txt", "w");

    if(fp != NULL)
    {
        fprintf(fp, "Grand Total = %.2f", grand);
        fclose(fp);
        printf("\nBill Saved Successfully!");
    }
    else
        printf("\nFile Error!");
}

// Main Function
int main()
{
    struct Product p[20];
    int n;
    float sum, dis, grand;

    printf("SUPERMARKET BILLING SYSTEM\n");
    printf("Enter Number of Products: ");
    scanf("%d", &n);

    input(p, n);

    sum = total(p, n);
    dis = discount(sum);
    grand = finalAmount(sum, dis);

    display(p, n, sum, dis, grand);

    saveBill(grand);

    return 0;
}