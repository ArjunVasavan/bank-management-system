#include "bank.h"
#include <stdio.h>

void admin_menu(Bank_Admin *admin_database, Bank_Customer* customer_database)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║              🔑  ADMIN LOGIN  🔑               ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n");

    char id[10];
    printf("🆔 Enter the admin ID: ");
    scanf("%s", id);

    long int admin_no = search_admin_id(admin_database, id); 

    if (admin_no == -1)
    {
        printf("\n❌ Error! Invalid admin ID\n");
        return;
    }

    printf("🔐 Enter the password: ");
    char password[15];
    scanf("%s", password);

    if(validate_Pin_or_Password(password, admin_database, 'A') == failure)
    {
        printf("\n❌ Error! Invalid password\n");
        return;
    }

    int choice;
    do 
    {
        printf("\n");
        printf("╔════════════════════════════════════════════════╗\n");
        printf("║         👨‍💼  Welcome, %-25s ║\n", admin_database->admins[admin_no].name);
        printf("╠════════════════════════════════════════════════╣\n");
        printf("║               ADMIN DASHBOARD                  ║\n");
        printf("╠════════════════════════════════════════════════╣\n");
        printf("║                                                ║\n");
        printf("║  1. 👥  View All Users                         ║\n");
        printf("║                                                ║\n");
        printf("║  2. 🔍  Search Users                           ║\n");
        printf("║                                                ║\n");
        printf("║  3. 🗑️   Delete User                           ║\n");
        printf("║                                                ║\n");
        printf("║  4. ✏️   Edit User                             ║\n");
        printf("║                                                ║\n");
        printf("║  5. 🚪  Logout                                 ║\n");
        printf("║                                                ║\n");
        printf("╚════════════════════════════════════════════════╝\n");
        printf("\n➜  Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) 
        {
            case 1:
                {
                    printf("\n📊 Displaying all users...\n");
                    view_all(admin_database, customer_database);
                    break;
                }
            case 2:
                {
                    printf("\n");
                    printf("╔════════════════════════════════════════════════╗\n");
                    printf("║              🔍  SEARCH MENU  🔍               ║\n");
                    printf("╠════════════════════════════════════════════════╣\n");
                    printf("║                                                ║\n");
                    printf("║  1. 👤  Search Customers                       ║\n");
                    printf("║                                                ║\n");
                    printf("║  2. 👨‍💼  Search Admins                          ║\n");
                    printf("║                                                ║\n");
                    printf("╚════════════════════════════════════════════════╝\n");
                    printf("\n➜  Enter your choice: ");

                    int sub_choice;
                    scanf("%d", &sub_choice);

                    switch (sub_choice) 
                    {
                        case 1:
                            {
                                printf("\n🔍 Searching customers...\n");
                                search_customers(customer_database);
                                break;
                            }
                        case 2:
                            {
                                printf("\n🔍 Searching admins...\n");
                                search_admin(admin_database);
                                break;
                            }
                        default:
                            {
                                printf("\n⚠️  Invalid choice!\n");
                            }
                    }
                    break;
                }
            case 3: // Delete
                {
                    printf("\n");
                    printf("╔════════════════════════════════════════════════╗\n");
                    printf("║              🗑️   DELETE MENU  🗑️              ║\n");
                    printf("╠════════════════════════════════════════════════╣\n");
                    printf("║                                                ║\n");
                    printf("║  1. 👤  Delete Customer                        ║\n");
                    printf("║                                                ║\n");
                    printf("║  2. 👨‍💼  Delete Admin                           ║\n");
                    printf("║                                                ║\n");
                    printf("╚════════════════════════════════════════════════╝\n");
                    printf("\n➜  Enter your choice: ");

                    int sub_choice;
                    scanf("%d", &sub_choice);

                    switch (sub_choice) 
                    {
                        case 1:
                            {
                                int delete_number = search_customers(customer_database);

                                if(delete_number == -1)
                                {
                                    printf("\n❌ Customer not found\n");
                                    break;
                                }

y_n_error:
                                printf("\n⚠️  Confirm deletion (y/n): ");
                                char conformation;
                                getchar();
                                scanf("%c", &conformation);

                                if(conformation == 'n')
                                {
                                    printf("\n🚫 Deletion cancelled\n");
                                    break;
                                }
                                else if(conformation != 'y')
                                {
                                    printf("❌ Please enter 'y' or 'n' only!\n");
                                    goto y_n_error;
                                }

                                for(int i = delete_number; i < customer_database->customer_capacity - 1; i++)
                                {
                                    customer_database->customers[i] = customer_database->customers[i+1];
                                }

                                customer_database->customer_capacity -= 1;
                                printf("\n✅ Customer deleted successfully!\n");
                                break;
                            }
                        case 2:
                            {
                                int delete_number = search_admin(admin_database);

                                if(delete_number == -1)
                                {
                                    printf("\n❌ Admin not found\n");
                                    break;
                                }

admin_y_n_error:
                                printf("\n⚠️  Confirm deletion (y/n): ");
                                char conformation;
                                getchar();
                                scanf("%c", &conformation);

                                if(conformation == 'n')
                                {
                                    printf("\n🚫 Deletion cancelled\n");
                                    break;
                                }
                                else if(conformation != 'y')
                                {
                                    printf("❌ Please enter 'y' or 'n' only!\n");
                                    goto admin_y_n_error;
                                }

                                for(int i = delete_number; i < admin_database->admin_capacity - 1; i++)
                                {
                                    admin_database->admins[i] = admin_database->admins[i+1];
                                }

                                admin_database->admin_capacity -= 1;
                                printf("\n✅ Admin deleted successfully!\n");
                                break;
                            }
                        default:
                            {
                                printf("\n⚠️  Invalid choice!\n");
                            }
                    }
                    break;
                }
            case 4: // edit
                {
                    printf("\n");
                    printf("╔════════════════════════════════════════════════╗\n");
                    printf("║              ✏️   EDIT MENU  ✏️                ║\n");
                    printf("╠════════════════════════════════════════════════╣\n");
                    printf("║                                                ║\n");
                    printf("║  1. 👤  Edit Customer                          ║\n");
                    printf("║                                                ║\n");
                    printf("║  2. 👨‍💼  Edit Admin                             ║\n");
                    printf("║                                                ║\n");
                    printf("╚════════════════════════════════════════════════╝\n");
                    printf("\n➜  Enter your choice: ");

                    int sub_choice;
                    scanf("%d", &sub_choice);

                    switch (sub_choice)
                    {
                        case 1:
                            {
                                printf("\n✏️  Editing customer...\n");
                                edit_customer(customer_database);
                                break;
                            }
                        case 2:
                            {
                                printf("\n✏️  Editing admin...\n");
                                edit_admin(admin_database);
                                break;
                            }
                        default:
                            {
                                printf("\n⚠️  Invalid choice!\n");
                            }
                    }
                    break;
                }
            case 5:
                {
                    printf("\n👋 Admin logged out successfully!\n");
                    break;
                }
            default:
                {
                    printf("\n⚠️  Invalid choice! Please enter 1-5\n");
                }
        }

    } while (choice != 5);
}

status add_admin(Bank_Admin* admin_database, long int count)
{
    count += 1;
    admin_database->admins = realloc(admin_database->admins, count * sizeof(Admin));
    return success;
}

void free_admin(Bank_Admin* admin_database)
{
    free(admin_database->admins);
}

status read_admin(Bank_Admin* admin_database) 
{
    int count = 0;
    char* name = malloc(50);
    char* admin_id = malloc(50);
    char* phone_no = malloc(50);
    char* email = malloc(320);
    char* password = malloc(50);
    char* temporary_string = malloc(500);

    admin_database->admin_ptr = fopen("admin.csv", "r");
    if (admin_database->admin_ptr == NULL)
    {
        return failure;
    }

    while(fgets(temporary_string, 90, admin_database->admin_ptr) != NULL)
    {
        strcpy(name, strtok(temporary_string, ","));
        strcpy(admin_id, strtok(NULL, ","));
        strcpy(phone_no, strtok(NULL, ","));
        strcpy(email, strtok(NULL, ","));
        strcpy(password, strtok(NULL, "\n"));

        if(name != NULL && admin_id != NULL && phone_no != NULL && password != NULL)
        {
            if (count >= admin_database->admin_capacity)
            {
                if(add_admin(admin_database, count) == failure)
                {
                    printf("❌ Error! Failed to reallocate admin database\n");
                    return failure;
                }
                admin_database->admin_capacity = count + 1;
            }

            strcpy(admin_database->admins[count].name, name);
            strcpy(admin_database->admins[count].admin_id, admin_id);
            strcpy(admin_database->admins[count].phone_no, phone_no);
            strcpy(admin_database->admins[count].email, email);
            strcpy(admin_database->admins[count].password, password);

            count += 1;
        }
    }

    free(name);
    free(admin_id);
    free(phone_no);
    free(password);
    free(email);
    free(temporary_string);

    fclose(admin_database->admin_ptr);

    return success;
}
