#include "bank.h"
#include <stdio.h>

status init_bank_customer(Bank_Customer* customer_database)
{
    customer_database->customer_capacity = 1; 
    customer_database->customers = (Customer*)malloc(1*sizeof(Customer));
    if ( customer_database->customers != NULL )
    {
        return success;
    }
    else {
        return failure;
    }
}

status init_bank_admin(Bank_Admin* admin_database )
{
    admin_database->admin_capacity = 1;
    admin_database->admins = (Admin*)malloc(1*sizeof(Admin));
    if ( admin_database->admins != NULL )
    {
        return success;
    }
    else {
        return failure;
    }
}

void print_menu()
{
    printf("\n");
    printf("╔════════════════════════════════════════════════╗\n");
    printf("║          🏦  BANK MANAGEMENT SYSTEM  🏦        ║\n");
    printf("╠════════════════════════════════════════════════╣\n");
    printf("║                                                ║\n");
    printf("║  1. 👤  Customer Login                         ║\n");
    printf("║                                                ║\n");
    printf("║  2. 🔑  Admin Login                            ║\n");
    printf("║                                                ║\n");
    printf("║  3. ✨  Create New Account                     ║\n");
    printf("║                                                ║\n");
    printf("║  4. 💾  Save & Exit                            ║\n");
    printf("║                                                ║\n");
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\n➜  Enter your choice: ");
}

int main()
{
    Bank_Customer customer_database;
    if(init_bank_customer(&customer_database) == failure)
    {
        printf("❌ Error creating customer database\n");
        return failure;
    }
    
    Bank_Admin admin_database;
    if(init_bank_admin(&admin_database) == failure )
    {
        printf("❌ Error creating admin database\n");
        return failure;
    }
    
    if(read_customer(&customer_database) == failure)
    {
        printf("❌ Error creating add_customer function\n");
        return failure;
    }
    
    if( read_admin(&admin_database) == failure )
    {
        printf("❌ Error creating read_admin function\n");
        return failure;
    }
    
    int choice;
    do 
    {
        print_menu();
        scanf("%d",&choice);
        
        switch (choice) 
        {
            case 1:
                {
                    printf("\n🔐 Customer Login Selected...\n");
                    customer_menu(&customer_database); 
                    break;
                }
            case 2:
                {
                    printf("\n🔐 Admin Login Selected...\n");
                    admin_menu(&admin_database,&customer_database);
                    break;
                }
            case 3:
                {
                    printf("\n✨ Creating New Account...\n");
                    create_account(&customer_database);
                    break;
                }
            case 4:
                {
                    printf("\n💾 Saving data...\n");
                    if(save(&customer_database,&admin_database) == success)
                    {
                        printf("✅ Successfully Saved!\n");
                        printf("👋 Thank you for using our system. Goodbye!\n");
                    }
                    else
                    {
                        printf("❌ Error saving data\n");
                    }
                    break;
                }
            default:
                {
                    printf("\n⚠️  Invalid choice! Please enter 1-4\n");
                }
        }
    } while (choice != 4);
    
    return 0;
}
