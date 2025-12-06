#include "bank.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define CUSTOMER_DATABASE ((Bank_Customer*)database)
#define ADMIN_DATABASE ((Bank_Admin*)database) 

status validateEmail(const char* email, void* database, char which_datatype)
{
    if(strstr(email, ".") == NULL || strstr(email, "@") == NULL)
    {
        printf("❌ Email must contain both '@' and '.'\n");
        return failure;
    }

    if(strstr(email, ".") < strstr(email, "@"))
    {
        printf("❌ '.' cannot come before '@'\n");
        return failure;
    }

    if(strstr(email, ".") == email)
    {
        printf("❌ Email cannot start with '.'\n");
        return failure;
    }

    for (int i = 0; i < strlen(email); i++)
    {
        if (!(email[i] >= 'a' && email[i] <= 'z' || email[i] == '@' || email[i] == '.'))
        {
            printf("❌ Invalid character '%c' in email\n", email[i]);
            return failure;
        }
    }

    switch (which_datatype) 
    {
        case 'C':
            {
                for (int i = 0; i < CUSTOMER_DATABASE->customer_capacity; i++)
                {
                    if (strcmp(email, CUSTOMER_DATABASE->customers[i].email) == 0)
                    {
                        printf("❌ Email already exists\n");
                        return failure;
                    }
                }
                break;
            }
        case 'A':
            {
                for (int i = 0; i < ADMIN_DATABASE->admin_capacity; i++)
                {
                    if (strcmp(email, ADMIN_DATABASE->admins[i].email) == 0)
                    {
                        printf("❌ Email already exists\n");
                        return failure;
                    }
                }
                break;
            }
    }
    return success;
}

status validateAccount(const char *account_no)
{
    return success;
}

status validateName(const char* name, void* database, char which_datatype)
{
    switch (which_datatype)
    {
        case 'C':
            {
                for(int i = 0; i < CUSTOMER_DATABASE->customer_capacity; i++)
                {
                    if(strcmp(CUSTOMER_DATABASE->customers[i].name, name) == 0)
                    {
                        printf("❌ Name '%s' already exists\n", name);
                        return failure;
                    }
                }
                break;
            }
        case 'A':
            {
                for (int i = 0; i < ADMIN_DATABASE->admin_capacity; i++)
                {
                    if (strcmp(ADMIN_DATABASE->admins[i].name, name) == 0)
                    {
                        printf("❌ Name '%s' already exists\n", name);
                        return failure;
                    }
                }
                break;
            }
    } 
    return success;
}

status validatePhone(const char* number, void* database, char which_datatype)
{
    if(strlen(number) > 10)
    {
        printf("❌ Phone number exceeds 10 digits\n");
        return failure;
    }
    else if (strlen(number) < 10) 
    {
        printf("❌ Phone number must be 10 digits\n");
        return failure;
    }

    switch (which_datatype)
    {
        case 'C':
            {
                for(int i = 0; i < CUSTOMER_DATABASE->customer_capacity; i++)
                {
                    if(strcmp((CUSTOMER_DATABASE->customers[i].phone_no), number) == 0)
                    {
                        printf("❌ Phone number '%s' already exists\n", number);
                        return failure;
                    }
                }
                break;
            }
        case 'A':
            {
                for (int i = 0; i < ADMIN_DATABASE->admin_capacity; i++)
                {
                    if (strcmp(ADMIN_DATABASE->admins[i].phone_no, number) == 0)
                    {
                        printf("❌ Phone number '%s' already exists\n", number);
                        return failure;
                    }
                }
                break;
            }
    } 
    return success;
}

status validate_Pin_or_Password(const char* security_number, void* database, char which_datatype)
{
    switch (which_datatype)
    {
        case 'C':
            {
                if(strlen(security_number) > 6)
                {
                    printf("❌ PIN cannot exceed 6 digits\n");
                    return failure;
                }
                break;
            }
        case 'A':
            {
                if(strlen(security_number) > 10)
                {
                    printf("❌ Password cannot exceed 10 characters\n");
                    return failure;
                }
                break;
            }
    } 
    return success;
}

status save(Bank_Customer* customer_database, Bank_Admin* admin_database)
{
    customer_database->customer_ptr = fopen("customers.csv", "w");

    for (int i = 0; i < customer_database->customer_capacity; i++)
    {
        fprintf(customer_database->customer_ptr, "%s,%s,%s,%s,%s,%lu\n",
                customer_database->customers[i].account_no,
                customer_database->customers[i].name,
                customer_database->customers[i].phone_no,
                customer_database->customers[i].email,
                customer_database->customers[i].pin,
                customer_database->customers[i].balance);
    }
    fclose(customer_database->customer_ptr);
    
    admin_database->admin_ptr = fopen("admin.csv", "w");

    for(int i = 0; i < admin_database->admin_capacity; i++)
    {
        fprintf(admin_database->admin_ptr, "%s,%s,%s,%s,%s\n",
                admin_database->admins[i].name,
                admin_database->admins[i].admin_id,
                admin_database->admins[i].phone_no,
                admin_database->admins[i].email,
                admin_database->admins[i].password);
    }
    fclose(admin_database->admin_ptr);

    return success;
}

void view_all(Bank_Admin* admin_database, Bank_Customer* customer_database)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                        👨‍💼  ADMIN DIRECTORY  👨‍💼                         ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════╝\n");
    
    for (int i = 0; i < admin_database->admin_capacity; i++)
    {
        printf("\n");
        printf("┌────────────────────────────────────────────────────────────────────┐\n");
        printf("│ 🆔 Admin ID       : %-42s     │\n", admin_database->admins[i].admin_id);
        printf("│ 👤 Name           : %-42s     │\n", admin_database->admins[i].name);
        printf("│ 📱 Phone Number   : %-42s     │\n", admin_database->admins[i].phone_no);
        printf("│ 📧 Email          : %-42s     │\n", admin_database->admins[i].email);
        printf("│ 🔐 Password       : %-42s     │\n", admin_database->admins[i].password);
        printf("└────────────────────────────────────────────────────────────────────┘\n");
    }

    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                       👥  CUSTOMER DIRECTORY  👥                       ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════╝\n");

    for (int i = 0; i < customer_database->customer_capacity; i++)
    {
        printf("\n");
        printf("┌────────────────────────────────────────────────────────────────────┐\n");
        printf("│ 🔢 Account Number : %-42s     │\n", customer_database->customers[i].account_no);
        printf("│ 👤 Name           : %-42s     │\n", customer_database->customers[i].name);
        printf("│ 📱 Phone Number   : %-42s     │\n", customer_database->customers[i].phone_no);
        printf("│ 📧 Email          : %-42s     │\n", customer_database->customers[i].email);
        printf("│ 💰 Balance        : ₹%-41ld     │\n", customer_database->customers[i].balance);
        printf("│ 🔐 PIN            : %-42s     │\n", customer_database->customers[i].pin);
        printf("└────────────────────────────────────────────────────────────────────┘\n");
    }

    return;
}

status edit_customer(Bank_Customer* customer_database)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║           ✏️   EDIT CUSTOMER  ✏️               ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n");

    int returned_value;
    returned_value = search_customers(customer_database);

    if (returned_value == -1)
    {
        printf("❌ Customer not found\n");
        return failure;
    }

    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║            📝  EDIT OPTIONS  📝                ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║                                                ║\n");
    printf("║  1. 👤  Edit Name                              ║\n");
    printf("║                                                ║\n");
    printf("║  2. 📧  Edit Email                             ║\n");
    printf("║                                                ║\n");
    printf("║  3. 📱  Edit Phone Number                      ║\n");
    printf("║                                                ║\n");
    printf("║  4. 🚪  Exit                                   ║\n");
    printf("║                                                ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n➜  Enter your choice: ");

    int choice;
    scanf("%d", &choice);

    switch (choice) 
    {
        case 1:
            {
                printf("\n👤 Enter the new name: ");
                char name[20];
                getchar();
                scanf("%[^\n]", name);

                if(validateName(name, customer_database, 'C') == failure)
                {
                    printf("❌ Name validation failed\n");
                    return failure;
                }

                strcpy(customer_database->customers[returned_value].name, name);
                printf("✅ Name updated successfully!\n");
                break;
            }
        case 2:
            {
                printf("\n📧 Enter the new email: ");
                char email[320];
                getchar();
                scanf("%s", email);

                if(validateEmail(email, customer_database, 'C') == failure)
                {
                    printf("❌ Email validation failed\n");
                    return failure;
                }

                strcpy(customer_database->customers[returned_value].email, email);
                printf("✅ Email updated successfully!\n");
                break;
            }
        case 3:
            {
                printf("\n📱 Enter the new phone number: ");
                char phone_no[15];
                getchar();
                scanf("%s", phone_no);

                if(validatePhone(phone_no, customer_database, 'C') == failure)
                {
                    printf("❌ Phone validation failed\n");
                    return failure;
                }

                strcpy(customer_database->customers[returned_value].phone_no, phone_no);
                printf("✅ Phone number updated successfully!\n");
                break;
            }
        case 4:
            {
                printf("🚪 Exiting edit mode\n");
                return success;
            }
        default:
            {
                printf("⚠️  Invalid choice!\n");
                return failure;
            }
    }

    return success;
}

status edit_admin(Bank_Admin* admin_database)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║            ✏️   EDIT ADMIN  ✏️                 ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n");

    int returned_value;
    returned_value = search_admin(admin_database);

    if (returned_value == -1)
    {
        printf("❌ Admin not found\n");
        return failure;
    }

    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║            📝  EDIT OPTIONS  📝                ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║                                                ║\n");
    printf("║  1. 👤  Edit Name                              ║\n");
    printf("║                                                ║\n");
    printf("║  2. 📧  Edit Email                             ║\n");
    printf("║                                                ║\n");
    printf("║  3. 📱  Edit Phone Number                      ║\n");
    printf("║                                                ║\n");
    printf("║  4. 🚪  Exit                                   ║\n");
    printf("║                                                ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n➜  Enter your choice: ");

    int choice;
    scanf("%d", &choice);

    switch (choice) 
    {
        case 1:
            {
                printf("\n👤 Enter the new name: ");
                char name[20];
                getchar();
                scanf("%[^\n]", name);

                if(validateName(name, admin_database, 'A') == failure)
                {
                    printf("❌ Name validation failed\n");
                    return failure;
                }

                strcpy(admin_database->admins[returned_value].name, name);
                printf("✅ Name updated successfully!\n");
                break;
            }
        case 2:
            {
                printf("\n📧 Enter the new email: ");
                char email[320];
                getchar();
                scanf("%s", email);

                if(validateEmail(email, admin_database, 'A') == failure)
                {
                    printf("❌ Email validation failed\n");
                    return failure;
                }

                strcpy(admin_database->admins[returned_value].email, email);
                printf("✅ Email updated successfully!\n");
                break;
            }
        case 3:
            {
                printf("\n📱 Enter the new phone number: ");
                char phone_no[15];
                getchar();
                scanf("%s", phone_no);

                if(validatePhone(phone_no, admin_database, 'A') == failure)
                {
                    printf("❌ Phone validation failed\n");
                    return failure;
                }

                strcpy(admin_database->admins[returned_value].phone_no, phone_no);
                printf("✅ Phone number updated successfully!\n");
                break;
            }
        case 4:
            {
                printf("🚪 Exiting edit mode\n");
                return success;
            }
        default:
            {
                printf("⚠️  Invalid choice!\n");
                return failure;
            }
    }

    return success;
}
