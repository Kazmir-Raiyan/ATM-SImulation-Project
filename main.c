#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<time.h>
#include<ctype.h>
#define total 39

int more(int index);
int mobileoperator(int index, int three, char name[50]);
int rechargeop(int index);
int billpayment(int index);

typedef struct
{
  long long id;
  char name[50];
  long pin;
  long balance;
}data;

char option[9][50] =
{
    "Account Information",
    "Withdraw",
    "Deposit",
    "Transfer",
    "Mini Statement",
    "Change Pin",
    "More",
    "Log Out",
    "Quit"
};
char recharge[7][50] =
{
    "Airtel",
    "Banglalink",
    "Grameenphone",
    "Robi",
    "Teletalk",
    "Skitto",
    "Ryze"
};

data accounts[total];

void load()
{
    FILE *fp = fopen("info.txt", "r");

    if(!fp)
    {
        printf("Error loading data.\n");
        exit(1);
    }

    for(int i = 0; i < total; i++)
    {
        fscanf(fp, "%lld\t%[^\t]\t%ld\t%ld", &accounts[i].id, accounts[i].name, &accounts[i].pin, &accounts[i].balance);
    }
    fclose(fp);
}
void save()
{
    FILE *fp = fopen("info.txt", "w");
    if(!fp)
    {
        printf("Error saving data.\n");
        exit(1);
    }

    for(int i = 0; i < total; i++)
    {
        fprintf(fp, "%lld\t%s\t%ld\t%ld\n", accounts[i].id, accounts[i].name, accounts[i].pin, accounts[i].balance);
    }
    fclose(fp);
}
long long checknum(char prompt[])
{
     int success = 0;
     long long value;
     char term;
     char buffer[100];

     while (1)
        {
            printf("%s", prompt);

            if(fgets(buffer, sizeof(buffer), stdin) == NULL)
            {
                printf("Invalid input. Please try again\n");
                continue;
            }
            if(buffer[0] == '\n')
            {
                printf("Invalid input. Please try again\n");
                continue;
            }
            success = sscanf(buffer, "%lld%c", &value, &term);

            if ( success != 2 || success == 0 || term != '\n')
            {
                printf("Invalid input. Please try again.\n");
                success = 0;
                continue;
            }
            return value;
        }

}
void atmheader()
{
    printf("====================================\n");
    printf("           CSE115 ATM                 \n");
    printf("====================================\n\n");
}
int exitop()
{
    int nav;
    while(1)
    {
        nav = checknum("\nPress 1 to go back or 0 to quit: ");
        if(nav == 1 || nav ==0)
        {
            return nav;
            break;
        }
        else
        {
            printf("\nInvalid input. Try Again.");
            continue;
        }
    }
}
void login(long long *id, long *pin, int *index, int *success)
{
    long long enteredid;
    long enteredpin;
    int foundindex = -1;

    while (1)
    {
        enteredid = checknum("Enter your Account no.: ");

        for (int i = 0; i < total; i++)
        {
            if (accounts[i].id == enteredid)
            {
                foundindex = i;
                break;
            }
        }

        if (foundindex == -1)
        {
            printf("Invalid ID. Try again.\n");
            continue;
        }
        break;
    }

    int attempts = 3;

    while (attempts > 0)
    {
        enteredpin = checknum("Enter your 4-digit pin: ");

        if (accounts[foundindex].pin == enteredpin)
        {
            printf("\nWelcome! %s!", accounts[foundindex].name);
            *success = 1;
            *id = enteredid;
            *pin = enteredpin;
            *index = foundindex;
            return;
        }
        else
        {
            attempts--;
            if (attempts == 0)
            {
                printf("\nToo many unsuccessful attempts. Try again later.\n");
                exit(1);
            }
            printf("Incorrect Pin. You have %d attempts remaining.\n", attempts);
        }
    }
}
void transact(int index, int amount, char mode)
{
    FILE *fp = fopen("transactions.txt", "a");
    if(!fp)
    {
        printf("No transactions found.\n");
        return;
    }

    time_t t = time(NULL);
    struct tm time = *localtime(&t);

    char action[100];
    char sign;

    switch(mode)
    {
        case 'w':
            strcpy(action, "Withdraw");
            sign = '-';
            break;
        case 'd':
            strcpy(action, "Deposit");
            sign = '+';
            break;
        case 'i':
            strcpy(action, "Inflow");
            sign = '+';
            break;
        case 'o':
            strcpy(action, "Outflow");
            sign = '-';
            break;
        case 'b':
            strcpy(action, "Cashback");
            sign = '+';
            break;
        case 'B':
            strcpy(action, "Bonus");
            sign = '+';
            break;
        case 'r':
            strcpy(action, "Recharge");
            sign = '-';
            break;
        case 'p':
            strcpy(action, "Payment");
            sign = '-';
            break;
    }
    fprintf(fp, "%lld\t%02d:%02d\t%s\t%d%c\n", accounts[index].id, time.tm_hour, time.tm_min, action, amount, sign);
    fclose(fp);
}
void offers(int op)
{
    switch(op)
    {
        case 1:
            printf("\nDeposit 4000+ for a 20 taka bonus!");
            break;
        case 2:
            printf("\nWithdraw 2000+ and get 20 taka cashback!");
            break;
        case 3:
            printf("\nTransfer 5000+ and get 50 taka cashback!");
    }
}
int options()
{
    for(int i = 0; i < 9; i++)
    {
        printf("\n%d. %s", i+1, option[i]);
    }

    int op = checknum("\nEnter your selection: ");

    if(op >= 1 && op <= 9)
        return op;

    else
    {
        printf("Invalid input. Please try again.");
        return options();
    }
}
int accinfo(int index)
{
    int nav;
    printf("\nAccount number: %lld\nAccount Name: %s\nAvailable Balance: %ld Tk", accounts[index].id, accounts[index].name, accounts[index].balance);
    nav = exitop();
    return nav;
}
int deposit(int index)
{
    int nav;
    long input;
    printf("\nAvailable Balance: %ld\n", accounts[index].balance);
    while(1)
    {
        input = checknum("\nEnter the amount to Deposit (0 to cancel): ");
        if(input < 0)
        {
            printf("\nInvalid Deposit. Try again");
            continue;
        }
        else if(input == 0)
        {
            printf("Process Terminated\n");
            return 0;
            break;
        }
        else
        {
            accounts[index].balance += input;
            transact(index, input, 'd');
            printf("\nSuccess! Your account has been credited by %ld Tk", input);
            if(input >= 4000)
            {
                accounts[index].balance += 20;
                transact(index, 20, 'B');
                printf("\nYou got 20 taka bonus!");
            }
            save();
            nav = exitop();
            break;
        }
    }
    return nav;
}
int withdraw(int index)
{
    int nav;
    long input;
    printf("\nAvailable Balance: %ld\n", accounts[index].balance);
    while(1)
    {
        input = checknum("\nEnter the amount to Withdraw (0 to cancel): ");
        if(input > accounts[index].balance)
        {
            printf("\nInsufficient Balance. Try again");
            continue;
        }
        else if(input == 0)
        {
            printf("Process Terminated\n");
            return 0;
            break;
        }
        else
        {
            accounts[index].balance -= input;
            transact(index, input, 'w');
            printf("\nSuccess! Your account has been debited by %ld Tk", input);
            if(input >= 2000)
            {
                accounts[index].balance += 20;
                transact(index, 20, 'b');
                printf("\nYou got 20 taka cashback!");
            }
            save();
            nav = exitop();
            break;
        }
    }
    return nav;
}
int transfer(int index)
{
    char confirm[50];
    int nav, amount, index2 = -1;
    long long check;
    while(1)
    {
        check = checknum("\nEnter the recipient Account no. (0 to cancel): ");
        if(check == 0)
        {
            printf("Process Terminated.\n");
            return 0;
            break;
        }
        for(int i = 0; i < total; i++)
        {
            if(check == accounts[i].id)
            {
                index2 = i;
                break;
            }
        }
        if(index2 == -1)
        {
            printf("Invalid ID. Try again.\n");
            continue;
        }
        if(accounts[index2].id == accounts[index].id)
        {
            printf("\nYou cannot enter your own Id. Try again.");
            continue;
        }
        while(1)
        {
            amount = checknum("Enter amount (0 to cancel): ");
            if(amount == 0)
            {
                printf("Process Terminated.\n");
                return 0;
                break;
            }
            if(amount > accounts[index].balance)
            {
                printf("\nInsufficient balance. Try again.\n");
                continue;
            }
            printf("Are you sure you want to transfer %d to %s? (y/n) : ", amount, accounts[index2].name);
            gets(confirm);
            if(strcmp(confirm, "y") == 0)
            {
                accounts[index].balance -= amount;
                accounts[index2].balance += amount;
                transact(index, amount, 'o');
                transact(index2, amount, 'i');
                printf("Fund transfer successful!");
                if(amount > 5000)
                {
                    accounts[index].balance += 50;
                    transact(index, 50, 'B');
                    printf("\nYou got 50 taka cashback!");
                }
                save();
                nav = exitop();
                break;
            }
            else if(strcmp(confirm, "n") == 0)
            {
                printf("Transfer terminated.");
                nav = exitop();
                break;
            }
            else
            {
                printf("Invalid Input, Try again.");
                continue;
            }
        }
        return nav;
        break;
    }
}
int statement(int index)
{
    int nav, count = 0;
    FILE *fp = fopen("transactions.txt", "r");
    if(!fp)
    {
        printf("error");
    }
    char line[100];
    printf("\nMINI-STATEMENT\tID: %lld\n", accounts[index].id);
    printf("\nTime\tType\t      Amount");
    printf("\n----------------------------\n");

    long long id;
    char time[6], type[20];
    char sign;
    int amount;

    while (fscanf(fp, "%lld\t%5s\t%19[^\t]\t%d%c", &id, time, type, &amount, &sign) == 5)
    {
        if (id == accounts[index].id)
        {
            printf("%-5s  %-15s  %5d%c\n", time, type, amount, sign);
            count++;
        }
    }
    if(count == 0)
    {
        printf("\nNo recent transactions.\n");
    }
    printf("----------------------------");
    printf("\nAvailable Balance:\tTk.%ld", accounts[index].balance);
    printf("\nThank You!\n");
    nav = exitop();
    return nav;
}
int changepin(int index)
{
    int newpin, nav, pin;
    char verify[50];
    while(1)
    {
        pin = checknum("\nEnter current PIN (0 to cancel): ");
        if(pin == accounts[index].pin)
        {
            while(1)
            {
                newpin = checknum("Enter new PIN (0 to cancel): ");
                if(newpin <= 9999 && newpin >= 0001)
                {
                    printf("Are you sure you want %d to be your new PIN? (y/n): ", newpin);
                    gets(verify);
                    if(strcmp(verify, "y") == 0)
                    {
                        accounts[index].pin = newpin;
                        save();
                        printf("PIN reset successful!");
                        nav = exitop();
                        break;
                    }
                    else if(strcmp(verify, "n") == 0)
                    {
                        continue;
                    }
                    else
                    {
                        printf("Invalid Input, Try again.");
                        continue;
                    }
                }
                else if(newpin == 0)
                {
                    printf("Process Terminated.\n");
                    return 0;
                }
                else
                {
                    printf("Please enter a 4-Digit PIN.\n");
                    continue;
                }
            }
            return nav;
        }
        else if(pin == 0)
        {
            printf("Process Terminated.\n");
            return 0;
        }
        else
        {
            printf("Incorrect PIN. Try again\n");
            continue;
        }
    }
}
int more(int index)
{
    int nav;
    char offers[3][100] = {"- 4000+ taka deposit: 20 taka bonus.\n",
                        "- 2000+ taka withdrawal: 20 taka cashback.\n",
                        "- 5000+ taka transfer: 50 taka cashback.\n"};

    char bill[3][50] = {"1. Palli Bidyut",
                        "2. DESCO",
                        "3. NESCO"};

    int op = checknum("\n1. Electric Bill Payment\n2. Mobile Recharge\n3. Offers\n4. Main Menu\n5. Quit\nEnter your selection: ");

    switch(op)
    {
        case 1:
            nav = billpayment(index);
            break;
        case 2:
            nav = rechargeop(index);
            break;
        case 3:
            printf("\nCurrent Offers:\n");
            printf("\n-> 4000+ taka deposit: 20 taka bonus.\n" );
            printf("-> 2000+ taka withdrawal: 20 taka cashback.\n");
            printf("-> 5000+ taka transfer: 50 taka cashback.\n");
            printf("1. Go back\n2. Main Menu\n3. Quit");
            while(1)
            {
                nav = checknum("\nEnter your selection: ");
                if(nav == 1)
                    return more(index);
                if(nav == 2)
                    return 1;
                if(nav == 3)
                    return 0;
                else
                {
                    printf("\nInvalid Input. Try again.\n");
                    continue;
                }
            }
            break;
        case 4:
            return 1;
        case 5:
            return 0;
    }
    return nav;
}
int billpayment(int index)
{
    int nav, choice;
    long amount;

    printf("\nSelect Electric Bill Provider:\n");
    printf("1. NESCO\n2. DESCO\n3. Main Menu\n4. Quit\n");

    while(1)
    {
        choice = checknum("Enter your selection: ");

        if(choice == 1 || choice == 2)
        {
            amount = checknum("Enter the bill amount (0 to cancel): ");
            if(amount == 0)
            {
                printf("Process Terminated.\n");
                return 0;
            }
            if(amount > accounts[index].balance)
            {
                printf("Insufficient balance. Try again.\n");
                continue;
            }

            accounts[index].balance -= amount;
            char provider[10];
            strcpy(provider, choice == 1 ? "NESCO" : "DESCO");

            transact(index, amount, 'p');

            save();
            printf("Bill payment successful for %s!\n", provider);

            while(1)
            {
                nav = checknum("\nPress 1 for Main Menu or 0 to Quit: ");
                if(nav == 1 || nav == 0)
                    return nav;
                else
                    printf("Invalid input. Try again.\n");
            }
        }
        else if(choice == 3)
        {
            return 1;
        }
        else if(choice == 4)
        {
            return 0;
        }
        else
        {
            printf("Invalid input. Try again.\n");
            continue;
        }
    }
}
int mobileoperator(int index, int three, char name[50])
{
    long long number;
    int nav, prefix;
    while(1)
    {
        number = checknum("\nEnter your number: ");
        prefix = number / 100000000;

        if(prefix == three)
        {
            int amount;

            while (1)
            {
                amount = checknum("Enter amount (0 to cancel): ");
                if(amount < 0)
                {
                    printf("Invalid input. Try again.\n");
                    continue;
                }
                if(amount > accounts[index].balance)
                {
                    printf("Insufficient Balance. Try again.\n");
                    continue;
                }
                else
                {
                    accounts[index].balance -= amount;
                    transact(index, amount, 'r');
                    save();
                    printf("Recharge Successful!");
                    nav = exitop();
                    return nav;
                }
            }
        }
        else if(0 > number)
        {
            printf("Invalid Input. Try again.\n");
            continue;
        }
        else
        {
            printf("Please type in a valid %s number.\n", name);
        }
    }
}
int rechargeop(int index)
{
    int select, nav;
    long long number;

    printf("\nSelect your operator:");
    printf("\n1. %s\n2. %s\n3. %s\n4. %s\n5. %s\n6. %s\n7. %s\n8. Go Back\n9. Quit", recharge[0], recharge[1], recharge[2], recharge[3], recharge[4], recharge[5], recharge[6]);

    while (1)
    {
        select = checknum("\nEnter your selection (0 to cancel): ");

        if(select >= 1 && 9 >= select)
        {
            switch (select)
            {
                case 1:
                    nav = mobileoperator(index, 16, recharge[0]);
                    break;
                case 2:
                    nav = mobileoperator(index, 19, recharge[1]);
                    break;
                case 3:
                    nav = mobileoperator(index, 17, recharge[2]);
                    break;
                case 4:
                    nav = mobileoperator(index, 18, recharge[3]);
                    break;
                case 5:
                    nav = mobileoperator(index, 15, recharge[4]);
                    break;
                case 6:
                    nav = mobileoperator(index, 13, recharge[5]);
                    break;
                case 7:
                    nav = mobileoperator(index, 14, recharge[6]);
                    break;
                case 8:
                    more(index);
                    break;
                case 9:
                    nav = 0;
                    break;
            }
            return nav;
        }
    }
}
int logout()
{
    char confirm[50];
    while(1)
    {
        printf("\nAre you sure you want to log out? (y/n): ");
        gets(confirm);
        if(strcmp(confirm, "y") == 0)
        {
            printf("\nLogging out...\n");
            return -1;
            break;
        }
        else if(strcmp(confirm, "n") == 0)
        {
            printf("\nProcess Terminated.");
            return 1;
            break;
        }
        else
        {
            printf("Invalid input. Try again.");
            continue;
        }
    }
}

int main()
{
    srand(time(0));
    load();
    atmheader();

    long long id;
    long pin;
    int index, navigate, success;

    while(1)
    {
        login(&id, &pin, &index, &success);

        while(success > 0)
        {
            int offerindex = (rand() % 3) + 1;
            int op = options();

            switch(op)
            {
                case 1:
                    navigate = accinfo(index);
                    break;
                case 2:
                    navigate = withdraw(index);
                    break;
                case 3:
                    navigate = deposit(index);
                    break;
                case 4:
                    navigate = transfer(index);
                    break;
                case 5:
                    navigate = statement(index);
                    break;
                case 6:
                    navigate = changepin(index);
                    break;
                case 7:
                    navigate = more(index);
                    break;
                case 8:
                    navigate = logout();
                    break;
                case 9:
                    navigate = 0;
                    break;
            }

            if(navigate == 0)
            {
                printf("\nHave a nice day!");
                exit(1);
            }
            if(navigate == -1)
                break;
            offers(offerindex);
        }
    }
}
