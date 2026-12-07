/* Pablo Fernandez
   COSC-1320-VO2-C Programming
   AI PROJECT: PersonalWageManager */

   /* AI and Tools: ChatGPT, Raylib
      ChatGPT will be the AI assistant I work with to make the application possible based on what I intend the application to include in regards to the 3 required features
      Raylib is traditionally a gaming library but can also be used as a graphical application which can support the financing application I intend of achieving */

#define _CRT_SECURE_NO_WARNINGS

#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

typedef enum {
    SCREEN_DASHBOARD,
    SCREEN_WAGES,
    SCREEN_EXPENSES,
    SCREEN_REPORTS
} AppScreen;

typedef enum
{
    INPUT_NONE,
    INPUT_WAGE,
    INPUT_HOURS,
    INPUT_EXPENSE_DESCRIPTION,
    INPUT_EXPENSE_AMOUNT
} ActiveInput;

typedef struct {
    char description[50];
    double amount;
} Expense;

bool IsDescriptionEmpty(const char* description)
{
    while (*description != '\0')
    {
        if (!isspace((unsigned char)*description))
        {
            return false;
        }

        description++;
    }

    return true;
}

void TrimDescription(char* description)
{
    char* start = description;

    // Skips leading whitespace
    while (*start != '\0' && isspace((unsigned char)*start))
    {
        start++;
    }

    // Removes leading whitespace
    if (start != description)
    {
        memmove(description, start, strlen(start) + 1);
    }

    // Removes trailing whitespace
    int length = (int)strlen(description);

    while (length > 0 &&
        isspace((unsigned char)description[length - 1]))
    {
        description[length - 1] = '\0';
        length--;
    }
}

void SaveExpenses(Expense expenses[], int expenseCount)
{
    FILE* file = fopen("expenses.txt", "w");

    if (file == NULL)
    {
        return;
    }

    for (int i = 0; i < expenseCount; i++)
    {
        fprintf(file, "%s\t%.2f\n",
            expenses[i].description, expenses[i].amount);
    }

    fclose(file);
}

int LoadExpenses(Expense expenses[])
{
    FILE* file = fopen("expenses.txt", "r");

    if (file == NULL)
    {
        return 0;
    }

    int expenseCount = 0;

    while (expenseCount < 50 &&
        fscanf(file, "%49[^\t]\t%lf\n",
            expenses[expenseCount].description,
            &expenses[expenseCount].amount) == 2)
    {
        expenseCount++;
    }

    fclose(file);

    return expenseCount;
}

void SaveWages(double hourlyWage, double hoursWorked, double totalWages)
{
    FILE* file = fopen("wages.txt", "w");

    if (file == NULL)
    {
        return;
    }

    fprintf(file, "%.2f\n%.2f\n%.2f\n",
        hourlyWage, hoursWorked, totalWages);

    fclose(file);
}

bool LoadWages(double* hourlyWage, double* hoursWorked, double* totalWages)
{
    FILE* file = fopen("wages.txt", "r");

    if (file == NULL)
    {
        return false;
    }

    int result = fscanf(file, "%lf\n%lf\n%lf",
        hourlyWage, hoursWorked, totalWages);

    fclose(file);

    return result == 3;
}

void DrawNavigationButton(Rectangle button, const char* label,
    bool selected, Vector2 mousePosition)
{
    bool hovered = CheckCollisionPointRec(mousePosition, button);

    Color buttonColor = (Color){ 45, 58, 75, 255 };

    if (selected)
    {
        buttonColor = (Color){ 55, 115, 190, 255 };
    }
    else if (hovered)
    {
        buttonColor = (Color){ 65, 82, 105, 255 };
    }

    DrawRectangleRec(button, buttonColor);

    DrawText(label,
        (int)button.x + 15,
        (int)button.y + 14,
        18,
        RAYWHITE);
}

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1000, 600, "Personal Wage Manager");

    SetTargetFPS(60);

    AppScreen currentScreen = SCREEN_DASHBOARD;

    Rectangle dashboardButton = { 15, 125, 190, 48 };
    Rectangle wagesButton = { 15, 185, 190, 48 };
    Rectangle expensesButton = { 15, 245, 190, 48 };
    Rectangle reportsButton = { 15, 305, 190, 48 };

    Rectangle wageInputBox = { 275, 165, 300, 40 };
    Rectangle hoursInputBox = { 275, 255, 300, 40 };
    Rectangle calculateButton = { 275, 320, 180, 45 };

    Rectangle expenseDescriptionBox = { 275, 145, 280, 35 };
    Rectangle expenseAmountBox = { 275, 235, 280, 35 };
    Rectangle addExpenseButton = { 275, 300, 180, 45 };
    Rectangle removeExpenseButton = { 825, 425, 100, 25 };

    Rectangle expenseListArea = { 265, 420, 690, 130 };

    char wageInput[16] = "";
    char hoursInput[16] = "";

    char expenseDescription[50] = "";
    char expenseAmount[16] = "";
    bool expenseError = false;
    bool expenseLimitReached = false;

    ActiveInput activeInput = INPUT_NONE;

    double totalWages = 0.0;
    bool hasCalculated = false;
    bool calculationError = false;
    double hourlyWage = 0.0;
    double hoursWorked = 0.0;

    hasCalculated = LoadWages(&hourlyWage, &hoursWorked, &totalWages);

    Expense expenses[50];
    int expenseCount = LoadExpenses(expenses);
    double totalExpenses = 0.0;

    float expenseScroll = 0.0f;
    float maxExpenseScroll = 0.0f;

    bool running = true;

    while (running && !WindowShouldClose())
    {
        float scaleX = (float)GetScreenWidth() / 1000.0f;
        float scaleY = (float)GetScreenHeight() / 600.0f;
        float scale = (scaleX < scaleY) ? scaleX : scaleY;

        float offsetX = (GetScreenWidth() - 1000.0f * scale) / 2.0f;
        float offsetY = (GetScreenHeight() - 600.0f * scale) / 2.0f;

        if (IsKeyPressed(KEY_F11))
        {
            ToggleFullscreen();
        }

        Vector2 mousePosition = GetMousePosition();

        mousePosition.x = (mousePosition.x - offsetX) / scale;
        mousePosition.y = (mousePosition.y - offsetY) / scale;

        // Handles navigation button clicks
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (CheckCollisionPointRec(mousePosition, dashboardButton))
            {
                currentScreen = SCREEN_DASHBOARD;
            }
            else if (CheckCollisionPointRec(mousePosition, wagesButton))
            {
                currentScreen = SCREEN_WAGES;
            }
            else if (CheckCollisionPointRec(mousePosition, expensesButton))
            {
                currentScreen = SCREEN_EXPENSES;
            }
            else if (CheckCollisionPointRec(mousePosition, reportsButton))
            {
                currentScreen = SCREEN_REPORTS;
            }
        }

        // Handles wage calculator input
        if (currentScreen == SCREEN_WAGES)
        {
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                if (CheckCollisionPointRec(mousePosition, wageInputBox))
                {
                    activeInput = INPUT_WAGE;
                }
                else if (CheckCollisionPointRec(mousePosition, hoursInputBox))
                {
                    activeInput = INPUT_HOURS;
                }
                else if (CheckCollisionPointRec(mousePosition, calculateButton))
                {
                    if (wageInput[0] != '\0' &&
                        hoursInput[0] != '\0' &&
                        strcmp(wageInput, ".") != 0 &&
                        strcmp(hoursInput, ".") != 0)
                    {
                        hourlyWage = atof(wageInput);
                        hoursWorked = atof(hoursInput);

                        if (hourlyWage > 0 && hoursWorked > 0)
                        {
                            totalWages = hourlyWage * hoursWorked;
                            hasCalculated = true;
                            calculationError = false;

                            SaveWages(hourlyWage, hoursWorked, totalWages);
                        }
                        else
                        {
                            hasCalculated = false;
                            calculationError = true;
                        }
                    }
                    else
                    {
                        hasCalculated = false;
                        calculationError = true;
                    }

                    activeInput = INPUT_NONE;
                }
                else
                {
                    activeInput = INPUT_NONE;
                }
            }

            char* currentInput = NULL;

            if (activeInput == INPUT_WAGE)
            {
                currentInput = wageInput;
            }
            else if (activeInput == INPUT_HOURS)
            {
                currentInput = hoursInput;
            }

            if (currentInput != NULL)
            {
                int length = (int)strlen(currentInput);

                if (IsKeyPressed(KEY_BACKSPACE) && length > 0)
                {
                    currentInput[length - 1] = '\0';
                    hasCalculated = false;
                }

                int character = GetCharPressed();

                while (character > 0)
                {
                    length = (int)strlen(currentInput);

                    int decimalPosition = -1;

                    char* decimalPoint = strchr(currentInput, '.');

                    if (decimalPoint != NULL)
                    {
                        decimalPosition = (int)(decimalPoint - currentInput);
                    }

                    if ((character >= '0' && character <= '9') &&
                        length < 15 &&
                        (decimalPosition == -1 || length - decimalPosition <= 2))
                    {
                        currentInput[length] = (char)character;
                        currentInput[length + 1] = '\0';
                        hasCalculated = false;
                    }
                    else if (character == '.' && length < 15 &&
                        strchr(currentInput, '.') == NULL)
                    {
                        currentInput[length] = '.';
                        currentInput[length + 1] = '\0';
                        hasCalculated = false;
                    }

                    character = GetCharPressed();
                }
            }
        }

        // Handles expense input selection
        if (currentScreen == SCREEN_EXPENSES)
        {
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                if (CheckCollisionPointRec(mousePosition, expenseDescriptionBox))
                {
                    activeInput = INPUT_EXPENSE_DESCRIPTION;
                }
                else if (CheckCollisionPointRec(mousePosition, expenseAmountBox))
                {
                    activeInput = INPUT_EXPENSE_AMOUNT;
                }
                else
                {
                    activeInput = INPUT_NONE;
                }
            }
        }

        // Handles expense keyboard input
        if (currentScreen == SCREEN_EXPENSES)
        {
            char* currentInput = NULL;

            if (activeInput == INPUT_EXPENSE_DESCRIPTION)
            {
                currentInput = expenseDescription;
            }
            else if (activeInput == INPUT_EXPENSE_AMOUNT)
            {
                currentInput = expenseAmount;
            }

            if (currentInput != NULL)
            {
                int length = (int)strlen(currentInput);

                if (IsKeyPressed(KEY_BACKSPACE) && length > 0)
                {
                    currentInput[length - 1] = '\0';
                    expenseError = false;
                }

                int character = GetCharPressed();

                while (character > 0)
                {
                    length = (int)strlen(currentInput);

                    // Accepts printable characters for the description
                    if (activeInput == INPUT_EXPENSE_DESCRIPTION)
                    {
                        if (character >= 32 && character <= 126 &&
                            length < 49)
                        {
                            currentInput[length] = (char)character;
                            currentInput[length + 1] = '\0';
                            expenseError = false;
                        }
                    }
                    // Accepts numbers and one decimal point for the amount
                    else if (activeInput == INPUT_EXPENSE_AMOUNT)
                    {
                        int decimalPosition = -1;

                        char* decimalPoint = strchr(currentInput, '.');

                        if (decimalPoint != NULL)
                        {
                            decimalPosition = (int)(decimalPoint - currentInput);
                        }

                        if ((character >= '0' && character <= '9') &&
                            length < 15 &&
                            (decimalPosition == -1 || length - decimalPosition <= 2))
                        {
                            currentInput[length] = (char)character;
                            currentInput[length + 1] = '\0';
                            expenseError = false;
                        }
                        else if (character == '.' && length < 15 &&
                            strchr(currentInput, '.') == NULL)
                        {
                            currentInput[length] = '.';
                            currentInput[length + 1] = '\0';
                            expenseError = false;
                        }
                    }

                    character = GetCharPressed();
                }
            }
        }

        // Handles Add Expense button click
        if (currentScreen == SCREEN_EXPENSES &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(mousePosition, addExpenseButton))
        {
            expenseError = false;
            expenseLimitReached = false;

            TrimDescription(expenseDescription);

            if (!IsDescriptionEmpty(expenseDescription) && 
                expenseAmount[0] != '\0')
            {
                double amount = atof(expenseAmount);

                if (amount > 0)
                {
                    if (expenseCount < 50)
                    {
                        strcpy(expenses[expenseCount].description, expenseDescription);

                        expenses[expenseCount].amount = amount;

                        expenseCount++;

                        expenseDescription[0] = '\0';
                        expenseAmount[0] = '\0';

                        expenseError = false;

                        SaveExpenses(expenses, expenseCount);
                    }
                    else
                    {
                        expenseLimitReached = true;
                        expenseError = false;
                    }
               }
                else
                {
                    expenseError = true;
                }
            }
            else
            {
                expenseError = true;
            }
        }

        // Handles Remove Expense button click
        if (currentScreen == SCREEN_EXPENSES &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(mousePosition, expenseListArea))
        {
            for (int i = 0; i < expenseCount; i++)
            {
                Rectangle button = removeExpenseButton;
                button.y = 425 + (i * 30) - (int)expenseScroll;

                if (CheckCollisionPointRec(mousePosition, button))
                {
                    for (int j = i; j < expenseCount - 1; j++)
                    {
                        expenses[j] = expenses[j + 1];
                    }

                    expenseCount--;

                    expenseLimitReached = false;

                    SaveExpenses(expenses, expenseCount);

                    break;
                }
            }
        }

        // Calculates total expenses
        totalExpenses = 0.0;

        for (int i = 0; i < expenseCount; i++)
        {
            totalExpenses += expenses[i].amount;
        }

        // Calculates the maximum expense scrolling distance
        maxExpenseScroll = (expenseCount * 30) - 130;

        if (maxExpenseScroll < 0)
        {
            maxExpenseScroll = 0;
        }

        // Handles expense list scrolling
        if (currentScreen == SCREEN_EXPENSES &&
            CheckCollisionPointRec(mousePosition, expenseListArea))
        {
            expenseScroll -= GetMouseWheelMove() * 30;
        }

        // Keeps scrolling within the allowed range
        if (expenseScroll < 0)
        {
            expenseScroll = 0;
        }

        if (expenseScroll > maxExpenseScroll)
        {
            expenseScroll = maxExpenseScroll;
        }

        BeginDrawing();

        ClearBackground((Color) { 240, 243, 248, 255 });

        Camera2D camera = { 0 };
        camera.offset = (Vector2){ offsetX, offsetY };
        camera.target = (Vector2){ 0, 0 };
        camera.rotation = 0.0f;
        camera.zoom = scale;

        BeginMode2D(camera);

        // Draws sidebar
        DrawRectangle(0, 0, 220, 600,
            (Color) {
            35, 45, 60, 255
        });

        DrawText("PERSONAL", 20, 35, 20, RAYWHITE);
        DrawText("WAGE MANAGER", 20, 60, 20, RAYWHITE);

        // Draws navigation buttons
        DrawNavigationButton(dashboardButton, "Dashboard",
            currentScreen == SCREEN_DASHBOARD, mousePosition);

        DrawNavigationButton(wagesButton, "Wage Calculator",
            currentScreen == SCREEN_WAGES, mousePosition);

        DrawNavigationButton(expensesButton, "Expenses",
            currentScreen == SCREEN_EXPENSES, mousePosition);

        DrawNavigationButton(reportsButton, "Financial Reports",
            currentScreen == SCREEN_REPORTS, mousePosition);

        // Draws main content panel
        DrawRectangle(245, 20, 735, 560, RAYWHITE);

        // Displays the selected screen
        if (currentScreen == SCREEN_DASHBOARD)
        {
            DrawText("Dashboard", 275, 55, 30, DARKGRAY);

            DrawText("Financial Overview", 275, 115, 22, DARKGRAY);

            if (hasCalculated)
            {
                double remainingWages = totalWages - totalExpenses;

                DrawText(TextFormat("Total Wages: $%.2f", totalWages),
                    275, 165, 20, DARKBLUE);

                DrawText(TextFormat("Total Expenses: $%.2f", totalExpenses),
                    275, 210, 20, DARKBLUE);

                DrawText(TextFormat("Remaining Wages: $%.2f", remainingWages),
                    275, 255, 20, DARKBLUE);

                if (remainingWages > 0.005)
                {
                    DrawText("Status: Within available wages",
                        275, 310, 20, DARKGREEN);
                }
                else if (remainingWages < -0.005)
                {
                    DrawText("Status: Expenses exceeded wages",
                        275, 310, 20, RED);
                }
                else
                {
                    DrawText("Status: All wages used",
                        275, 310, 20, DARKBLUE);
                }
            }
            else
            {
                DrawText("Total Wages: Not calculated",
                    275, 165, 20, GRAY);

                DrawText(TextFormat("Total Expenses: $%.2f", totalExpenses),
                    275, 210, 20, DARKBLUE);

                DrawText("Calculate your wages to see your financial overview.",
                    275, 265, 18, GRAY);
            }
        }
        else if (currentScreen == SCREEN_WAGES)
        {
            DrawText("Wage Calculator", 275, 55, 30, DARKGRAY);

            DrawText("Hourly Wage:", 275, 130, 20, DARKGRAY);
            DrawText("Hours Worked:", 275, 220, 20, DARKGRAY);

            // Draws input boxes
            DrawRectangleRec(wageInputBox, LIGHTGRAY);
            DrawRectangleRec(hoursInputBox, LIGHTGRAY);

            // Highlights the active input box
            DrawRectangleLinesEx(wageInputBox, 2,
                activeInput == INPUT_WAGE ? BLUE : GRAY);

            DrawRectangleLinesEx(hoursInputBox, 2,
                activeInput == INPUT_HOURS ? BLUE : GRAY);

            // Displays entered values
            DrawText(wageInput[0] == '\0' ? "Enter hourly wage" : wageInput,
                290, 175, 18, DARKGRAY);

            DrawText(hoursInput[0] == '\0' ? "Enter hours worked" : hoursInput,
                290, 265, 18, DARKGRAY);

            // Draws calculate button
            DrawRectangleRec(calculateButton, SKYBLUE);
            DrawText("Calculate", 310, 332, 20, DARKGRAY);

            // Displays calculation result or error message
            if (hasCalculated)
            {
                DrawText(TextFormat("Total Wages: $%.2f", totalWages),
                    275, 400, 24, DARKBLUE);
            }
            else if (calculationError)
            {
                DrawText("Invalid input. Enter a wage and hours greater than zero.",
                    275, 400, 18, RED);
            }
            else
            {
                DrawText("Enter your information and calculate.",
                    275, 400, 18, GRAY);
            }
        }
        else if (currentScreen == SCREEN_EXPENSES)
        {
            DrawText("Expense Management",
                275, 55, 30, DARKGRAY);

            DrawText(TextFormat("Entries: %d/50", expenseCount),
                790, 60, 20, DARKGRAY);

            DrawText("Expense Description", 275, 390, 20, DARKGRAY);

            DrawText("Expense Amount", 650, 390, 20, DARKGRAY);

            DrawText("Action", 842, 390, 20, DARKGRAY);

            // Restricts expense drawing to the visible list area
            BeginScissorMode(
                (int)(offsetX + expenseListArea.x * scale),
                (int)(offsetY + expenseListArea.y * scale),
                (int)(expenseListArea.width* scale),
                (int)(expenseListArea.height* scale)
            );

            for (int i = 0; i < expenseCount; i++)
            {
                int expenseY = 425 + (i * 30) - (int)expenseScroll;

                DrawText(expenses[i].description, 275, expenseY, 20, BLACK);

                DrawText(TextFormat("$%.2f", expenses[i].amount),
                    650, expenseY, 20, BLACK);

                Rectangle button = removeExpenseButton;
                button.y = expenseY;

                DrawRectangleRec(button, LIGHTGRAY);

                DrawText("Remove", (int)button.x + 20,
                    (int)button.y + 4, 16, BLACK);
            }

            EndScissorMode();

            DrawText(TextFormat("Total Expenses: $%.2f", totalExpenses),
                275, 555, 20, DARKGRAY);

            DrawText("Expense Description:", 275, 110, 20, DARKGRAY);
            DrawText("Expense Amount:", 275, 200, 20, DARKGRAY);

            // Draws input boxes
            DrawRectangleRec(expenseDescriptionBox, LIGHTGRAY);
            DrawRectangleRec(expenseAmountBox, LIGHTGRAY);

            // Highlights the active input box
            DrawRectangleLinesEx(expenseDescriptionBox, 2,
                activeInput == INPUT_EXPENSE_DESCRIPTION ? BLUE : GRAY);

            DrawRectangleLinesEx(expenseAmountBox, 2,
                activeInput == INPUT_EXPENSE_AMOUNT ? BLUE : GRAY);

            // Displays entered values
            DrawText(expenseDescription[0] == '\0' ?
                "Enter expense description" : expenseDescription,
                290, 155, 18, DARKGRAY);

            DrawText(expenseAmount[0] == '\0' ?
                "Enter expense amount" : expenseAmount,
                290, 245, 18, DARKGRAY);

            // Draws Add Expense button
            DrawRectangleRec(addExpenseButton, SKYBLUE);
            DrawText("Add Expense", 295, 312, 20, DARKGRAY);

            // Displays expense validation error
            if (expenseError)
            {
                DrawText("Invalid expense. Enter a description and an amount greater than zero.",
                    275, 350, 16, RED);
            }

            // Displays expense capacity message
            if (expenseLimitReached)
            {
                DrawText("Expense limit reached. You can add up to 50 expenses.",
                    275, 350, 16, RED);

                DrawText("Remove an existing expense to add another.",
                    275, 370, 16, RED);
            }
        }
        else if (currentScreen == SCREEN_REPORTS)
        {
            DrawText("Financial Reports",
                275, 55, 30, DARKGRAY);

            // Displays financial report information
            if (hasCalculated)
            {
                double remainingWages = totalWages - totalExpenses;

                DrawText(TextFormat("Total Wages: $%.2f", totalWages),
                    275, 145, 22, DARKBLUE);

                DrawText(TextFormat("Total Expenses: $%.2f", totalExpenses),
                    275, 195, 22, DARKBLUE);

                DrawText(TextFormat("Remaining Wages: $%.2f", remainingWages),
                    275, 245, 22, DARKBLUE);

                // Checks whether expenses are within the available wages
                if (remainingWages > 0.005)
                {
                    DrawText("Status: Within available wages",
                        275, 310, 20, DARKGREEN);
                }
                else if (remainingWages < -0.005)
                {
                    DrawText("Status: Expenses exceeded wages",
                        275, 310, 20, RED);
                }
                else
                {
                    DrawText("Status: All wages used",
                        275, 310, 20, DARKBLUE);
                }
            }
            else
            {
                DrawText("Total Wages: Not calculated",
                    275, 145, 22, GRAY);

                DrawText(TextFormat("Total Expenses: $%.2f", totalExpenses),
                    275, 195, 22, DARKBLUE);

                DrawText("Calculate wages to see your remaining wages and status.",
                    275, 255, 18, GRAY);
            }
        }

        EndMode2D();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}