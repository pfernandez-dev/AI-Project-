/* Pablo Fernandez
   COSC-1320-VO2-C Programming
   AI PROJECT: PersonalWageManager 
   AI Tool: ChatGPT
   Graphical library: Raylib */

/* three main features that the Personal Wage Manager includes: 
   Wage Calculator to calculate wage by multiplying hourly wage and hours worked to act as the budget
   Expenses stores expense description and expense amount for up to 50 entries which can be removed 
   Financial Reports displays reports for total wages, total expenses, remaining wages, and the status */

   /* The Dashboard provides a financial overview of total wages, total expenses, remaining wages, and the current financial status. */
#define _CRT_SECURE_NO_WARNINGS 

/* libraries */
#include "raylib.h" 
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>

/* definitions */

/* identifies which screen from the application is currently being displayed */
typedef enum {
    SCREEN_DASHBOARD,
    SCREEN_WAGES,
    SCREEN_EXPENSES,
    SCREEN_REPORTS
} AppScreen; /* new type name for enum */

/* identifies which input field is currently selected and receving keyboard input from the user */
typedef enum
{
    INPUT_NONE,
    INPUT_WAGE,
    INPUT_HOURS,
    INPUT_EXPENSE_DESCRIPTION,
    INPUT_EXPENSE_AMOUNT
} ActiveInput; /* new type name for enum */

/* groups the expense description and its amount into one record */
typedef struct {
    char description[50];
    double amount;
} Expense; /* new type name for struct */

/* checks whether an expense description contains only whitespace characters, such as spaces or tabs */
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

/* removes whitespace characters from the beginning and end of an expense description but preserves whitespace characters between non-whitespace characters */
void TrimDescription(char* description)
{
    char* start = description; /* pointer start used to initially point to the beginning of the expense description */

    // skips leading whitespace
    while (*start != '\0' && isspace((unsigned char)*start))
    {
        start++;
    }

    // removes leading whitespace
    if (start != description)
    {
        memmove(description, start, strlen(start) + 1); /* memmove() shifts the remaining text to the beginning of the orginal string, ensuring that the null terminator is copied too */
    }

    // removes trailing whitespace
    int length = (int)strlen(description);

    while (length > 0 &&
        isspace((unsigned char)description[length - 1]))
    {
        description[length - 1] = '\0';
        length--;
    }
}

/* saves the added expenses to a file called expenses.txt */
void SaveExpenses(Expense expenses[], int expenseCount)
{
    FILE* file = fopen("expenses.txt", "w"); /* opens file for writing, creating it if necessary, and overwriting existing contents */

    if (file == NULL)
    {
        return;
    }

    for (int i = 0; i < expenseCount; i++)
    {
        fprintf(file, "%s\t%.2f\n",
            expenses[i].description, expenses[i].amount);
    }

    fclose(file); /* closes file */
}

/* reads saved expenses from expenses.txt, if any, to check whether each entry is valid, skipping invalid entries, and loading valid entries into the expense array */
int LoadExpenses(Expense expenses[])
{
    FILE* file = fopen("expenses.txt", "r"); /* opens file for reading */

    /* returns 0 to indicate that no expenses were loaded if the file does not exist or cannot be opened */
    if (file == NULL)
    {
        return 0;
    }

    int expenseCount = 0;

    /* temporary variables used to read and validate expense records */
    char description[50];
    double amount;
    char line[100];

    /* reads expense records from the file until reaching the maximum capacity or reaching the end of the file */
    while (expenseCount < 50 &&
        fgets(line, sizeof(line), file) != NULL)
    {

        /* skips expense records that exceed the available temporary line buffer */
        if (strchr(line, '\n') == NULL)
        {
            int nextCharacter = fgetc(file);

            if (nextCharacter != EOF)
            {
                while (nextCharacter != '\n' && nextCharacter != EOF)
                {
                    nextCharacter = fgetc(file);
                }

                continue;
            }
        }

        /* finds the tab separator between the expense description and amount in the saved file */
        char* separator = strchr(line, '\t');

        if (separator == NULL)
        {
            continue;
        }

        *separator = '\0';

        /* checks the description length before copying it into the temporary array */
        if (strlen(line) >= sizeof(description))
        {
            continue;
        }

        strcpy(description, line);

        /* converts the expense amount from text into a double value */
        char* amountText = separator + 1;

        char* endPointer;

        amount = strtod(amountText, &endPointer);

        /* checks that the expense amount contains no more than two decimal places */
        char* decimalPoint = strchr(amountText, '.');

        if (decimalPoint != NULL)
        {
            int decimalCount = 0;
            char* decimalDigit = decimalPoint + 1;

            while (decimalDigit < endPointer &&
                isdigit((unsigned char)*decimalDigit))
            {
                decimalCount++; /* moves through the string to examine each digit after the decimal point */
                decimalDigit++; /* keeps track of how many digits have been examined */
            }

            if (decimalCount > 2)
            {
                continue;
            }
        }

        /* skips trailing whitespace and rejects amounts containing invalid characters */
        while (isspace((unsigned char)*endPointer))
        {
            endPointer++;
        }

        if (endPointer == amountText || *endPointer != '\0')
        {
            continue;
        }

        /* trims and validates the expense description and amount before loading the record */
        TrimDescription(description);

        if (IsDescriptionEmpty(description) ||
            amount <= 0 || !isfinite(amount))
        {
            continue;
        }

        /* stores the validated expense in the array and increments the expense counter */
        strcpy(expenses[expenseCount].description, description);
        expenses[expenseCount].amount = amount;

        expenseCount++;
    }

    fclose(file); /* closes file */

    return expenseCount;
}

/* saves the added wages to a file called wages.txt */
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

/* reads saved wages values from wages.txt, if any, to check whether they are valid or not, storing valid values that agree with the saved total from the calculation */
bool LoadWages(double* hourlyWage, double* hoursWorked, double* totalWages)
{
    FILE* file = fopen("wages.txt", "r");

    if (file == NULL)
    {
        return false;
    }

    double loadedHourlyWage;
    double loadedHoursWorked;
    double loadedTotalWages;

    int result = fscanf(file, "%lf\n%lf\n%lf",
        &loadedHourlyWage, &loadedHoursWorked, &loadedTotalWages);

    fclose(file);

    if (result != 3)
    {
        return false;
    }

    if (loadedHourlyWage <= 0 ||
        loadedHoursWorked <= 0 ||
        loadedTotalWages <= 0 ||
        !isfinite(loadedHourlyWage) ||
        !isfinite(loadedHoursWorked) ||
        !isfinite(loadedTotalWages))
    {
        return false;
    }

    double calculatedWages = loadedHourlyWage * loadedHoursWorked;

    if (!isfinite(calculatedWages) ||
        fabs(loadedTotalWages - calculatedWages) > 0.005)
    {
        return false;
    }

    *hourlyWage = loadedHourlyWage;
    *hoursWorked = loadedHoursWorked;
    *totalWages = loadedTotalWages;

    return true;
}

/* Draws navigation buttons and changes their appearance based on selection or mouse hover */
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
    /* initializes the application window, frame rate, and interface elements */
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

    /* loads previously saved wage and expense information when the application starts */
    hasCalculated = LoadWages(&hourlyWage, &hoursWorked, &totalWages);

    Expense expenses[50];
    int expenseCount = LoadExpenses(expenses);
    double totalExpenses = 0.0;

    float expenseScroll = 0.0f;
    float maxExpenseScroll = 0.0f;

    bool running = true;

    while (running && !WindowShouldClose())
    {
        /* calculates the interface scaling and offsets based on the current window dimensions */
        float scaleX = (float)GetScreenWidth() / 1000.0f;
        float scaleY = (float)GetScreenHeight() / 600.0f;
        float scale = (scaleX < scaleY) ? scaleX : scaleY;

        float offsetX = (GetScreenWidth() - 1000.0f * scale) / 2.0f;
        float offsetY = (GetScreenHeight() - 600.0f * scale) / 2.0f;

        if (IsKeyPressed(KEY_F11))
        {
            ToggleFullscreen();
        }

        /* converts mouse coordinates to match the scaled application interface */
        Vector2 mousePosition = GetMousePosition();

        mousePosition.x = (mousePosition.x - offsetX) / scale;
        mousePosition.y = (mousePosition.y - offsetY) / scale;

        /* handles navigation button clicks */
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

        /* handles wage calculator input */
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
                    /* validates the wage inputs, calculates total wages, and saves the result */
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

        /* handles expense input selection */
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

        /* handles expense keyboard input */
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

                    /* accepts printable characters for the description */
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
                    /* accepts numbers and one decimal point for the amount */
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

        /* handles Add Expense button click */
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

                /* validates the expense information, adds the expense to the array, and saves the updated list */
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

        /* handles Remove Expense button click */
        if (currentScreen == SCREEN_EXPENSES &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(mousePosition, expenseListArea))
        {

            /* removes the selected expense, shifts the remaining entries, and saves the updated list */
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

        /* calculates total expenses */
        totalExpenses = 0.0;

        for (int i = 0; i < expenseCount; i++)
        {
            totalExpenses += expenses[i].amount;
        }

        /* calculates the maximum expense scrolling distance */
        maxExpenseScroll = (expenseCount * 30) - 130;

        if (maxExpenseScroll < 0)
        {
            maxExpenseScroll = 0;
        }

        /* handles expense list scrolling */
        if (currentScreen == SCREEN_EXPENSES &&
            CheckCollisionPointRec(mousePosition, expenseListArea))
        {
            expenseScroll -= GetMouseWheelMove() * 30;
        }

        /* keeps scrolling within the allowed range */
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

        /* draws sidebar that will provide the name of the application, and the four navigation buttons */
        DrawRectangle(0, 0, 220, 600,
            (Color) {
            35, 45, 60, 255
        });

        DrawText("PERSONAL", 20, 35, 20, RAYWHITE);
        DrawText("WAGE MANAGER", 20, 60, 20, RAYWHITE);

        // draws navigation buttons
        DrawNavigationButton(dashboardButton, "Dashboard",
            currentScreen == SCREEN_DASHBOARD, mousePosition);

        DrawNavigationButton(wagesButton, "Wage Calculator",
            currentScreen == SCREEN_WAGES, mousePosition);

        DrawNavigationButton(expensesButton, "Expenses",
            currentScreen == SCREEN_EXPENSES, mousePosition);

        DrawNavigationButton(reportsButton, "Financial Reports",
            currentScreen == SCREEN_REPORTS, mousePosition);

        /* draws main content panel */
        DrawRectangle(245, 20, 735, 560, RAYWHITE);

        /* displays the selected screen */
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

            /* draws input boxes */
            DrawRectangleRec(wageInputBox, LIGHTGRAY);
            DrawRectangleRec(hoursInputBox, LIGHTGRAY);

            /* highlights the active input box */
            DrawRectangleLinesEx(wageInputBox, 2,
                activeInput == INPUT_WAGE ? BLUE : GRAY);

            DrawRectangleLinesEx(hoursInputBox, 2,
                activeInput == INPUT_HOURS ? BLUE : GRAY);

            /* displays entered values */
            DrawText(wageInput[0] == '\0' ? "Enter hourly wage" : wageInput,
                290, 175, 18, DARKGRAY);

            DrawText(hoursInput[0] == '\0' ? "Enter hours worked" : hoursInput,
                290, 265, 18, DARKGRAY);

            /* draws calculate button */
            DrawRectangleRec(calculateButton, SKYBLUE);
            DrawText("Calculate", 310, 332, 20, DARKGRAY);

            /* displays calculation result or error message */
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

            /* restricts expense drawing to the visible list area */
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

            /* draws input boxes */
            DrawRectangleRec(expenseDescriptionBox, LIGHTGRAY);
            DrawRectangleRec(expenseAmountBox, LIGHTGRAY);

            /* highlights the active input box */
            DrawRectangleLinesEx(expenseDescriptionBox, 2,
                activeInput == INPUT_EXPENSE_DESCRIPTION ? BLUE : GRAY);

            DrawRectangleLinesEx(expenseAmountBox, 2,
                activeInput == INPUT_EXPENSE_AMOUNT ? BLUE : GRAY);

            /* displays entered values */
            DrawText(expenseDescription[0] == '\0' ?
                "Enter expense description" : expenseDescription,
                290, 155, 18, DARKGRAY);

            DrawText(expenseAmount[0] == '\0' ?
                "Enter expense amount" : expenseAmount,
                290, 245, 18, DARKGRAY);

            /* draws Add Expense button */
            DrawRectangleRec(addExpenseButton, SKYBLUE);
            DrawText("Add Expense", 295, 312, 20, DARKGRAY);

            /* displays expense validation error */
            if (expenseError)
            {
                DrawText("Invalid expense. Enter a description and an amount greater than zero.",
                    275, 350, 16, RED);
            }

            /* displays expense capacity message */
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

            /* displays financial report information */
            if (hasCalculated)
            {
                double remainingWages = totalWages - totalExpenses;

                DrawText(TextFormat("Total Wages: $%.2f", totalWages),
                    275, 145, 22, DARKBLUE);

                DrawText(TextFormat("Total Expenses: $%.2f", totalExpenses),
                    275, 195, 22, DARKBLUE);

                DrawText(TextFormat("Remaining Wages: $%.2f", remainingWages),
                    275, 245, 22, DARKBLUE);

                /* checks whether expenses are within the available wages */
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

    CloseWindow(); /* closes the Raylib window and releases its resources */

    return 0; /* indicates successful termination */
}