#ifndef BANK_H 
#define BANK_H 

#endif // !

#include<stdio.h>
#include <stdlib.h>
#include <string.h>
typedef enum 
{
    success,
    failure
}status;


typedef  struct 
{
    char account_no[20];
    char name[40];
    char phone_no[15]; // here what i learned is that if my phone number was initially [10] size after 10 character there was no space for null so when i used %s it started to print phonenumber with email address
    char email[320];
    char pin[10];
    long int balance;

}Customer;


typedef  struct 
{
    char name[20];
    char admin_id[10];
    char phone_no[15];
    char email[320];
    char password[10];

}Admin;


typedef struct
{
    Customer* customers;
    long int customer_capacity ;
    FILE* customer_ptr; // for opening and closing and writing files only
}Bank_Customer;


typedef struct
{
    Admin* admins;
    long int admin_capacity;
    FILE* admin_ptr;
}Bank_Admin;



status read_customer(Bank_Customer* );
status read_admin(Bank_Admin* );
status validateName(const char* name,void* database,char which_datatype );
status validatePhone(const char* number,void* database,char which_datatype );
status validateAccount(const char* account_no);
status validate_Pin_or_Password(const char* security_number ,void* database,char which_datatype );
status validateEmail(const char* email,void* database,char which_datatype );
int search_customer_name(Bank_Customer* customer_database,char* name);
int search_customer_phone(Bank_Customer* customer_database,char* phone);
int search_customer_account(Bank_Customer* customer_database,char* account_no);
int search_customer_email(Bank_Customer* customer_database,char* email);
int search_admin_id(Bank_Admin* admin_datbase,char* id);
int customer_login(Bank_Customer* customer_database,char* account_no,char* pin);
void customer_menu(Bank_Customer* customer_database);
status withdraw(Bank_Customer* customer_database,int user);
status deposit(Bank_Customer* customer_database,int user);
void balance(Bank_Customer* customer_database,int user);
void create_account(Bank_Customer* customer_database);
status add_customer(Bank_Customer* customer_database,long int count);
status transfer(Bank_Customer* customer_database,long int user);
void change_pin(Bank_Customer* customer_database,long int user);
status save(Bank_Customer* customer_database,Bank_Admin* admin_database );
void admin_menu(Bank_Admin* admin_database,Bank_Customer* customer_database);
void view_all(Bank_Admin* admin_database ,Bank_Customer* customer_database);
int search_customers(Bank_Customer* customer_database);
int search_admin(Bank_Admin* admin_datbase);
status edit_customer(Bank_Customer* customer_database);
status edit_admin(Bank_Admin* admin_database);
