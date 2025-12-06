#include "bank.h"
#include <stdio.h>
#include <string.h>

void change_pin(Bank_Customer* customer_database, long int user)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║              🔐  CHANGE PIN  🔐                ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n");

error_oldpin:
    printf("🔑 Enter the old pin: ");
    char oldpin[10];
    scanf("%s", oldpin);
    
    if(validate_Pin_or_Password(oldpin, customer_database, 'C') == failure)
    {
        printf("❌ Error! Enter valid pin\n");
        goto error_oldpin;
    }
    
    if(strcmp(oldpin, customer_database->customers[user].pin) != 0)
    {
        printf("❌ Error! Old password didn't match\n");
        goto error_oldpin;
    }

    printf("🆕 Enter the new pin: ");
    char newpin[10];
    scanf("%s", newpin);
    
error_newpin:
    if(validate_Pin_or_Password(newpin, customer_database, 'C') == failure)
    {
        printf("❌ Error! Enter valid pin\n");
        goto error_newpin;
    }

    char conform_pin[10];
    printf("✔️  Confirmation: Enter the pin once more: ");
    scanf("%s", conform_pin);

    if(strcmp(newpin, conform_pin) != 0)
    {
        printf("❌ Error! Both pins don't match\n");
        goto error_newpin;
    }

    strcpy(customer_database->customers[user].pin, newpin);
    printf("\n✅ New pin created successfully!\n");
}

void create_account(Bank_Customer* customer_database)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║          ✨  CREATE NEW ACCOUNT  ✨            ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n");

    Customer* temporary = (Customer*)malloc(sizeof(Customer));

    // Creating new account number
    int temporary_account = atoi(customer_database->customers[customer_database->customer_capacity-1].account_no);
    temporary_account += 1;

    char string_conversion[20];
    sprintf(string_conversion, "%d", temporary_account);
    
    stpcpy(temporary->account_no, string_conversion);

error_name:
    printf("👤 Enter the name: ");
    getchar();
    scanf("%[^\n]", temporary->name);

    if(validateName(temporary->name, customer_database, 'C') == failure)
    {
        printf("❌ Error! Invalid name. Try once more\n");
        getchar();
        goto error_name;
    }
    getchar();

error_phone:
    printf("📱 Enter the phone number: ");
    scanf("%s", temporary->phone_no);

    if(validatePhone(temporary->phone_no, customer_database, 'C') == failure)
    {
        printf("❌ Error! Invalid phone number. Try once more\n");
        getchar();
        goto error_phone;
    }
    getchar();

error_email:
    printf("📧 Enter the email: ");
    scanf("%s", temporary->email);

    if(validateEmail(temporary->email, customer_database, 'C') == failure)
    {
        printf("❌ Error! Invalid email. Try once more\n");
        getchar();
        goto error_email;
    }
    getchar();

error_pin:
    printf("🔐 Enter the pin: ");
    scanf("%s", temporary->pin);

    if(validate_Pin_or_Password(temporary->pin, customer_database, 'C') == failure)
    {
        printf("❌ Error! Invalid pin. Try once more\n");
        getchar();
        goto error_pin;
    }
    getchar();

    printf("✔️  Enter the pin once more: ");
    char temp_pin[10];
    scanf("%s", temp_pin);
    
    if(strcmp(temporary->pin, temp_pin) != 0)
    {
        printf("❌ Error! Pins don't match!\n");
        goto error_pin;
    }

    temporary->balance = 0;

    char choice;

    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║           📋  ACCOUNT DETAILS  📋              ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║ 🔢 Account Number : %-25s  ║\n", temporary->account_no);
    printf("║ 👤 Name           : %-25s  ║\n", temporary->name);
    printf("║ 📱 Phone          : %-25s  ║\n", temporary->phone_no);
    printf("║ 📧 Email          : %-25s  ║\n", temporary->email);
    printf("║ 🔐 PIN            : %-25s  ║\n", temporary->pin);
    printf("║ 💰 Balance        : ₹%-24ld  ║\n", temporary->balance);
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n");

error_choice:
    printf("✨ Create new account? (y/n): ");
    getchar();
    scanf("%c", &choice);

    if(!(choice == 'y' || choice == 'n'))
    {
        printf("❌ Invalid choice\n");
        goto error_choice;
    }

    if(choice == 'n')
    {
        free(temporary);
        printf("⚠️  Account creation cancelled\n");
        return;
    }

    if(add_customer(customer_database, customer_database->customer_capacity) == failure)
    {
        printf("❌ Error at add_customer function\n");
        return;
    }

    strcpy(customer_database->customers[customer_database->customer_capacity].name, temporary->name);
    strcpy(customer_database->customers[customer_database->customer_capacity].pin, temporary->pin);
    strcpy(customer_database->customers[customer_database->customer_capacity].email, temporary->email);
    strcpy(customer_database->customers[customer_database->customer_capacity].account_no, temporary->account_no);
    strcpy(customer_database->customers[customer_database->customer_capacity].phone_no, temporary->phone_no);
    customer_database->customers[customer_database->customer_capacity].balance = temporary->balance;
    customer_database->customer_capacity += 1;
    
    printf("\n✅ Account successfully created!\n");
    printf("🎉 Welcome to our bank, %s!\n", temporary->name);

    free(temporary);
}

void customer_menu(Bank_Customer* customer_database)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║            🔐  CUSTOMER LOGIN  🔐              ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n");

    printf("🔢 Enter the account number: ");
    char* account = malloc(11);
    getchar();
    scanf("%s", account);

    printf("🔑 Enter the pin: ");
    char pin[6];
    getchar();
    scanf("%s", pin);

    int user = customer_login(customer_database, account, pin);

    if(user == -1)
    {
        printf("\n❌ Error! No user found with this account number\n");
        free(account);
        return;
    }
    else if(user == -2)
    {
        printf("\n❌ Error! Invalid pin or account number\n");
        free(account);
        return;
    }

    int choice;
    do {
        printf("\n");
        printf("╔════════════════════════════════════════════════╗\n");
        printf("║         👋  Hello, %-27s ║\n", customer_database->customers[user].name);
        printf("╠════════════════════════════════════════════════╣\n");
        printf("║                                                ║\n");
        printf("║  1. 💸  Withdraw Money                         ║\n");
        printf("║                                                ║\n");
        printf("║  2. 💰  Deposit Money                          ║\n");
        printf("║                                                ║\n");
        printf("║  3. 📊  Check Balance                          ║\n");
        printf("║                                                ║\n");
        printf("║  4. 🔄  Transfer Money                         ║\n");
        printf("║                                                ║\n");
        printf("║  5. 🔐  Change PIN                             ║\n");
        printf("║                                                ║\n");
        printf("║  6. 🚪  Exit                                   ║\n");
        printf("║                                                ║\n");
        printf("╚════════════════════════════════════════════════╝\n");
        printf("\n➜  Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) 
        {
            case 1:
                {
                    withdraw(customer_database, user);
                    break;
                }
            case 2:
                {
                    deposit(customer_database, user);
                    break;
                }
            case 3:
                {
                    balance(customer_database, user);
                    break;
                }
            case 4:
                {
                    transfer(customer_database, user);
                    break;
                }
            case 5:
                {
                    change_pin(customer_database, user);
                    break;
                }
            case 6:
                {
                    printf("\n👋 Thank you for banking with us!\n");
                    break;
                }
            default:
                {
                    printf("\n⚠️  Invalid choice! Please enter 1-6\n");
                }
        }

    } while(choice != 6);

    free(account);
    return;
}

status add_customer(Bank_Customer* customer_database, long int count)
{
    count += 1;
    customer_database->customers = (Customer*)realloc(customer_database->customers, count * (sizeof(Customer)));

    if (customer_database->customers == NULL)
    {
        return failure;
    }
    return success;
}

void free_customers(Bank_Customer* customer_database)
{
    free(customer_database->customers);
}

status read_customer(Bank_Customer* customer_database)
{
    long int count = 0;

    char* account_numer = (char*)malloc(20);
    char* name = (char*)malloc(20);
    char* phone_number = (char*)malloc(20);
    char* email = (char*)malloc(320);
    char* pin = (char*)malloc(20);
    char* balance = (char*)malloc(20);

    customer_database->customer_ptr = fopen("customers.csv", "r");

    char* temporary_string = malloc(500);

    while (fgets(temporary_string, 500, customer_database->customer_ptr))
    {
        strcpy(account_numer, strtok(temporary_string, ","));
        strcpy(name, strtok(NULL, ","));
        strcpy(phone_number, strtok(NULL, ","));
        strcpy(email, strtok(NULL, ","));
        strcpy(pin, strtok(NULL, ","));
        strcpy(balance, strtok(NULL, "\n"));

        if (account_numer != NULL && name != NULL && phone_number != NULL && pin != NULL && balance != NULL)
        {
            if (count >= customer_database->customer_capacity)
            {
                if(add_customer(customer_database, count) == failure)
                {
                    printf("❌ Error on realloc\n");
                }
                customer_database->customer_capacity = count + 1;
            }

            strcpy(customer_database->customers[count].account_no, account_numer);
            strcpy(customer_database->customers[count].name, name);
            strcpy(customer_database->customers[count].phone_no, phone_number);
            strcpy(customer_database->customers[count].email, email);
            strcpy(customer_database->customers[count].pin, pin);
            customer_database->customers[count].balance = atoi(balance);
            count += 1;
        }
        else 
        {
            break;
        }
    }

    free(account_numer);
    free(name);
    free(phone_number);
    free(pin);
    free(balance);
    free(email);

    return success;
}
