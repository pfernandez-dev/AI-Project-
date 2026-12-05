/* Pablo Fernandez 
   COSC-1320-VO2-C Programming
   AI PROJECT: PersonalWageManager */

/* AI and Tools: ChatGPT, Raylib 
   ChatGPT will be the AI assistant I work with to make the application possible based on what I intend the application to include in regards to the 3 required features 
   Raylib is traditionally a gaming library but can also be used as a graphical application which can support the financing application I intend of achieving */

#include "raylib.h"
#include <stdlib.h>
#include <string.h>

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
    INPUT_HOURS
} ActiveInput;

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

    char wageInput[16] = "";
    char hoursInput[16] = "";

    ActiveInput activeInput = INPUT_NONE;

    double totalWages = 0.0;
    bool hasCalculated = false;

    bool running = true;

    while (running && !WindowShouldClose())
    {
        Vector2 mousePosition = GetMousePosition();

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
                    if (wageInput[0] != '\0' && hoursInput[0] != '\0')
                    {
                        double hourlyWage = atof(wageInput);
                        double hoursWorked = atof(hoursInput);

                        totalWages = hourlyWage * hoursWorked;
                        hasCalculated = true;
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

                    if ((character >= '0' && character <= '9') &&
                        length < 15)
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

        BeginDrawing();

        ClearBackground((Color) { 240, 243, 248, 255 });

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

        // draws main content panel
        DrawRectangle(245, 20, 735, 560, RAYWHITE);

        // displays the selected screen
        if (currentScreen == SCREEN_DASHBOARD)
        {
            DrawText("Dashboard", 275, 55, 30, DARKGRAY);
            DrawText("Welcome to Personal Wage Manager!",
                275, 110, 20, DARKGRAY);

            DrawText("Select a feature from the menu.",
                275, 155, 18, GRAY);
        }
        else if (currentScreen == SCREEN_WAGES)
        {
            DrawText("Wage Calculator", 275, 55, 30, DARKGRAY);

            DrawText("Hourly Wage:", 275, 130, 20, DARKGRAY);
            DrawText("Hours Worked:", 275, 220, 20, DARKGRAY);

            // draws input boxes
            DrawRectangleRec(wageInputBox, LIGHTGRAY);
            DrawRectangleRec(hoursInputBox, LIGHTGRAY);

            // highlights the active input box
            DrawRectangleLinesEx(wageInputBox, 2,
                activeInput == INPUT_WAGE ? BLUE : GRAY);

            DrawRectangleLinesEx(hoursInputBox, 2,
                activeInput == INPUT_HOURS ? BLUE : GRAY);

            // displays entered values
            DrawText(wageInput[0] == '\0' ? "Enter hourly wage" : wageInput,
                290, 175, 18, DARKGRAY);

            DrawText(hoursInput[0] == '\0' ? "Enter hours worked" : hoursInput,
                290, 265, 18, DARKGRAY);

            // draws calculate button
            DrawRectangleRec(calculateButton, SKYBLUE);
            DrawText("Calculate", 310, 332, 20, DARKGRAY);

            // displays calculation result
            if (hasCalculated)
            {
                DrawText(TextFormat("Total Wages: $%.2f", totalWages),
                    275, 400, 24, DARKBLUE);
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

            DrawText("Expense features will be added here.",
                275, 110, 18, GRAY);
        }
        else if (currentScreen == SCREEN_REPORTS)
        {
            DrawText("Financial Reports",
                275, 55, 30, DARKGRAY);

            DrawText("Financial reports will be added here.",
                275, 110, 18, GRAY);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}