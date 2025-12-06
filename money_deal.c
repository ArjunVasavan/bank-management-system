#include "bank.h"
#include <stdio.h>
#include <string.h>

status transfer(Bank_Customer *customer_database, long user)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║           🔄  MONEY TRANSFER  🔄               ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n");

    printf("📱 Enter the recipient's phone number: ");
    char number[11];
    getchar();
    scanf("%s", number);
    
    int recipient = search_customer_phone(customer_database, number);
    if (recipient == -1)
    {
        printf("\n❌ No customer found with this phone number\n");
        return failure;
    }

    printf("🔢 Enter the recipient's account number: ");
    char account[11];
    getchar();
    scanf("%s", account);
    
    if(recipient != search_customer_account(customer_database, account))
    {
        printf("\n❌ Phone number and account number don't match\n");
        return failure;
    }

    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                   👤  RECIPIENT DETAILS  👤                            ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 👤 Name           : %-50s ║\n", customer_database->customers[recipient].name);
    printf("║ 🔢 Account Number : %-50s   ║\n", customer_database->customers[recipient].account_no);
    printf("║ 📱 Phone Number   : %-50s ║\n", customer_database->customers[recipient].phone_no);
    printf("║ 📧 Email          : %-50s   ║\n", customer_database->customers[recipient].email);
    printf("╚════════════════════════════════════════════════════════════════════════╝\n");
    printf("\n");

    char confirmation;
error_confo:
    printf("✔️  Confirm this recipient (y/n): ");
    getchar();
    scanf("%c", &confirmation);
    
    if(confirmation == 'n')
    {
        printf("\n🚫 Transfer cancelled\n");
        return failure;
    }
    else if(confirmation != 'y')
    {
        printf("❌ Please enter 'y' or 'n' only\n");
        goto error_confo;
    }

    int amount;
    printf("\n💵 Enter the amount to transfer: ₹");
    scanf("%d", &amount);

    if(amount <= 0)
    {
        printf("\n❌ Amount must be greater than zero\n");
        return failure;
    }

    printf("🔐 Enter your PIN to confirm: ");
    char pin[10];
    getchar();
    scanf("%s", pin);
    
    if(strcmp(pin, customer_database->customers[user].pin) != 0)
    {
        printf("\n❌ Incorrect PIN\n");
        return failure;
    }

    long int users_balance = customer_database->customers[user].balance;
    if (users_balance < amount)
    {
        printf("\n❌ Insufficient balance\n");
        printf("💰 Your balance: ₹%ld\n", users_balance);
        printf("💸 Requested: ₹%d\n", amount);
        return failure;
    }

    customer_database->customers[user].balance -= amount;
    customer_database->customers[recipient].balance += amount;
    
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║         ✅  TRANSFER SUCCESSFUL  ✅            ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║ 💸 Amount Transferred : ₹%-19d ║\n", amount);
    printf("║ 👤 To                 : %-19s ║\n", customer_database->customers[recipient].name);
    printf("║ 💰 New Balance        : ₹%-19ld ║\n", customer_database->customers[user].balance);
    printf("╚════════════════════════════════════════════════╝\n");
     
    return success;
}

status withdraw(Bank_Customer* customer_database, int user)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║           💸  WITHDRAW MONEY  💸               ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n");

    printf("💰 Current Balance: ₹%ld\n\n", customer_database->customers[user].balance);

    int amount;
    printf("💵 Enter the amount to withdraw: ₹");
    scanf("%d", &amount);

    if(amount <= 0)
    {
        printf("\n❌ Amount must be greater than zero\n");
        return failure;
    }

    long int users_balance = customer_database->customers[user].balance;
    if (users_balance < amount)
    {
        printf("\n❌ Insufficient balance\n");
        printf("💰 Your balance: ₹%ld\n", users_balance);
        printf("💸 Requested: ₹%d\n", amount);
        return failure;
    }

    customer_database->customers[user].balance -= amount;
    
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║        ✅  WITHDRAWAL SUCCESSFUL  ✅           ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║ 💸 Amount Withdrawn : ₹%-21d ║\n", amount);
    printf("║ 💰 New Balance      : ₹%-21ld ║\n", customer_database->customers[user].balance);
    printf("╚════════════════════════════════════════════════╝\n");

    return success;
}

status deposit(Bank_Customer* customer_database, int user)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║            💰  DEPOSIT MONEY  💰               ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n");

    printf("💰 Current Balance: ₹%ld\n\n", customer_database->customers[user].balance);

    int amount;
    printf("💵 Enter the amount to deposit: ₹");
    scanf("%d", &amount);

    if(amount <= 0)
    {
        printf("\n❌ Amount must be greater than zero\n");
        return failure;
    }

    customer_database->customers[user].balance += amount;
    
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║         ✅  DEPOSIT SUCCESSFUL  ✅             ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║ 💸 Amount Deposited : ₹%-21d ║\n", amount);
    printf("║ 💰 New Balance      : ₹%-21ld ║\n", customer_database->customers[user].balance);
    printf("╚════════════════════════════════════════════════╝\n");

    return success;
}

void balance(Bank_Customer* customer_database, int user)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║           📊  ACCOUNT BALANCE  📊              ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║                                                ║\n");
    printf("║        💰  ₹%-34ld   ║\n", customer_database->customers[user].balance);
    printf("║                                                ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
}
