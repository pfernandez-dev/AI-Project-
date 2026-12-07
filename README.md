# Personal Wage Manager 

## Project Overview
Personal Wage Manager is a desktop application developed in C language using the Raylib library. It allows users to calculate their wages, record and manage expenses, and review their financial information through a dashboard and financial reports.

This application stores wage and expense information locally, allowing users to retain their records between sessions. 

## Main Features 
- **Wage Calculator:** Allows users to enter their hourly wage and hours worked to calculate their total wages.
- **Expense Management:** Allows user to add, view, and manage expense records, with a maximum of 50 entries.
- **Financial Reports:** Displays a financial overview of total wages, total expenses, and remaining money.

## Additional Features
- **Dashboard: Provides** a quick overview of the user's total wages, total expenses, and remaining money.
- **Local Data Storage:** Saves wage and expense information in local text files so that records are available when the application is reopened. 
## Installation and Setup
### Option 1: Running Through Visual Studio
1. Download or clone the project repository.
2. Open the PersonalWageManager.slnx solution file in Visual Studio.
3. Select the Release configuration and x64 platform.
4. Build the solution.
5. Run the application.

### Option 2: Running the Standalone Application
1. Download the provided application folder.
2. Make sure all the following files are in the same folder:
   1. PersonalWageManager.exe
   2. raylib.dll
   3. glfw3.dll
4. Run PersonalWageManager.exe to start the application.

## Screenshot 

![Personal Wage Manager Dashboard](screenshots/dashboard.png)

## Testing

The application was tested to verify that its main features function correctly.

| Feature | Test Performed | Result |
|---|---|---|
| Wage Calculator | Entered hourly wage and hours worked and checked the calculated total. | Passed |
| Expense Management | Added and managed expense records. | Passed |
| Expense Limit | Tested the maximum limit of 50 expense entries. | Passed |
| Financial Reports | Verified total wages, expenses, and remaining money. | Passed |
| Data Persistence | Closed and reopened the application to verify saved information remained available. | Passed |
| Standalone Application | Ran the compiled application outside Visual Studio. | Passed |
