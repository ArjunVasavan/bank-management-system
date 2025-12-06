#include "bank.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int search_customer_name(Bank_Customer* customer_database, char* name)
{
    for (int i = 0; i < customer_database->customer_capacity; i++)
    {
        if(strcmp(name, customer_database->customers[i].name) == 0)
        {
            return i;
        }
    }
    return -1;
}

int search_customer_phone(Bank_Customer* customer_database, char* phone)
{
    for (int i = 0; i < customer_database->customer_capacity; i++)
    {
        if(strcmp(phone, customer_database->customers[i].phone_no) == 0)
        {
            return i;
        }
    }
    return -1;
}

int search_customer_account(Bank_Customer* customer_database, char* account_no)
{
    for (int i = 0; i < customer_database->customer_capacity; i++)
    {
        if(strcmp(account_no, customer_database->customers[i].account_no) == 0)
        {
            return i;
        }
    }
    return -1;
}

int search_customer_email(Bank_Customer* customer_database, char* email)
{
    for (int i = 0; i < customer_database->customer_capacity; i++)
    {
        if(strcmp(email, customer_database->customers[i].email) == 0)
        {
            return i;
        }
    }
    return -1;
}

int search_admin_id(Bank_Admin* admin_datbase, char* id)
{
    for (int i = 0; i < admin_datbase->admin_capacity; i++)
    {
        if(strcmp(id, admin_datbase->admins[i].admin_id) == 0)
        {
            return i;
        }
    }
    return -1;
}

int customer_login(Bank_Customer* customer_database, char* account_no, char* pin)
{
    int user = search_customer_account(customer_database, account_no);

    if(user == -1)
    {
        return -1;
    }

    if(strcmp(customer_database->customers[user].pin, pin) != 0)
    {
        return -2;
    }

    return user;
}

void display_customer_info(Bank_Customer* customer_database, int index)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                     ✅  CUSTOMER FOUND  ✅                             ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 🔢 Account Number : %-50s ║\n", customer_database->customers[index].account_no);
    printf("║ 👤 Name           : %-50s ║\n", customer_database->customers[index].name);
    printf("║ 📱 Phone Number   : %-50s ║\n", customer_database->customers[index].phone_no);
    printf("║ 📧 Email          : %-50s ║\n", customer_database->customers[index].email);
    printf("║ 💰 Balance        : ₹%-49ld ║\n", customer_database->customers[index].balance);
    printf("╚════════════════════════════════════════════════════════════════════════╝\n");
}

void display_admin_info(Bank_Admin* admin_database, int index)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                      ✅  ADMIN FOUND  ✅                               ║\n");
    printf("╠════════════════════════════════════════════════════════════════════════╣\n");
    printf("║ 🆔 Admin ID       : %-50s ║\n", admin_database->admins[index].admin_id);
    printf("║ 👤 Name           : %-50s ║\n", admin_database->admins[index].name);
    printf("║ 📱 Phone Number   : %-50s ║\n", admin_database->admins[index].phone_no);
    printf("║ 📧 Email          : %-50s ║\n", admin_database->admins[index].email);
    printf("║ 🔐 Password       : %-50s ║\n", admin_database->admins[index].password);
    printf("╚════════════════════════════════════════════════════════════════════════╝\n");
}

int search_admin(Bank_Admin* admin_datbase)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║           🔍  SEARCH ADMIN  🔍                 ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║                                                ║\n");
    printf("║  1. 🆔  Search by Admin ID                     ║\n");
    printf("║                                                ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n➜  Enter your choice: ");

    int choice;
    scanf("%d", &choice);

    switch (choice) 
    {
        case 1:
            {
                printf("\n🆔 Enter the admin ID: ");
                char id[10];
                scanf("%s", id);

                int returned_number = search_admin_id(admin_datbase, id);

                if(returned_number == -1)
                {
                    printf("\n❌ No admin found with this ID\n");
                    return -1;
                }
                else 
                {
                    display_admin_info(admin_datbase, returned_number);
                    return returned_number;
                }
                break;
            }
        default:
            {
                printf("\n⚠️  Invalid choice!\n");
                return -1;
            }
    }

    return -1;
}

int search_customers(Bank_Customer *customer_database)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║          🔍  SEARCH CUSTOMER  🔍               ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║                                                ║\n");
    printf("║  1. 📱  Search by Phone Number                 ║\n");
    printf("║                                                ║\n");
    printf("║  2. 📧  Search by Email                        ║\n");
    printf("║                                                ║\n");
    printf("║  3. 🔢  Search by Account Number               ║\n");
    printf("║                                                ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n➜  Enter your choice: ");

    int choice;
    scanf("%d", &choice);

    switch (choice) 
    {
        case 1:
            {
                printf("\n📱 Enter the phone number: ");
                char phone[15];
                scanf("%s", phone);

                if(strlen(phone) != 10)
                {
                    printf("❌ Phone number must be exactly 10 digits\n");
                    return -1;
                }

                for (int i = 0; i < 10; i++)
                {
                    if(!(phone[i] >= '0' && phone[i] <= '9'))
                    {
                        printf("❌ Phone number must contain digits only\n");
                        return -1;
                    }
                }

                int returned_number = search_customer_phone(customer_database, phone);
                if(returned_number == -1)
                {
                    printf("\n❌ No customer found with this phone number\n");
                    return -1;
                }

                display_customer_info(customer_database, returned_number);
                return returned_number;
                break;
            }
        case 2:
            {
                printf("\n📧 Enter the email: ");
                char email[320];
                scanf("%s", email);

                if(strstr(email, ".") == NULL || strstr(email, "@") == NULL)
                {
                    printf("❌ Invalid email format\n");
                    return -1;
                }

                if(strstr(email, ".") < strstr(email, "@"))
                {
                    printf("❌ '.' cannot come before '@'\n");
                    return -1;
                }

                if(strstr(email, ".") == email)
                {
                    printf("❌ Email cannot start with '.'\n");
                    return -1;
                }

                for (int i = 0; i < strlen(email); i++)
                {
                    if (!(email[i] >= 'a' && email[i] <= 'z' || email[i] == '@' || email[i] == '.'))
                    {
                        printf("❌ Invalid character '%c' in email\n", email[i]);
                        return -1;
                    }
                }

                int returned_number = search_customer_email(customer_database, email);
                if(returned_number == -1)
                {
                    printf("\n❌ No customer found with this email\n");
                    return -1;
                }

                display_customer_info(customer_database, returned_number);
                return returned_number;
                break;
            }
        case 3:
            {
                printf("\n🔢 Enter the account number: ");
                char account_number[20];
                scanf("%s", account_number);

                if(validateAccount(account_number) == failure)
                {
                    printf("❌ Invalid account number\n");
                    return -1;
                }

                int returned_number = search_customer_account(customer_database, account_number);
                if(returned_number == -1)
                {
                    printf("\n❌ No customer found with this account number\n");
                    return -1;
                }

                display_customer_info(customer_database, returned_number);
                return returned_number;
                break;
            }
        default:
            {
                printf("\n⚠️  Invalid choice! Please enter 1-3\n");
                return -1;
            }
    }

    return -1;
}
