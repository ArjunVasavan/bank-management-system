# Bank Management System
A command-line banking application with customer and admin portals for account management and transactions.

## Description
This banking system provides a complete solution for managing customer accounts and transactions. It features separate portals for customers and admins, supports money transfers, deposits, withdrawals, and includes CSV-based data persistence.

## Features
- Customer account creation and management
- Money deposits, withdrawals, and transfers
- Balance checking and PIN changes
- Admin dashboard for user management
- Search customers by phone, email, or account number
- Edit and delete user accounts
- CSV file-based data storage
- Input validation for all fields

## Installation
Clone the repository:
```bash
git clone https://github.com/ArjunVasavan/bank-management-system.git
cd bank-management-system
```

## Compilation
```bash
gcc *.c -o bank
```

## Usage
### Run the Program
```bash
./bank
```

### Main Menu
```
1. Customer Login    # Access customer portal
2. Admin Login       # Access admin dashboard
3. Create Account    # Register new customer
4. Save & Exit       # Save data and exit
```

### Customer Portal
- Withdraw Money
- Deposit Money
- Check Balance
- Transfer Money (to other customers)
- Change PIN
- Exit

### Admin Portal
- View All Users
- Search Users (customers/admins)
- Delete Users
- Edit User Information
- Logout

## How It Works
The system stores customer and admin data in CSV files (`customers.csv` and `admin.csv`). It loads data on startup and saves changes when exiting. Customers can perform transactions, and admins can manage all accounts with full CRUD operations.

## File Structure
- `main.c` - Entry point and main menu
- `customer.c` - Customer account operations
- `money_deal.c` - Transaction functions (deposit, withdraw, transfer)
- `admin.c` - Admin management functions
- `search.c` - Search and login functions
- `bank.h` - Header with structures and function prototypes
- `customers.csv` - Customer data storage
- `admin.csv` - Admin data storage

## Author
Arjun Vasavan

## License
This project is licensed under the [MIT License](./LICENSE).

> © 2025 Arjun Vasavan
