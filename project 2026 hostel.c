#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void printCenter(char text[])
{
    printf("\t\t\t%s\n", text);
}

typedef struct
{
    int id;
    char name[50];
} Member;

typedef struct
{
    int id;
    char date[12];
    char description[60];
    char category[25];
    float amount;
    int payerId;
} Expense;

typedef struct
{
    int id;
    int memberId;
    float amount;
    char date[12];
} Payment;

Member members[MAX];
Expense expenses[MAX];
Payment payments[MAX];

int memberCount = 0;
int expenseCount = 0;
int paymentCount = 0;


void saveAll(void);
void loadAll(void);

void memberRegistration(void);
void viewMembers(void);
void deleteMember(void);

void addExpense(void);
void viewExpenses(void);
void calculateSharedExpenses(void);
void viewIndividualBalance(void);

void recordPayment(void);
void viewPaymentHistory(void);

void mainMenu(void);

int memberExists(int id);
const char *memberName(int id);

float totalExpenses(void);
float memberExpensePaid(int id);
float memberPayments(int id);

int memberExists(int id)
{
    int i;

    for(i = 0; i < memberCount; i++)
    {
        if(members[i].id == id)
            return 1;
    }

    return 0;
}

const char *memberName(int id)
{
    int i;

    for(i = 0; i < memberCount; i++)
    {
        if(members[i].id == id)
            return members[i].name;
    }

    return "Unknown";
}

float totalExpenses(void)
{
    int i;
    float total = 0;

    for(i = 0; i < expenseCount; i++)
    {
        total += expenses[i].amount;
    }

    return total;
}

float memberExpensePaid(int id)
{
    int i;
    float total = 0;

    for(i = 0; i < expenseCount; i++)
    {
        if(expenses[i].payerId == id)
        {
            total += expenses[i].amount;
        }
    }

    return total;
}

float memberPayments(int id)
{
    int i;
    float total = 0;

    for(i = 0; i < paymentCount; i++)
    {
        if(payments[i].memberId == id)
        {
            total += payments[i].amount;
        }
    }

    return total;
}

void saveAll(void)
{
    FILE *f;
    int i;

    f = fopen("members.txt", "w");

    if(f != NULL)
    {
        for(i = 0; i < memberCount; i++)
        {
            fprintf(f, "%d\t%s\n",
                    members[i].id,
                    members[i].name);
        }

        fclose(f);
    }

    f = fopen("expenses.txt", "w");

    if(f != NULL)
    {
        for(i = 0; i < expenseCount; i++)
        {
            fprintf(f, "%d\t%s\t%s\t%s\t%.2f\t%d\n",
                    expenses[i].id,
                    expenses[i].date,
                    expenses[i].description,
                    expenses[i].category,
                    expenses[i].amount,
                    expenses[i].payerId);
        }

        fclose(f);
    }

    f = fopen("payments.txt", "w");

    if(f != NULL)
    {
        for(i = 0; i < paymentCount; i++)
        {
            fprintf(f, "%d\t%d\t%.2f\t%s\n",
                    payments[i].id,
                    payments[i].memberId,
                    payments[i].amount,
                    payments[i].date);
        }

        fclose(f);
    }
}


void loadAll(void)
{
    FILE *f;

    memberCount = 0;
    expenseCount = 0;
    paymentCount = 0;

    f = fopen("members.txt", "r");

    if(f != NULL)
    {
        while(memberCount < MAX &&
              fscanf(f, "%d\t%49[^\n]\n",
                     &members[memberCount].id,
                     members[memberCount].name) == 2)
        {
            memberCount++;
        }

        fclose(f);
    }

    f = fopen("expenses.txt", "r");

    if(f != NULL)
    {
        while(expenseCount < MAX &&
              fscanf(f, "%d\t%11s\t%59[^\t]\t%24[^\t]\t%f\t%d\n",
                     &expenses[expenseCount].id,
                     expenses[expenseCount].date,
                     expenses[expenseCount].description,
                     expenses[expenseCount].category,
                     &expenses[expenseCount].amount,
                     &expenses[expenseCount].payerId) == 6)
        {
            expenseCount++;
        }

        fclose(f);
    }

    f = fopen("payments.txt", "r");

    if(f != NULL)
    {
        while(paymentCount < MAX &&
              fscanf(f, "%d\t%d\t%f\t%11s\n",
                     &payments[paymentCount].id,
                     &payments[paymentCount].memberId,
                     &payments[paymentCount].amount,
                     payments[paymentCount].date) == 4)
        {
            paymentCount++;
        }

        fclose(f);
    }
}


void memberRegistration(void)
{
    int id;

    if(memberCount >= MAX)
    {
        printf("Member list is full.\n");
        return;
    }

    printf("Enter Member ID: ");
    scanf("%d", &id);

    if(memberExists(id))
    {
        printf("This ID already exists.\n");
        return;
    }

    members[memberCount].id = id;

    printf("Enter Member Name: ");
    scanf(" %49[^\n]", members[memberCount].name);

    memberCount++;

    saveAll();

    printf("Member registered successfully!\n");
}

void viewMembers(void)
{
    int i;

    if(memberCount == 0)
    {
        printf("No members found.\n");
        return;
    }

    printf("\n------ Member List ------\n");

    for(i = 0; i < memberCount; i++)
    {
        printf("ID: %d | Name: %s\n",
               members[i].id,
               members[i].name);
    }
}

void deleteMember(void)
{
    int id, i, j, confirm;

    printf("Enter Member ID to delete: ");
    scanf("%d", &id);

    for(i = 0; i < memberCount; i++)
    {
        if(members[i].id == id)
        {
            printf("\nMember Found!\n");
            printf("Member ID: %d\n", members[i].id);
            printf("Member Name: %s\n", members[i].name);

            /* Check Expense Records */

            for(j = 0; j < expenseCount; j++)
            {
                if(expenses[j].payerId == id)
                {
                    printf("Cannot delete: this member has expense records.\n");
                    return;
                }
            }

            for(j = 0; j < paymentCount; j++)
            {
                if(payments[j].memberId == id)
                {
                    printf("Cannot delete: this member has payment records.\n");
                    return;
                }
            }

            printf("\nAre you sure you want to delete this member?\n");
            printf("1. Yes\n");
            printf("2. No\n");
            printf("Enter Your Choice: ");
            scanf("%d", &confirm);

            if(confirm == 1)
            {
                for(j = i; j < memberCount - 1; j++)
                {
                    members[j] = members[j + 1];
                }

                memberCount--;

                saveAll();

                printf("Member deleted successfully!\n");
            }
            else
            {
                printf("Member deletion cancelled.\n");
            }

            return;
        }
    }

    printf("Member ID not found.\n");
}

void addExpense(void)
{
    int payer;

    if(expenseCount >= MAX)
    {
        printf("Expense list is full.\n");
        return;
    }

    printf("Enter Date (YYYY-MM): ");
    scanf("%11s", expenses[expenseCount].date);

    printf("Description: ");
    scanf(" %59[^\n]", expenses[expenseCount].description);

    printf("Category (Food/Electricity/Internet/Cleaning/Others): ");
    scanf(" %24[^\n]", expenses[expenseCount].category);

    printf("Amount: ");
    scanf("%f", &expenses[expenseCount].amount);

    printf("Paid by Member ID: ");
    scanf("%d", &payer);

    if(!memberExists(payer))
    {
        printf("Member ID does not exist.\n");
        return;
    }

    if(expenses[expenseCount].amount <= 0)
    {
        printf("Invalid amount.\n");
        return;
    }

    expenses[expenseCount].payerId = payer;
    expenses[expenseCount].id = expenseCount + 1;

    expenseCount++;

    saveAll();

    printf("Expense added successfully!\n");
}

void viewExpenses(void)
{
    int i;

    if(expenseCount == 0)
    {
        printf("No expenses recorded.\n");
        return;
    }

    printf("\n------ Expense Records ------\n");

    for(i = 0; i < expenseCount; i++)
    {
        printf("\nExpense ID: %d\n", expenses[i].id);
        printf("Date: %s\n", expenses[i].date);
        printf("Description: %s\n", expenses[i].description);
        printf("Category: %s\n", expenses[i].category);
        printf("Amount: %.2f\n", expenses[i].amount);
        printf("Paid By: %s\n", memberName(expenses[i].payerId));
    }

    printf("\nTotal Expenses: %.2f\n", totalExpenses());
}

void calculateSharedExpenses(void)
{
    if(memberCount == 0)
    {
        printf("Register members first.\n");
        return;
    }

    printf("\nTotal Expense: %.2f\n", totalExpenses());

    printf("Each Member Share: %.2f\n",
           totalExpenses() / memberCount);
}

void viewIndividualBalance(void)
{
    int id;

    float share;
    float paid;
    float payment;

    if(memberCount == 0)
    {
        printf("No members registered.\n");
        return;
    }

    printf("Enter Member ID: ");
    scanf("%d", &id);

    if(!memberExists(id))
    {
        printf("Member not found.\n");
        return;
    }

    share = totalExpenses() / memberCount;
    paid = memberExpensePaid(id);
    payment = memberPayments(id);

    printf("\nMember: %s\n", memberName(id));
    printf("Expense Paid: %.2f\n", paid);
    printf("Shared Amount: %.2f\n", share);
    printf("Payments Recorded: %.2f\n", payment);

    printf("Net Balance: %.2f\n",
           paid - share + payment);

    printf("Positive balance = Credit\n");
    printf("Negative balance = Owes money\n");
}

void recordPayment(void)
{
    int id;

    if(paymentCount >= MAX)
    {
        printf("Payment list is full.\n");
        return;
    }

    printf("Enter Member ID: ");
    scanf("%d", &id);

    if(!memberExists(id))
    {
        printf("Member not found.\n");
        return;
    }

    printf("Enter Date (YYYY-MM): ");
    scanf("%11s", payments[paymentCount].date);

    printf("Enter Payment Amount: ");
    scanf("%f", &payments[paymentCount].amount);

    if(payments[paymentCount].amount <= 0)
    {
        printf("Invalid payment amount.\n");
        return;
    }

    payments[paymentCount].id = paymentCount + 1;
    payments[paymentCount].memberId = id;

    paymentCount++;

    saveAll();

    printf("Payment recorded successfully!\n");
}

void viewPaymentHistory(void)
{
    int i;

    if(paymentCount == 0)
    {
        printf("No payments found.\n");
        return;
    }

    printf("\n------ Payment History ------\n");

    for(i = 0; i < paymentCount; i++)
    {
        printf("Payment ID: %d\n", payments[i].id);
        printf("Member: %s\n", memberName(payments[i].memberId));
        printf("Date: %s\n", payments[i].date);
        printf("Amount: %.2f\n\n", payments[i].amount);
    }
}


void mainMenu(void)
{
    int choice;
    int option;

    do
    {
        printf("\n============================================================================================================================================================\n");
        printf(" HOSTEL EXPENSE MANAGEMENT SYSTEM\n");
        printf("============================================================================================================================================================\n");

        printf("1.  Member Registration\n");
        printf("2.  View All Members\n");
        printf("3.  Add New Expense\n");
        printf("4.  View Expense Records\n");
        printf("5.  Calculate Shared Expenses\n");
        printf("6.  View Individual Balance\n");
        printf("7.  Record Payment\n");
        printf("8.  View Payment History\n");

        printf("9. Delete Member Registration\n");
        printf("10. Exit Application\n");

        printf("============================================================================================================================================================\n");

        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                memberRegistration();
                break;

            case 2:
                viewMembers();
                break;

            case 3:
                addExpense();
                break;

            case 4:
                viewExpenses();
                break;

            case 5:
                calculateSharedExpenses();
                break;

            case 6:
                viewIndividualBalance();
                break;

            case 7:
                recordPayment();
                break;

            case 8:
                viewPaymentHistory();
                break;

            case 9:
                deleteMember();
                break;

            case 10:
                saveAll();
                printf("\nAll data saved successfully.\n");
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
                break;
        }

        if(choice != 23)
        {
            printf("\n1. Back to Main Menu\n");
            printf("2. Exit Application\n");
            printf("Enter Your Choice: ");
            scanf("%d", &option);

            if(option == 2)
            {
                saveAll();

                printf("\nAll data saved successfully.\n");
                printf("Thank you for using the system!\n");

                return;
            }

            system("cls");
        }

    }
    while(choice != 23);
}


int main(void)
{
    char username[30];
    char password[30];

    printf("============================================================================================================================================================\n\n");

    printf("                                   H O S T E L   S H A R E D   E X P E N S E   &   B I L L   S P L I T T E R\n\n");

    printf("============================================================================================================================================================\n\n");

    printCenter("                               Department of Computer Science & Engineering");
    printCenter("                                            Course Code: CSE1290");
    printCenter("                                       Northern University Bangladesh");

    printf("\n");

    printCenter("                                                 Submitted To:");
    printCenter("                                            Zarin Tasnim Rothy (ZTR)");
    printCenter("                                                  Lecturer");
    printCenter("                                             Department of CSE");


    printf("\n");

     printf("\n");
    printCenter("                                    1. Saifuddin Sarker   ID: 41250102708");
    printCenter("                                    2. Safaty Jannat      ID: 41250202861");
    printCenter("                                    3. Md Eftekhar Ariq   ID: 41230100996");

    printf("\n");

    printf("\n============================================================================================================================================================\n\n");

    printf("                                                                   Username: ");
    scanf("%29s", username);

    printf("                                                                   Password: ");
    scanf("%29s", password);

    if(strcmp(username, "Saifuddin") == 0 &&
       strcmp(password, "75742") == 0)
    {
        system("cls");

        loadAll();

        mainMenu();
    }
    else
    {
        printf("\nWrong Username or Password!\n");
    }

    return 0;
}
