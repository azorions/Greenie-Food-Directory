/****************************************************************************** 
    This is to certify that this project is my own work, based on my personal 
    efforts in studying and applying the concepts learned.  I have constructed  
    the functions and their respective algorithms and corresponding code by  
    myself.  The program was run, tested, and debugged by my own efforts.  I  
    further certify that I have not copied in part or whole or otherwise  
    plagiarized the work of other students and/or persons. 
 
    <REYES, Ivan Kenneth C.> - <12486752> - <S26> 
******************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
#include "interface.h"
#define MAX_MAINCHOICE 3               // Number of main screen options (e.g., User Mode, About, Exit)
#define MAX_ADMINCHOICE 4              // Number of admin screen options (e.g. Add, Edit, Delete)
#define MAX_LOCATIONCHOICES 4          // Preset location choices
#define MAX_SERVINGCHOICES 3           // Dine-in, Take-out, Delivery
#define MAX_PAYMENTCHOICES 2           // Cash, E-Cash
#define MAX_FOODCATERGORYCHOICES 8     // Food category options (e.g., Filipino, Chinese, Japanese...)
#define MAX_PRICERANGECHOICES 3        // Low, Medium, High price brackets
#define MAX_POPULARITEMS 5             // Max number of food items per establishment
#define MAX_ENTRIES 50                 // Max number of food establishments in the system

// Define types for short strings
typedef char string50[51];
typedef char string11[12];

// Struct to store one food establishment’s details
typedef struct foodEstablishmentTag
{
    string50 sName;
    string50 sLocation;
    string11 sContactNumber;
    string11 sServingMode;
    string11 sPaymentOptions;
    string11 sFoodCatergory;
    string11 sPriceRange;
    string50 sFoodItems[5];            // Up to 5 popular food items
    int nFoodItems;                    // Actual number of food items entered
} foodEstablishmentType;


// Display main menu "tabs" (Home, Search, Exit) based on highlighted selection
void displayMainScreenChoices(int n)
{
    if (n == 0) // Highlight User Mode tab
    {
        // Large ASCII art title for User Mode
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m    ██╗    ██╗   ██╗███████╗███████╗██████╗      ███╗   ███╗ ██████╗ ██████╗ ███████╗    ██╗    \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m   ██╔╝    ██║   ██║██╔════╝██╔════╝██╔══██╗     ████╗ ████║██╔═══██╗██╔══██╗██╔════╝    ╚██╗   \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m  ██╔╝     ██║   ██║███████╗█████╗  ██████╔╝     ██╔████╔██║██║   ██║██║  ██║█████╗       ╚██╗  \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m  ╚██╗     ██║   ██║╚════██║██╔══╝  ██╔══██╗     ██║╚██╔╝██║██║   ██║██║  ██║██╔══╝       ██╔╝  \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m   ╚██╗    ╚██████╔╝███████║███████╗██║  ██║     ██║ ╚═╝ ██║╚██████╔╝██████╔╝███████╗    ██╔╝   \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m    ╚═╝     ╚═════╝ ╚══════╝╚══════╝╚═╝  ╚═╝     ╚═╝     ╚═╝ ╚═════╝ ╚═════╝ ╚══════╝    ╚═╝    \033[1;30m█   █\033[0m  \n");
    }
    else if (n == 1) // Highlight About tab
    {
        // Large ASCII art title for About
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                    ██╗     █████╗ ██████╗  ██████╗ ██╗   ██╗████████╗   ██╗                    \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                   ██╔╝    ██╔══██╗██╔══██╗██╔═══██╗██║   ██║╚══██╔══╝    ╚██╗                  \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                  ██╔╝     ███████║██████╔╝██║   ██║██║   ██║   ██║        ╚██╗                 \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                  ╚██╗     ██╔══██║██╔══██╗██║   ██║██║   ██║   ██║        ██╔╝                 \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                   ╚██╗    ██║  ██║██████╔╝╚██████╔╝╚██████╔╝   ██║       ██╔╝                  \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                    ╚═╝    ╚═╝  ╚═╝╚═════╝  ╚═════╝  ╚═════╝    ╚═╝       ╚═╝                   \033[1;30m█   █\033[0m  \n");    
    }
    else if (n == 2) // Highlight Exit tab
    {
        // Large ASCII art title for Exit
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                           ██╗    ███████╗██╗  ██╗██╗████████╗    ██╗                           \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                          ██╔╝    ██╔════╝╚██╗██╔╝██║╚══██╔══╝    ╚██╗                          \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                         ██╔╝     █████╗   ╚███╔╝ ██║   ██║        ╚██╗                         \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                         ╚██╗     ██╔══╝   ██╔██╗ ██║   ██║        ██╔╝                         \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                          ╚██╗    ███████╗██╔╝ ██╗██║   ██║       ██╔╝                          \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                           ╚═╝    ╚══════╝╚═╝  ╚═╝╚═╝   ╚═╝       ╚═╝                           \033[1;30m█   █\033[0m  \n");
    }
}

void displayAdminScreenChoices(int n)
{
    if (n == 0) // Highlight Add Entry
    {
        // Large ASCII art title for Add Entry
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                             ██╗     █████╗ ██████╗ ██████╗     ██╗                             \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                            ██╔╝    ██╔══██╗██╔══██╗██╔══██╗    ╚██╗                            \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                           ██╔╝     ███████║██║  ██║██║  ██║     ╚██╗                           \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                           ╚██╗     ██╔══██║██║  ██║██║  ██║     ██╔╝                           \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                            ╚██╗    ██║  ██║██████╔╝██████╔╝    ██╔╝                            \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                             ╚═╝    ╚═╝  ╚═╝╚═════╝ ╚═════╝     ╚═╝                             \033[1;30m█   █\033[0m  \n");

        
    }
    else if (n == 1) // Highlight Edit Entry
    {
         // Large ASCII art title for Edit Entry
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                           ██╗    ███████╗██████╗ ██╗████████╗    ██╗                           \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                          ██╔╝    ██╔════╝██╔══██╗██║╚══██╔══╝    ╚██╗                          \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                         ██╔╝     █████╗  ██║  ██║██║   ██║        ╚██╗                         \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                         ╚██╗     ██╔══╝  ██║  ██║██║   ██║        ██╔╝                         \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                          ╚██╗    ███████╗██████╔╝██║   ██║       ██╔╝                          \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                           ╚═╝    ╚══════╝╚═════╝ ╚═╝   ╚═╝       ╚═╝                           \033[1;30m█   █\033[0m  \n");    
    }
    else if (n == 2) // Highlight Delete Entry
    {
         // Large ASCII art title for Delete Entry
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                 ██╗    ██████╗ ███████╗██╗     ███████╗████████╗███████╗    ██╗                \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                ██╔╝    ██╔══██╗██╔════╝██║     ██╔════╝╚══██╔══╝██╔════╝    ╚██╗               \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m               ██╔╝     ██║  ██║█████╗  ██║     █████╗     ██║   █████╗       ╚██╗              \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m               ╚██╗     ██║  ██║██╔══╝  ██║     ██╔══╝     ██║   ██╔══╝       ██╔╝              \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                ╚██╗    ██████╔╝███████╗███████╗███████╗   ██║   ███████╗    ██╔╝               \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                 ╚═╝    ╚═════╝ ╚══════╝╚══════╝╚══════╝   ╚═╝   ╚══════╝    ╚═╝                \033[1;30m█   █\033[0m  \n");
    }
    else if (n == 3) // Highlight Back to Main Menu
    {
        // Large ASCII art title for Back
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                         ██╗    ██████╗  █████╗  ██████╗██╗  ██╗    ██╗                         \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                        ██╔╝    ██╔══██╗██╔══██╗██╔════╝██║ ██╔╝    ╚██╗                        \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                       ██╔╝     ██████╔╝███████║██║     █████╔╝      ╚██╗                       \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                       ╚██╗     ██╔══██╗██╔══██║██║     ██╔═██╗      ██╔╝                       \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                        ╚██╗    ██████╔╝██║  ██║╚██████╗██║  ██╗    ██╔╝                        \033[1;30m█   █\033[0m  \n");
        printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                         ╚═╝    ╚═════╝ ╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝    ╚═╝                         \033[1;30m█   █\033[0m  \n");
    }
}


void displayMainScreen (int nSelectedOption1) // Display Main Menu Screen
{
    system("cls");
    printf("\n\n\n\n\n\n\n");
    printf("\t\t\t\t\t\t\033[1;30m        ▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄  \n");
    printf("\t\t\t\t\t\t\033[1;30m       █                                                                                                      █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   ▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █ \n"); 
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m   ██████╗ ██████╗ ███████╗███████╗███╗   ██╗██╗███████╗    ███████╗ ██████╗  ██████╗ ██████╗   \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m  ██╔════╝ ██╔══██╗██╔════╝██╔════╝████╗  ██║██║██╔════╝    ██╔════╝██╔═══██╗██╔═══██╗██╔══██╗  \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m  ██║  ███╗██████╔╝█████╗  █████╗  ██╔██╗ ██║██║█████╗      █████╗  ██║   ██║██║   ██║██║  ██║  \033[1;30m█   █\033[0m \n");  
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m  ██║   ██║██╔══██╗██╔══╝  ██╔══╝  ██║╚██╗██║██║██╔══╝      ██╔══╝  ██║   ██║██║   ██║██║  ██║  \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m  ╚██████╔╝██║  ██║███████╗███████╗██║ ╚████║██║███████╗    ██║     ╚██████╔╝╚██████╔╝██████╔╝  \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m   ╚═════╝ ╚═╝  ╚═╝╚══════╝╚══════╝╚═╝  ╚═══╝╚═╝╚══════╝    ╚═╝      ╚═════╝  ╚═════╝ ╚═════╝   \033[1;30m█   █\033[0m \n"); 
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m              ██████╗ ██╗██████╗ ███████╗ ██████╗████████╗ ██████╗ ██████╗ ██╗   ██╗            \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m              ██╔══██╗██║██╔══██╗██╔════╝██╔════╝╚══██╔══╝██╔═══██╗██╔══██╗╚██╗ ██╔╝            \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m              ██║  ██║██║██████╔╝█████╗  ██║        ██║   ██║   ██║██████╔╝ ╚████╔╝             \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m              ██║  ██║██║██╔══██╗██╔══╝  ██║        ██║   ██║   ██║██╔══██╗  ╚██╔╝              \033[1;30m█   █\033[0m \n");  
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m              ██████╔╝██║██║  ██║███████╗╚██████╗   ██║   ╚██████╔╝██║  ██║   ██║               \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m              ╚═════╝ ╚═╝╚═╝  ╚═╝╚══════╝ ╚═════╝   ╚═╝    ╚═════╝ ╚═╝  ╚═╝   ╚═╝               \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    displayMainScreenChoices(nSelectedOption1); // Display Selected Option (User Mode, About, Exit)
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                   Use \033[1;33mLEFT/RIGHT\033[0m arrow keys to navigate, Use \033[1;33mENTER\033[0m to select.                  \033[1;30m█   █\033[0m   \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                                  ~ Press \033[1;33mEsc\033[0m for Admin Mode ~                                  \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█   █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █                                                                                                        █ \n");
    printf("\t\t\t\t\t\t\033[1;30m       █▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█  \n");
    printf("\t\t\t\t\t\t\033[1;30m             █▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█\033[0m \n");
}

void displayAdminScreen (int nSelectedOption2) // Display Admin Mode Screen
{
    system("cls");
    printf("\n\n\n\n\n\n\n");
    printf("\t\t\t\t\t\t\033[1;30m        ▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄  \n");
    printf("\t\t\t\t\t\t\033[1;30m       █                                                                                                      █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   ▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █ \n"); 
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m          █████╗ ██████╗ ███╗   ███╗██╗███╗   ██╗    ███╗   ███╗ ██████╗ ██████╗ ███████╗       \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m         ██╔══██╗██╔══██╗████╗ ████║██║████╗  ██║    ████╗ ████║██╔═══██╗██╔══██╗██╔════╝       \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m         ███████║██║  ██║██╔████╔██║██║██╔██╗ ██║    ██╔████╔██║██║   ██║██║  ██║█████╗         \033[1;30m█   █\033[0m \n");  
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m         ██╔══██║██║  ██║██║╚██╔╝██║██║██║╚██╗██║    ██║╚██╔╝██║██║   ██║██║  ██║██╔══╝         \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m         ██║  ██║██████╔╝██║ ╚═╝ ██║██║██║ ╚████║    ██║ ╚═╝ ██║╚██████╔╝██████╔╝███████╗       \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m         ╚═╝  ╚═╝╚═════╝ ╚═╝     ╚═╝╚═╝╚═╝  ╚═══╝    ╚═╝     ╚═╝ ╚═════╝ ╚═════╝ ╚══════╝       \033[1;30m█   █\033[0m \n"); 
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    displayAdminScreenChoices(nSelectedOption2); // Display Selected Option (Add, Edit, Delete, Back)
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                   Use \033[1;33mLEFT/RIGHT\033[0m arrow keys to navigate, Use \033[1;33mENTER\033[0m to select.                  \033[1;30m█   █\033[0m   \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█   █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █                                                                                                        █ \n");
    printf("\t\t\t\t\t\t\033[1;30m       █▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█  \n");
    printf("\t\t\t\t\t\t\033[1;30m             █▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█\033[0m \n");
}

void displayAboutScreen () // Display Program Content
{
    system("cls");
    printf("\n\n\n\n\n\n\n");
    printf("\t\t\t\t\t\t\033[1;30m        ▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄  \n");
    printf("\t\t\t\t\t\t\033[1;30m       █                                                                                                      █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   ▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █                                                                                                █   █ \n"); 
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m          █████╗ ██████╗  ██████╗ ██╗   ██╗████████╗    ██████╗  █████╗  ██████╗ ███████╗       \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m         ██╔══██╗██╔══██╗██╔═══██╗██║   ██║╚══██╔══╝    ██╔══██╗██╔══██╗██╔════╝ ██╔════╝       \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m         ███████║██████╔╝██║   ██║██║   ██║   ██║       ██████╔╝███████║██║  ███╗█████╗         \033[1;30m█   █\033[0m \n");  
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m         ██╔══██║██╔══██╗██║   ██║██║   ██║   ██║       ██╔═══╝ ██╔══██║██║   ██║██╔══╝         \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m         ██║  ██║██████╔╝╚██████╔╝╚██████╔╝   ██║       ██║     ██║  ██║╚██████╔╝███████╗       \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m         ╚═╝  ╚═╝╚═════╝  ╚═════╝  ╚═════╝    ╚═╝       ╚═╝     ╚═╝  ╚═╝ ╚═════╝ ╚══════╝       \033[1;30m█   █\033[0m \n"); 
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                                                                                                \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                                           \033[1;33mADMIN MODE\033[0m                                           \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                → The admin mode is where the user will enter the information on                \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                  food establishment. The information to be entered is as follows               \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                              o Name of Food Stall / Establishment                              \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                              o Location                                                        \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                              o Contact Number                                                  \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                              o Serving Mode                                                    \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                              o Payment Options                                                 \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                              o Food Category                                                   \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                              o Price Range                                                     \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                              o Popular Food Items (Max of 5)                                   \033[1;30m█   █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                → The admin can add, edit, or delete entries.                                   \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                                                                                                \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                                            \033[1;33mUSER MODE\033[0m                                           \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                → The user will be able to search for a food establishment based on             \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                  simple or multiple criteria. Once the criteria are provided, the              \033[1;30m█   █\033[0m \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                  program will display the results in tabular form.                             \033[1;30m█   █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                                                                                                \033[1;30m█   █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █\033[0m                                    Press Any Key to Continue.                                  \033[1;30m█   █\033[0m   \n");
    printf("\t\t\t\t\t\t\033[1;30m      █   █▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█   █ \n");
    printf("\t\t\t\t\t\t\033[1;30m      █                                                                                                        █ \n");
    printf("\t\t\t\t\t\t\033[1;30m       █▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█  \n");
    printf("\t\t\t\t\t\t\033[1;30m             █▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█\033[0m \n");
}

void displayLoadSuccess()
{
    system("cls");
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\t\t\t\t\t\t             ██╗      ██████╗  █████╗ ██████╗     ███████╗██╗   ██╗ ██████╗ ██████╗███████╗███████╗███████╗                       \n");
    printf("\t\t\t\t\t\t             ██║     ██╔═══██╗██╔══██╗██╔══██╗    ██╔════╝██║   ██║██╔════╝██╔════╝██╔════╝██╔════╝██╔════╝                     \n");
    printf("\t\t\t\t\t\t             ██║     ██║   ██║███████║██║  ██║    ███████╗██║   ██║██║     ██║     █████╗  ███████╗███████╗                     \n");  
    printf("\t\t\t\t\t\t             ██║     ██║   ██║██╔══██║██║  ██║    ╚════██║██║   ██║██║     ██║     ██╔══╝  ╚════██║╚════██║                     \n");
    printf("\t\t\t\t\t\t             ███████╗╚██████╔╝██║  ██║██████╔╝    ███████║╚██████╔╝╚██████╗╚██████╗███████╗███████║███████║                     \n");
    printf("\t\t\t\t\t\t             ╚══════╝ ╚═════╝ ╚═╝  ╚═╝╚═════╝     ╚══════╝ ╚═════╝  ╚═════╝ ╚═════╝╚══════╝╚══════╝╚══════╝                    \n\n"); 
}

void displayLoadFailed()
{
    system("cls");
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\t\t\t\t\t\t                   ██╗      ██████╗  █████╗ ██████╗     ███████╗ █████╗ ██╗██╗     ███████╗██████╗                       \n");
    printf("\t\t\t\t\t\t                   ██║     ██╔═══██╗██╔══██╗██╔══██╗    ██╔════╝██╔══██╗██║██║     ██╔════╝██╔══██╗                     \n");
    printf("\t\t\t\t\t\t                   ██║     ██║   ██║███████║██║  ██║    █████╗  ███████║██║██║     █████╗  ██║  ██║                     \n");  
    printf("\t\t\t\t\t\t                   ██║     ██║   ██║██╔══██║██║  ██║    ██╔══╝  ██╔══██║██║██║     ██╔══╝  ██║  ██║                     \n");
    printf("\t\t\t\t\t\t                   ███████╗╚██████╔╝██║  ██║██████╔╝    ██║     ██║  ██║██║███████╗███████╗██████╔╝                     \n");
    printf("\t\t\t\t\t\t                   ╚══════╝ ╚═════╝ ╚═╝  ╚═╝╚═════╝     ╚═╝     ╚═╝  ╚═╝╚═╝╚══════╝╚══════╝╚═════╝                    \n\n"); 
}

void displaySaveSuccess()
{
    system("cls");
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\t\t\t\t\t\t             ███████╗ █████╗ ██╗   ██╗███████╗    ███████╗██╗   ██╗ ██████╗ ██████╗███████╗███████╗███████╗                       \n");
    printf("\t\t\t\t\t\t             ██╔════╝██╔══██╗██║   ██║██╔════╝    ██╔════╝██║   ██║██╔════╝██╔════╝██╔════╝██╔════╝██╔════╝                    \n");
    printf("\t\t\t\t\t\t             ███████╗███████║██║   ██║█████╗      ███████╗██║   ██║██║     ██║     █████╗  ███████╗███████╗                     \n");  
    printf("\t\t\t\t\t\t             ╚════██║██╔══██║╚██╗ ██╔╝██╔══╝      ╚════██║██║   ██║██║     ██║     ██╔══╝  ╚════██║╚════██║                     \n");
    printf("\t\t\t\t\t\t             ███████║██║  ██║ ╚████╔╝ ███████╗    ███████║╚██████╔╝╚██████╗╚██████╗███████╗███████║███████║                     \n");
    printf("\t\t\t\t\t\t             ╚══════╝╚═╝  ╚═╝  ╚═══╝  ╚══════╝    ╚══════╝ ╚═════╝  ╚═════╝ ╚═════╝╚══════╝╚══════╝╚══════╝                    \n\n"); 
}

void displaySaveFailed()
{
    system("cls");
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\t\t\t\t\t\t                   ███████╗ █████╗ ██╗   ██╗███████╗    ███████╗ █████╗ ██╗██╗     ███████╗██████╗                       \n");
    printf("\t\t\t\t\t\t                   ██╔════╝██╔══██╗██║   ██║██╔════╝    ██╔════╝██╔══██╗██║██║     ██╔════╝██╔══██╗                     \n");
    printf("\t\t\t\t\t\t                   ███████╗███████║██║   ██║█████╗      █████╗  ███████║██║██║     █████╗  ██║  ██║                     \n");  
    printf("\t\t\t\t\t\t                   ╚════██║██╔══██║╚██╗ ██╔╝██╔══╝      ██╔══╝  ██╔══██║██║██║     ██╔══╝  ██║  ██║                     \n");
    printf("\t\t\t\t\t\t                   ███████║██║  ██║ ╚████╔╝ ███████╗    ██║     ██║  ██║██║███████╗███████╗██████╔╝                     \n");
    printf("\t\t\t\t\t\t                   ╚══════╝╚═╝  ╚═╝  ╚═══╝  ╚══════╝    ╚═╝     ╚═╝  ╚═╝╚═╝╚══════╝╚══════╝╚═════╝                    \n\n"); 
}

void delayOneSecond() 
{
    #ifdef _WIN32
        Sleep(1000);
    #else
        sleep(1);
    #endif
}

int nameIsFound(foodEstablishmentType* directory, string50 sName, int nEntryCount) // Checks if Name of Establishment
{
    int i;
    for (i = 0; i < nEntryCount; i++)
    {
        if (strcmp(directory[i].sName, sName) == 0)
            return 1; // Name already exists
    }
    return 0; // Name not found
}

void loadFromTextFile(foodEstablishmentType directory[], int *nEntryCount) {
    FILE *fp = fopen("foodEstablishments.txt", "r");
    if (fp == NULL) {
        displayLoadFailed();
        delayOneSecond();
        return;
    } else 
    {
        fscanf(fp, "%d\n", nEntryCount); // Read number of entries

        for (int i = 0; i < *nEntryCount; i++) {
            fgets(directory[i].sName, sizeof(string50), fp);
            fgets(directory[i].sLocation, sizeof(string50), fp);
            fgets(directory[i].sContactNumber, sizeof(string11), fp);
            fgets(directory[i].sServingMode, sizeof(string11), fp);
            fgets(directory[i].sPaymentOptions, sizeof(string11), fp);
            fgets(directory[i].sFoodCatergory, sizeof(string11), fp);
            fgets(directory[i].sPriceRange, sizeof(string11), fp);

            // Remove trailing newlines from all string fields
            directory[i].sName[strcspn(directory[i].sName, "\n")] = '\0';
            directory[i].sLocation[strcspn(directory[i].sLocation, "\n")] = '\0';
            directory[i].sContactNumber[strcspn(directory[i].sContactNumber, "\n")] = '\0';
            directory[i].sServingMode[strcspn(directory[i].sServingMode, "\n")] = '\0';
            directory[i].sPaymentOptions[strcspn(directory[i].sPaymentOptions, "\n")] = '\0';
            directory[i].sFoodCatergory[strcspn(directory[i].sFoodCatergory, "\n")] = '\0';
            directory[i].sPriceRange[strcspn(directory[i].sPriceRange, "\n")] = '\0';

            fscanf(fp, "%d\n", &directory[i].nFoodItems);
            for (int j = 0; j < directory[i].nFoodItems; j++) {
                fgets(directory[i].sFoodItems[j], sizeof(string50), fp);
                directory[i].sFoodItems[j][strcspn(directory[i].sFoodItems[j], "\n")] = '\0'; // Remove newline
            }
    }
    displayLoadSuccess();
    delayOneSecond();
    fclose(fp);
    }
}

void saveToTextFile(foodEstablishmentType directory[], int nEntryCount) {
    FILE *fp = fopen("foodEstablishments.txt", "w");

    fprintf(fp, "%d\n", nEntryCount); // First line: number of entries

    for (int i = 0; i < nEntryCount; i++) {
        fprintf(fp, "%s\n", directory[i].sName);
        fprintf(fp, "%s\n", directory[i].sLocation);
        fprintf(fp, "%s\n", directory[i].sContactNumber);
        fprintf(fp, "%s\n", directory[i].sServingMode);
        fprintf(fp, "%s\n", directory[i].sPaymentOptions);
        fprintf(fp, "%s\n", directory[i].sFoodCatergory);
        fprintf(fp, "%s\n", directory[i].sPriceRange);
        fprintf(fp, "%d\n", directory[i].nFoodItems);
        for (int j = 0; j < directory[i].nFoodItems; j++) {
            fprintf(fp, "%s\n", directory[i].sFoodItems[j]);
        }
    }
    displaySaveSuccess();
    delayOneSecond();
    fclose(fp);
    
}

void add(foodEstablishmentType* directory, int *nEntryCount) // Add Entry
{
    // Choice lists for various options
    string50 sLocation[] = {"St. La Salle Hall", "Br. Bloemen Hall", "Agno Food Court", "Taft Avenue"};
    string50 sServiceMode[] = {"Dine-In", "Take-Out", "Delivery"};
    string50 sPaymentOption[] = {"Cash", "E-Cash"};
    string50 sFoodCategory[] = {"Filipino", "Chinese", "Japanese", "Korean", "American", "Italian", "Mexican", "Indian"};
    string50 sPriceRange[] = {"P0 - P100","P100 - P200", "P200 - P300"};
    string50 sPopularItems[] = {"1 Item", "2 Items", "3 Items", "4 Items", "5 Items" };

    // Variables for input and logic control
    string50 sName;
    string11 sContactNumber;
    int nExitLoop = 0;
    int nStrLen = 0;
    int nLocationIndex = 0; 
    int nServiceModeIndex = 0; 
    int nPaymentOptionIndex = 0;
    int nFoodCategoryIndex = 0;
    int nPriceRangeIndex = 0;
    int nPopularItemIndex = 0;
    int nIsDone = 0;  
    int nNameCheck;
    int nKey;
    int i;
    char cCh;

    // Check if there's still space to add
    if (*nEntryCount < MAX_ENTRIES)
    {
        // Clear screen and display header
        system("cls");
        printf("\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t\t                         █████╗ ██████╗ ██████╗     ███████╗███╗   ██╗████████╗██████╗ ██╗   ██╗ \n");
        printf("\t\t\t\t\t\t                        ██╔══██╗██╔══██╗██╔══██╗    ██╔════╝████╗  ██║╚══██╔══╝██╔══██╗╚██╗ ██╔╝ \n");
        printf("\t\t\t\t\t\t                        ███████║██║  ██║██║  ██║    █████╗  ██╔██╗ ██║   ██║   ██████╔╝ ╚████╔╝  \n");  
        printf("\t\t\t\t\t\t                        ██╔══██║██║  ██║██║  ██║    ██╔══╝  ██║╚██╗██║   ██║   ██╔══██╗  ╚██╔╝   \n");
        printf("\t\t\t\t\t\t                        ██║  ██║██████╔╝██████╔╝    ███████╗██║ ╚████║   ██║   ██║  ██║   ██║    \n");
        printf("\t\t\t\t\t\t                        ╚═╝  ╚═╝╚═════╝ ╚═════╝     ╚══════╝╚═╝  ╚═══╝   ╚═╝   ╚═╝  ╚═╝   ╚═╝    \n"); 
        printf("\t\t\t\t\t\t                                                                                                 \n");
        printf("\t\t\t\t\t\t                                                Food Establishment [%d]                          \n", (*nEntryCount) + 1);
        printf("\t\t\t\t\t\t                                                                                                 \n");
        printf("\t\t\t\t\t\t                                     Name of Food Stall / Establishment: ");
        fgets(sName, sizeof(sName), stdin);
        sName[strcspn(sName, "\n")] = '\0';
        nNameCheck = nameIsFound (directory, sName, *nEntryCount);

        // If name already exists, re-prompt until unique
        if (nNameCheck)
        {
            nExitLoop = 1;
            while (getchar() != '\n'); 

            while (nExitLoop)
            {
                iClear(8, 16, 72, 1);
                printf("\t\t\t\t\t\t                  Name of Food Stall / Establishment (Cannot Be The Same): ");
                fgets(sName, sizeof(sName), stdin);
                sName[strcspn(sName, "\n")] = '\0';

                nNameCheck = nameIsFound (directory, sName, *nEntryCount);
                
                if (!nNameCheck)
                {
                    strcpy(directory[*nEntryCount].sName, sName);
                    nExitLoop = 0;
                }
            }
        }
        else
        {
            strcpy(directory[*nEntryCount].sName, sName);
        }
       
    
         // Selection for Location using arrow keys
        while (!nIsDone) {
            iClear(8, 17, 72, 1);
            printf("\n\t\t\t\t\t\t\t           Location: ");
            
            for (i = 0; i < MAX_LOCATIONCHOICES; i++) {
                if (i == nLocationIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sLocation[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sLocation[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nLocationIndex > 0)
                            nLocationIndex--;
                        break;

                    case 77: 
                        if (nLocationIndex < (MAX_LOCATIONCHOICES - 1))
                            nLocationIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;
        
        // Input Validation For Contact Number
        printf("\n\t\t\t\t\t\t\t                                    Contact Number: ");
        scanf("%s", sContactNumber);
        nStrLen = strlen(sContactNumber);

        if (nStrLen != 8 && nStrLen != 11)
        {
            nExitLoop = 1;
            while (getchar() != '\n'); // Clear buffer

            while (nExitLoop)
            {
                iClear(8, 20, 72, 1);
                printf("                                                                         Invalid input! Contact Number (8 or 11 Digits): ");
                scanf("%s", sContactNumber);
                while (getchar() != '\n'); // Clear buffer again

                nStrLen = strlen(sContactNumber); // Recalculate length

                if (nStrLen == 8 || nStrLen == 11)
                {
                    strcpy(directory[*nEntryCount].sContactNumber, sContactNumber);
                    nExitLoop = 0;
                }
            }
        }
        else
        {
            strcpy(directory[*nEntryCount].sContactNumber, sContactNumber);
        }
        
        // Service Mode selection
        while (!nIsDone) {
            iClear(8, 21, 72, 1);
            printf("\n\t\t\t\t\t\t\t                            Serving Mode: ");
            
            for (i = 0; i < MAX_SERVINGCHOICES; i++) {
                if (i == nServiceModeIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sServiceMode[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sServiceMode[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nServiceModeIndex > 0)
                            nServiceModeIndex--;
                        break;

                    case 77: 
                        if (nServiceModeIndex < (MAX_SERVINGCHOICES - 1))
                            nServiceModeIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        // Payment Option selection
        while (!nIsDone) {
            iClear(8, 23, 72, 1);
            printf("\n\t\t\t\t\t\t\t                                  Payment Option: ");
            
            for (i = 0; i < MAX_PAYMENTCHOICES; i++) {
                if (i == nPaymentOptionIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sPaymentOption[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sPaymentOption[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nPaymentOptionIndex > 0)
                            nPaymentOptionIndex--;
                        break;

                    case 77: 
                        if (nPaymentOptionIndex < (MAX_PAYMENTCHOICES - 1))
                            nPaymentOptionIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        // Food Category selection
        while (!nIsDone) {
            iClear(8, 25, 150, 1);
            printf("\n\t\t\t\t\t\t\t     Food Category: ");
            
            for (i = 0; i < MAX_FOODCATERGORYCHOICES; i++) {
                if (i == nFoodCategoryIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sFoodCategory[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sFoodCategory[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nFoodCategoryIndex > 0)
                            nFoodCategoryIndex--;
                        break;

                    case 77: 
                        if (nFoodCategoryIndex < (MAX_FOODCATERGORYCHOICES - 1))
                            nFoodCategoryIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        // Price Range selection
        while (!nIsDone) {
            iClear(8, 27, 72, 1);
            printf("\n\t\t\t\t\t\t\t                         Price Range: ");
            
            for (i = 0; i < MAX_PRICERANGECHOICES; i++) {
                if (i == nPriceRangeIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sPriceRange[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sPriceRange[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nPriceRangeIndex > 0)
                            nPriceRangeIndex--;
                        break;

                    case 77: 
                        if (nPriceRangeIndex < (MAX_PRICERANGECHOICES - 1))
                            nPriceRangeIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        // Popular Items count selection
        while (!nIsDone) {
            iClear(8, 29, 72, 1);
            printf("\n\t\t\t\t\t\t\t             # of Popular Food Item/s: ");
            
            for (i = 0; i < MAX_POPULARITEMS; i++) {
                if (i == nPopularItemIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sPopularItems[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sPopularItems[i]);
                }
            }
        

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nPopularItemIndex > 0)
                            nPopularItemIndex--;
                        break;

                    case 77: 
                        if (nPopularItemIndex < (MAX_POPULARITEMS - 1))
                            nPopularItemIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        // Prompt user to input popular food item names
        while ((cCh = getchar()) != '\n' && cCh != EOF);
        printf("\n");
        for (i = 0; i < (nPopularItemIndex + 1); i++)
        {
            printf("\n\t\t\t\t\t\t\t                                 Popular Food Item/s [#%d]: ", i + 1);
            fgets(directory[*nEntryCount].sFoodItems[i], sizeof(directory[*nEntryCount].sFoodItems[i]), stdin);
            directory[*nEntryCount].sFoodItems[i][strcspn(directory[*nEntryCount].sFoodItems[i], "\n")] = '\0';
        }

        // Save selected data into the current entry
        strcpy(directory[*nEntryCount].sLocation, sLocation[nLocationIndex]);
        strcpy(directory[*nEntryCount].sServingMode, sServiceMode[nServiceModeIndex]);
        strcpy(directory[*nEntryCount].sPaymentOptions, sPaymentOption[nPaymentOptionIndex]);
        strcpy(directory[*nEntryCount].sFoodCatergory, sFoodCategory[nFoodCategoryIndex]);
        strcpy(directory[*nEntryCount].sPriceRange, sPriceRange[nPriceRangeIndex]);
        directory[*nEntryCount].nFoodItems = nPopularItemIndex + 1;
        (*nEntryCount)++; // Increment the entry count

        printf("\n\t\t\t\t\t\t                                          Entry Has Been Successfully Added\n\n"); // Success message
        printf("\t\t\t\t\t\t                                              Press any key to continue.\n");
        _getch();
    } else {  // Max entries reached message
        system("cls");
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t\t              ██╗     ██╗███╗   ███╗██╗████████╗    ██████╗ ███████╗ █████╗  ██████╗██╗  ██╗███████╗██████╗  \n");
        printf("\t\t\t\t\t\t              ██║     ██║████╗ ████║██║╚══██╔══╝    ██╔══██╗██╔════╝██╔══██╗██╔════╝██║  ██║██╔════╝██╔══██╗ \n");
        printf("\t\t\t\t\t\t              ██║     ██║██╔████╔██║██║   ██║       ██████╔╝█████╗  ███████║██║     ███████║█████╗  ██║  ██║   \n");  
        printf("\t\t\t\t\t\t              ██║     ██║██║╚██╔╝██║██║   ██║       ██╔══██╗██╔══╝  ██╔══██║██║     ██╔══██║██╔══╝  ██║  ██║ \n");
        printf("\t\t\t\t\t\t              ███████╗██║██║ ╚═╝ ██║██║   ██║       ██║  ██║███████╗██║  ██║╚██████╗██║  ██║███████╗██████╔╝    \n");
        printf("\t\t\t\t\t\t              ╚══════╝╚═╝╚═╝     ╚═╝╚═╝   ╚═╝       ╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝╚══════╝╚═════╝\n"); 
        printf("\n");
        printf("\t\t\t\t\t\t                                         Max of [%d] Entries has been Attained \n", (*nEntryCount));
        printf("\t\t\t\t\t\t                                               Press any key to continue.\n");
        _getch();
    }  
}

void edit (foodEstablishmentType* directory, int *nEntryCount) // Edit Entry
{
    // Arrays for possible user choices
    string50 sLocation[] = {"St. La Salle Hall", "Br. Bloemen Hall", "Agno Food Court", "Taft Avenue"};
    string50 sServiceMode[] = {"Dine-In", "Take-Out", "Delivery"};
    string50 sPaymentOption[] = {"Cash", "E-Cash"};
    string50 sFoodCategory[] = {"Filipino", "Chinese", "Japanese", "Korean", "American", "Italian", "Mexican", "Indian"};
    string50 sPriceRange[] = {"P0 - P100","P100 - P200", "P200 - P300"};
    string50 sPopularItems[] = {"1 Item", "2 Items", "3 Items", "4 Items", "5 Items" };

    // Local variables
    string50 sName;
    string11 sContactNumber;
    int nExitLoop = 0;
    int nStrLen = 0;
    int nLocationIndex = 0; 
    int nServiceModeIndex = 0; 
    int nPaymentOptionIndex = 0;
    int nFoodCategoryIndex = 0;
    int nPriceRangeIndex = 0;
    int nPopularItemIndex = 0;
    int nIsDone = 0;  
    int nEntryIndex = 0;
    int nNameCheck;
    int nKey;
    int i;
    char cCh;

    if (*nEntryCount > 0)
    {
        // Clear screen and print title
        system("cls");
        printf("\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t\t                       ███████╗██████╗ ██╗████████╗    ███████╗███╗   ██╗████████╗██████╗ ██╗   ██╗ \n");
        printf("\t\t\t\t\t\t                       ██╔════╝██╔══██╗██║╚══██╔══╝    ██╔════╝████╗  ██║╚══██╔══╝██╔══██╗╚██╗ ██╔╝ \n");
        printf("\t\t\t\t\t\t                       █████╗  ██║  ██║██║   ██║       █████╗  ██╔██╗ ██║   ██║   ██████╔╝ ╚████╔╝   \n");  
        printf("\t\t\t\t\t\t                       ██╔══╝  ██║  ██║██║   ██║       ██╔══╝  ██║╚██╗██║   ██║   ██╔══██╗  ╚██╔╝ \n");
        printf("\t\t\t\t\t\t                       ███████╗██████╔╝██║   ██║       ███████╗██║ ╚████║   ██║   ██║  ██║   ██║    \n");
        printf("\t\t\t\t\t\t                       ╚══════╝╚═════╝ ╚═╝   ╚═╝       ╚══════╝╚═╝  ╚═══╝   ╚═╝   ╚═╝  ╚═╝   ╚═╝\n"); 

        // Entry selection loop
        while (!nIsDone) {
            iClear(8, 17, 72, 1);
            printf("\n\t\t\t    ");
            
            for (i = 0; i < *nEntryCount; i++) {
                if ((i - 4) % 5 == 0 && i == nEntryIndex){
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ Entry #%2d: (%-15s)  \n", i + 1, directory[i].sName);
                    printf("\n\t\t\t    ");
                    iSetColor(I_COLOR_WHITE); 
                } else if ((i - 4) % 5 == 0){
                    printf(" Entry #%2d: (%-15s)  \n", i + 1, directory[i].sName);
                    printf("\n\t\t\t    ");
                } else if (i == nEntryIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ Entry #%2d: (%-15s)  ", i + 1, directory[i].sName);
                    iSetColor(I_COLOR_WHITE); 
                } else {
                    printf(" Entry #%2d: (%-15s)  ", i + 1, directory[i].sName);
                }
            }
            printf("\n");

            // Navigation
            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: // LEFT
                        if (nEntryIndex > 0 && (nEntryIndex != 5 && nEntryIndex != 10 && nEntryIndex != 15 && nEntryIndex != 20 && 
                            nEntryIndex != 25 && nEntryIndex != 30 && nEntryIndex != 35 && nEntryIndex != 40 && nEntryIndex != 45 ))
                            nEntryIndex--;
                        break;

                    case 77: // RIGHT
                        if (nEntryIndex < (*nEntryCount - 1) && 
                            (nEntryIndex != 4 && nEntryIndex != 9 && nEntryIndex != 14 && nEntryIndex != 19 && nEntryIndex != 24 &&
                            nEntryIndex != 29 && nEntryIndex != 34 && nEntryIndex != 39 && nEntryIndex != 44 && nEntryIndex != 49))
                            nEntryIndex++;
                        break;

                    case 72: // UP
                        if (nEntryIndex >= 5)
                            nEntryIndex -= 5;
                        break;

                    case 80: // DOWN
                        if (nEntryIndex + 5 < *nEntryCount)
                            nEntryIndex += 5;
                        break;

                    case 13: // ENTER
                        nIsDone = 1;
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        // Begin editing fields
        system("cls");
        printf("\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t\t                       ███████╗██████╗ ██╗████████╗    ███████╗███╗   ██╗████████╗██████╗ ██╗   ██╗ \n");
        printf("\t\t\t\t\t\t                       ██╔════╝██╔══██╗██║╚══██╔══╝    ██╔════╝████╗  ██║╚══██╔══╝██╔══██╗╚██╗ ██╔╝ \n");
        printf("\t\t\t\t\t\t                       █████╗  ██║  ██║██║   ██║       █████╗  ██╔██╗ ██║   ██║   ██████╔╝ ╚████╔╝   \n");  
        printf("\t\t\t\t\t\t                       ██╔══╝  ██║  ██║██║   ██║       ██╔══╝  ██║╚██╗██║   ██║   ██╔══██╗  ╚██╔╝ \n");
        printf("\t\t\t\t\t\t                       ███████╗██████╔╝██║   ██║       ███████╗██║ ╚████║   ██║   ██║  ██║   ██║    \n");
        printf("\t\t\t\t\t\t                       ╚══════╝╚═════╝ ╚═╝   ╚═╝       ╚══════╝╚═╝  ╚═══╝   ╚═╝   ╚═╝  ╚═╝   ╚═╝\n"); 
        printf("\t\t\t\t\t\t                                                                                                 \n");
        printf("\t\t\t\t\t\t                                                Food Establishment [%d]                          \n", nEntryIndex + 1);
        printf("\t\t\t\t\t\t                                                                                                 \n");
        printf("\t\t\t\t\t\t                                     Name of Food Stall / Establishment: ");
        fgets(sName, sizeof(sName), stdin);
        sName[strcspn(sName, "\n")] = '\0';
        nNameCheck = nameIsFound (directory, sName, *nEntryCount);

        // Prevent duplicate names
        if (nNameCheck)
        {
            nExitLoop = 1;
            while (getchar() != '\n'); 

            while (nExitLoop)
            {
                iClear(8, 16, 72, 1);
                printf("\t\t\t\t\t\t                  Name of Food Stall / Establishment (Cannot Be The Same): ");
                fgets(sName, sizeof(sName), stdin);
                sName[strcspn(sName, "\n")] = '\0';

                nNameCheck = nameIsFound (directory, sName, *nEntryCount);

                if (!nNameCheck)
                {
                    strcpy(directory[nEntryIndex].sName, sName);
                    nExitLoop = 0;
                }
            }
        }
        else
        {
            strcpy(directory[nEntryIndex].sName, sName);
        }

        while (!nIsDone) {
            iClear(8, 17, 72, 1);
            printf("\n\t\t\t\t\t\t\t           Location: ");
            
            for (i = 0; i < MAX_LOCATIONCHOICES; i++) {
                if (i == nLocationIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sLocation[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sLocation[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nLocationIndex > 0)
                            nLocationIndex--;
                        break;

                    case 77: 
                        if (nLocationIndex < (MAX_LOCATIONCHOICES - 1))
                            nLocationIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;
        // Input Validation For Contact Number
        printf("\n\t\t\t\t\t\t\t                                    Contact Number: ");
        scanf("%s", sContactNumber);
        nStrLen = strlen(sContactNumber);

        if (nStrLen != 8 && nStrLen != 11)
        {
            nExitLoop = 1;
            while (getchar() != '\n'); // Clear buffer

            while (nExitLoop)
            {
                iClear(8, 20, 72, 1);
                printf("                                                                         Invalid input! Contact Number (8 or 11 Digits): ");
                scanf("%s", sContactNumber);
                while (getchar() != '\n'); // Clear buffer again

                nStrLen = strlen(sContactNumber); // Recalculate length

                if (nStrLen == 8 || nStrLen == 11)
                {
                    strcpy(directory[nEntryIndex].sContactNumber, sContactNumber);
                    nExitLoop = 0;
                }
            }
        }
        else
        {
            strcpy(directory[nEntryIndex].sContactNumber, sContactNumber);
        }
        
        
        // Service Mode selection
        while (!nIsDone) {
            iClear(8, 21, 72, 1);
            printf("\n\t\t\t\t\t\t\t                            Serving Mode: ");
            
            for (i = 0; i < MAX_SERVINGCHOICES; i++) {
                if (i == nServiceModeIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sServiceMode[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sServiceMode[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nServiceModeIndex > 0)
                            nServiceModeIndex--;
                        break;

                    case 77: 
                        if (nServiceModeIndex < (MAX_SERVINGCHOICES - 1))
                            nServiceModeIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        
        // Payment Option selection
        while (!nIsDone) {
            iClear(8, 23, 72, 1);
            printf("\n\t\t\t\t\t\t\t                                  Payment Option: ");
            
            for (i = 0; i < MAX_PAYMENTCHOICES; i++) {
                if (i == nPaymentOptionIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sPaymentOption[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sPaymentOption[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nPaymentOptionIndex > 0)
                            nPaymentOptionIndex--;
                        break;

                    case 77: 
                        if (nPaymentOptionIndex < (MAX_PAYMENTCHOICES - 1))
                            nPaymentOptionIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        
        // Food Category selection
        while (!nIsDone) {
            iClear(8, 25, 150, 1);
            printf("\n\t\t\t\t\t\t\t     Food Category: ");
            
            for (i = 0; i < MAX_FOODCATERGORYCHOICES; i++) {
                if (i == nFoodCategoryIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sFoodCategory[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sFoodCategory[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nFoodCategoryIndex > 0)
                            nFoodCategoryIndex--;
                        break;

                    case 77: 
                        if (nFoodCategoryIndex < (MAX_FOODCATERGORYCHOICES - 1))
                            nFoodCategoryIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        // Price Range selection
        while (!nIsDone) {
            iClear(8, 27, 72, 1);
            printf("\n\t\t\t\t\t\t\t                         Price Range: ");
            
            for (i = 0; i < MAX_PRICERANGECHOICES; i++) {
                if (i == nPriceRangeIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sPriceRange[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sPriceRange[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nPriceRangeIndex > 0)
                            nPriceRangeIndex--;
                        break;

                    case 77: 
                        if (nPriceRangeIndex < (MAX_PRICERANGECHOICES - 1))
                            nPriceRangeIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        // Popular Item selection
        while (!nIsDone) {
            iClear(8, 29, 72, 1);
            printf("\n\t\t\t\t\t\t\t             # of Popular Food Item/s: ");
            
            for (i = 0; i < MAX_POPULARITEMS; i++) {
                if (i == nPopularItemIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sPopularItems[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sPopularItems[i]);
                }
            }
        

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nPopularItemIndex > 0)
                            nPopularItemIndex--;
                        break;

                    case 77: 
                        if (nPopularItemIndex < (MAX_POPULARITEMS - 1))
                            nPopularItemIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        // Prompt user to input popular food item names
        while ((cCh = getchar()) != '\n' && cCh != EOF);
        printf("\n");
        for (i = 0; i < (nPopularItemIndex + 1); i++)
        {
            printf("\n\t\t\t\t\t\t\t                                 Popular Food Item/s [#%d]: ", i + 1);
            fgets(directory[nEntryIndex].sFoodItems[i], sizeof(directory[nEntryIndex].sFoodItems[i]), stdin);
            directory[nEntryIndex].sFoodItems[i][strcspn(directory[nEntryIndex].sFoodItems[i], "\n")] = '\0';
        }

        // Save selected data into the current entry
        strcpy(directory[nEntryIndex].sLocation, sLocation[nLocationIndex]);
        strcpy(directory[nEntryIndex].sServingMode, sServiceMode[nServiceModeIndex]);
        strcpy(directory[nEntryIndex].sPaymentOptions, sPaymentOption[nPaymentOptionIndex]);
        strcpy(directory[nEntryIndex].sFoodCatergory, sFoodCategory[nFoodCategoryIndex]);
        strcpy(directory[nEntryIndex].sPriceRange, sPriceRange[nPriceRangeIndex]);
        directory[nEntryIndex].nFoodItems = nPopularItemIndex + 1;

        printf("\n\t\t\t\t\t\t                                         Entry Has Been Successfully Edited\n\n"); // Success Message
        printf("\t\t\t\t\t\t                                              Press any key to continue.\n");
        _getch();
    } else {
        system("cls");
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t\t                       ███╗   ██╗ ██████╗     ███████╗███╗   ██╗████████╗██████╗ ██╗███████╗███████╗  \n");
        printf("\t\t\t\t\t\t                       ████╗  ██║██╔═══██╗    ██╔════╝████╗  ██║╚══██╔══╝██╔══██╗██║██╔════╝██╔════╝ \n");
        printf("\t\t\t\t\t\t                       ██╔██╗ ██║██║   ██║    █████╗  ██╔██╗ ██║   ██║   ██████╔╝██║█████╗  ███████╗   \n");  
        printf("\t\t\t\t\t\t                       ██║╚██╗██║██║   ██║    ██╔══╝  ██║╚██╗██║   ██║   ██╔══██╗██║██╔══╝  ╚════██║ \n");
        printf("\t\t\t\t\t\t                       ██║ ╚████║╚██████╔╝    ███████╗██║ ╚████║   ██║   ██║  ██║██║███████╗███████║    \n");
        printf("\t\t\t\t\t\t                       ╚═╝  ╚═══╝ ╚═════╝     ╚══════╝╚═╝  ╚═══╝   ╚═╝   ╚═╝  ╚═╝╚═╝╚══════╝╚══════╝\n"); 
        printf("\n");
        printf("\t\t\t\t\t\t                                                  You have [%d] Entries \n", (*nEntryCount));
        printf("\t\t\t\t\t\t                                               Press any key to continue.\n");
        _getch();
    }
    
}

void delete (foodEstablishmentType* directory, int *nEntryCount) // Delete Entry
{
    int nEntryIndex = 0;
    int nIsDone = 0;
    int nKey;
    int i;

    if (*nEntryCount > 0)
    {
        system("cls");
        printf("\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t\t         ██████╗ ███████╗██╗     ███████╗████████╗███████╗    ███████╗███╗   ██╗████████╗██████╗ ██╗   ██╗  \n");
        printf("\t\t\t\t\t\t         ██╔══██╗██╔════╝██║     ██╔════╝╚══██╔══╝██╔════╝    ██╔════╝████╗  ██║╚══██╔══╝██╔══██╗╚██╗ ██╔╝  \n");
        printf("\t\t\t\t\t\t         ██║  ██║█████╗  ██║     █████╗     ██║   █████╗      █████╗  ██╔██╗ ██║   ██║   ██████╔╝ ╚████╔╝   \n");  
        printf("\t\t\t\t\t\t         ██║  ██║██╔══╝  ██║     ██╔══╝     ██║   ██╔══╝      ██╔══╝  ██║╚██╗██║   ██║   ██╔══██╗  ╚██╔╝    \n");
        printf("\t\t\t\t\t\t         ██████╔╝███████╗███████╗███████╗   ██║   ███████╗    ███████╗██║ ╚████║   ██║   ██║  ██║   ██║     \n");
        printf("\t\t\t\t\t\t         ╚═════╝ ╚══════╝╚══════╝╚══════╝   ╚═╝   ╚══════╝    ╚══════╝╚═╝  ╚═══╝   ╚═╝   ╚═╝  ╚═╝   ╚═╝     \n"); 

        // Selection
        while (!nIsDone) {
            iClear(8, 17, 72, 1);
            printf("\n\t\t\t    ");
            
            for (i = 0; i < *nEntryCount; i++) {
                if ((i - 4) % 5 == 0 && i == nEntryIndex){
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ Entry #%2d: (%-15s)  \n", i + 1, directory[i].sName);
                    printf("\n\t\t\t    ");
                    iSetColor(I_COLOR_WHITE); 
                } else if ((i - 4) % 5 == 0){
                    printf(" Entry #%2d: (%-15s)  \n", i + 1, directory[i].sName);
                    printf("\n\t\t\t    ");
                } else if (i == nEntryIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ Entry #%2d: (%-15s)  ", i + 1, directory[i].sName);
                    iSetColor(I_COLOR_WHITE); 
                } else {
                    printf(" Entry #%2d: (%-15s)  ", i + 1, directory[i].sName);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: // LEFT
                        if (nEntryIndex > 0 && (nEntryIndex != 5 && nEntryIndex != 10 && nEntryIndex != 15 && nEntryIndex != 20 && 
                            nEntryIndex != 25 && nEntryIndex != 30 && nEntryIndex != 35 && nEntryIndex != 40 && nEntryIndex != 45 ))
                            nEntryIndex--;
                        break;

                    case 77: // RIGHT
                        if (nEntryIndex < (*nEntryCount - 1) && 
                            (nEntryIndex != 4 && nEntryIndex != 9 && nEntryIndex != 14 && nEntryIndex != 19 && nEntryIndex != 24 &&
                            nEntryIndex != 29 && nEntryIndex != 34 && nEntryIndex != 39 && nEntryIndex != 44 && nEntryIndex != 49))
                            nEntryIndex++;
                        break;

                    case 72: // UP
                        if (nEntryIndex >= 5)
                            nEntryIndex -= 5;
                        break;

                    case 80: // DOWN
                        if (nEntryIndex + 5 < *nEntryCount)
                            nEntryIndex += 5;
                        break;

                    case 13: // ENTER
                        nIsDone = 1;
                        break;

                    default:
                        break;
                }
            }
        }
        for (i = nEntryIndex; i < *nEntryCount; i++)
        {
            directory[i] = directory[i + 1];
        }
        if (*nEntryCount == 0)
        {
            strcpy(directory[*nEntryCount].sName, "");
        }
        printf("\n\t\t\t\t\t\t                                         Entry Has Been Successfully Deleted\n\n"); // Success Message
        printf("\t\t\t\t\t\t                                               Press any key to continue.\n");
        _getch();
        (*nEntryCount)--; // Decrement Entry Count
    } else {
        system("cls");
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t\t                       ███╗   ██╗ ██████╗     ███████╗███╗   ██╗████████╗██████╗ ██╗███████╗███████╗  \n");
        printf("\t\t\t\t\t\t                       ████╗  ██║██╔═══██╗    ██╔════╝████╗  ██║╚══██╔══╝██╔══██╗██║██╔════╝██╔════╝ \n");
        printf("\t\t\t\t\t\t                       ██╔██╗ ██║██║   ██║    █████╗  ██╔██╗ ██║   ██║   ██████╔╝██║█████╗  ███████╗   \n");  
        printf("\t\t\t\t\t\t                       ██║╚██╗██║██║   ██║    ██╔══╝  ██║╚██╗██║   ██║   ██╔══██╗██║██╔══╝  ╚════██║ \n");
        printf("\t\t\t\t\t\t                       ██║ ╚████║╚██████╔╝    ███████╗██║ ╚████║   ██║   ██║  ██║██║███████╗███████║    \n");
        printf("\t\t\t\t\t\t                       ╚═╝  ╚═══╝ ╚═════╝     ╚══════╝╚═╝  ╚═══╝   ╚═╝   ╚═╝  ╚═╝╚═╝╚══════╝╚══════╝\n"); 
        printf("\n");
        printf("\t\t\t\t\t\t                                                  You have [%d] Entries \n", (*nEntryCount));
        printf("\t\t\t\t\t\t                                               Press any key to continue.\n");
        _getch();
    }
}

void adminMode(foodEstablishmentType *directory, int *nEntryCount)
{
    int nSelectedOption2 = 0;
    int nNavigation2;

    while (1) { // Main settings loop
        displayAdminScreen(nSelectedOption2);
        nNavigation2 = _getch(); 

        if (nNavigation2 == 224) {  
            nNavigation2 = _getch();
            if ((nNavigation2 == 75) && (nSelectedOption2 > 0)) { 
                nSelectedOption2--;
            } else if ((nNavigation2 == 77) && (nSelectedOption2 < MAX_ADMINCHOICE - 1)) { 
                nSelectedOption2++;
            } 
        } else if (nNavigation2 == 13) { 
            switch (nSelectedOption2) {
                case 0: 
                    add(directory, &(*nEntryCount)); // add
                    break;
                case 1:
                    edit(directory, &(*nEntryCount)); // edit
                    break;
                case 2:
                    delete(directory, &(*nEntryCount)); // delete
                    break;
                case 3:
                    return; // back
                    break;
    
            }
        }
    }
}

void userMode(foodEstablishmentType* directory, int nEntryCount)
{
    // Choice lists for various options
    string50 sLocation[] = {"St. La Salle Hall", "Br. Bloemen Hall", "Agno Food Court", "Taft Avenue"};
    string50 sServiceMode[] = {"Dine-In", "Take-Out", "Delivery"};
    string50 sPaymentOption[] = {"Cash", "E-Cash"};
    string50 sFoodCategory[] = {"Filipino", "Chinese", "Japanese", "Korean", "American", "Italian", "Mexican", "Indian"};
    string50 sPriceRange[] = {"P0 - P100","P100 - P200", "P200 - P300"};

    // Variables for input and logic control
    int nLocationIndex = 0; 
    int nServiceModeIndex = 0; 
    int nPaymentOptionIndex = 0;
    int nFoodCategoryIndex = 0;
    int nPriceRangeIndex = 0;
    int nIsDone = 0;  
    int nKey;
    int i, j;
    
    if (nEntryCount > 0)
    {
        // Clear screen and display header
        system("cls");
        printf("\n\n\n\n\n\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t\t                                 ██████╗██████╗ ██╗████████╗███████╗██████╗ ██╗ █████╗                      \n");
        printf("\t\t\t\t\t\t                                ██╔════╝██╔══██╗██║╚══██╔══╝██╔════╝██╔══██╗██║██╔══██╗                     \n");
        printf("\t\t\t\t\t\t                                ██║     ██████╔╝██║   ██║   █████╗  ██████╔╝██║███████║                     \n");  
        printf("\t\t\t\t\t\t                                ██║     ██╔══██╗██║   ██║   ██╔══╝  ██╔══██╗██║██╔══██║                     \n");
        printf("\t\t\t\t\t\t                                ╚██████╗██║  ██║██║   ██║   ███████╗██║  ██║██║██║  ██║                     \n");
        printf("\t\t\t\t\t\t                                 ╚═════╝╚═╝  ╚═╝╚═╝   ╚═╝   ╚══════╝╚═╝  ╚═╝╚═╝╚═╝  ╚═╝                     \n\n"); 
        printf("\t\t\t\t\t\t                             Provide a Criteria to search for Food Establishments near DLSU                 \n");
        // Selection for Location using arrow keys
        while (!nIsDone) {
            iClear(8, 20, 72, 1);
            printf("\n\t\t\t\t\t\t\t          Location: ");
            
            for (i = 0; i < MAX_LOCATIONCHOICES; i++) {
                if (i == nLocationIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sLocation[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sLocation[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nLocationIndex > 0)
                            nLocationIndex--;
                        break;

                    case 77: 
                        if (nLocationIndex < (MAX_LOCATIONCHOICES - 1))
                            nLocationIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;
        // Service Mode selection
        while (!nIsDone) {
            iClear(8, 22, 72, 1);
            printf("\n\t\t\t\t\t\t\t                           Serving Mode: ");
            
            for (i = 0; i < MAX_SERVINGCHOICES; i++) {
                if (i == nServiceModeIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sServiceMode[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sServiceMode[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nServiceModeIndex > 0)
                            nServiceModeIndex--;
                        break;

                    case 77: 
                        if (nServiceModeIndex < (MAX_SERVINGCHOICES - 1))
                            nServiceModeIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;
        // Payment Option selection
        while (!nIsDone) {
            iClear(8, 24, 72, 1);
            printf("\n\t\t\t\t\t\t\t                                  Payment Option: ");
            
            for (i = 0; i < MAX_PAYMENTCHOICES; i++) {
                if (i == nPaymentOptionIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sPaymentOption[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sPaymentOption[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nPaymentOptionIndex > 0)
                            nPaymentOptionIndex--;
                        break;

                    case 77: 
                        if (nPaymentOptionIndex < (MAX_PAYMENTCHOICES - 1))
                            nPaymentOptionIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;
        // Food Category selection
        while (!nIsDone) {
            iClear(8, 26, 150, 1);
            printf("\n\t\t\t\t\t\t\t     Food Category: ");
            
            for (i = 0; i < MAX_FOODCATERGORYCHOICES; i++) {
                if (i == nFoodCategoryIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sFoodCategory[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sFoodCategory[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nFoodCategoryIndex > 0)
                            nFoodCategoryIndex--;
                        break;

                    case 77: 
                        if (nFoodCategoryIndex < (MAX_FOODCATERGORYCHOICES - 1))
                            nFoodCategoryIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;

        // Price Range selection
        while (!nIsDone) {
            iClear(8, 28, 72, 1);
            printf("\n\t\t\t\t\t\t\t                         Price Range: ");
            
            for (i = 0; i < MAX_PRICERANGECHOICES; i++) {
                if (i == nPriceRangeIndex) {
                    iSetColor(I_COLOR_YELLOW);
                    printf("➤ %s  ", sPriceRange[i]);
                    iSetColor(I_COLOR_WHITE);
                } else {
                    printf(" %s  ", sPriceRange[i]);
                }
            }
            printf("\n");

            nKey = _getch();
            if (nKey == 224 || nKey == 13) {
                if (nKey == 224)
                    nKey = _getch();

                switch (nKey) {
                    case 75: 
                        if (nPriceRangeIndex > 0)
                            nPriceRangeIndex--;
                        break;

                    case 77: 
                        if (nPriceRangeIndex < (MAX_PRICERANGECHOICES - 1))
                            nPriceRangeIndex++;
                        break;

                    case 13: 
                        nIsDone = 1;  
                        break;

                    default:
                        break;
                }
            }
        }
        nIsDone = 0;
        delayOneSecond();
        
        // Clear screen and display header
        // Displays Food Establishments According to Criteria
        system ("cls");
        printf("\n");
        printf("                              ███████╗ ██████╗  ██████╗ ██████╗     ███████╗███████╗████████╗ █████╗ ██████╗ ██╗     ██╗███████╗██╗  ██╗███╗   ███╗███████╗███╗   ██╗████████╗███████╗\n");
        printf("                              ██╔════╝██╔═══██╗██╔═══██╗██╔══██╗    ██╔════╝██╔════╝╚══██╔══╝██╔══██╗██╔══██╗██║     ██║██╔════╝██║  ██║████╗ ████║██╔════╝████╗  ██║╚══██╔══╝██╔════╝\n");
        printf("                              █████╗  ██║   ██║██║   ██║██║  ██║    █████╗  ███████╗   ██║   ███████║██████╔╝██║     ██║███████╗███████║██╔████╔██║█████╗  ██╔██╗ ██║   ██║   ███████╗\n");  
        printf("                              ██╔══╝  ██║   ██║██║   ██║██║  ██║    ██╔══╝  ╚════██║   ██║   ██╔══██║██╔══██╗██║     ██║╚════██║██╔══██║██║╚██╔╝██║██╔══╝  ██║╚██╗██║   ██║   ╚════██║\n");
        printf("                              ██║     ╚██████╔╝╚██████╔╝██████╔╝    ███████╗███████║   ██║   ██║  ██║██████╔╝███████╗██║███████║██║  ██║██║ ╚═╝ ██║███████╗██║ ╚████║   ██║   ███████║\n");
        printf("                              ╚═╝      ╚═════╝  ╚═════╝ ╚═════╝     ╚══════╝╚══════╝   ╚═╝   ╚═╝  ╚═╝╚═════╝ ╚══════╝╚═╝╚══════╝╚═╝  ╚═╝╚═╝     ╚═╝╚══════╝╚═╝  ╚═══╝   ╚═╝   ╚══════╝\n\n"); 
        printf("\n\tShowing food establishments at: %s\n", sLocation[nLocationIndex]);
        printf("\t▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄\n");
        printf("\t█%-15s █%-20s █%-20s █%-17s █%-20s █%-17s █%-15s █%-20s                                   █\n", "Name", "Location", "Contact Number", "Service Mode", "Payment Option", "Food Category", "Price Range", "Popular Food Items");
        printf("\t█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█\n");

        // Print Food Establishments Accd. to Location
        for (int i = 0; i < nEntryCount; i++) {
            if (strcmp(directory[i].sLocation, sLocation[nLocationIndex]) == 0) {
                printf("\t %-15s  %-20s  %-20s  %-17s  %-20s  %-17s  %-15s ",
                    directory[i].sName,
                    directory[i].sLocation,
                    directory[i].sContactNumber,
                    directory[i].sServingMode,
                    directory[i].sPaymentOptions,
                    directory[i].sFoodCatergory,
                    directory[i].sPriceRange);
                for (j = 0; j < directory[i].nFoodItems; j++)
                    printf(" %-10s", directory[i].sFoodItems[j]);
            }
            if(strcmp(directory[i].sLocation, sLocation[nLocationIndex]) == 0)
                printf("\n");
        }

        // Print Food Establishments Accd. to Service Mode
        printf("\n\tShowing food establishments according to Service Mode: %s\n", sServiceMode[nServiceModeIndex]);
        printf("\t▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄\n");
        printf("\t█%-15s █%-20s █%-20s █%-17s █%-20s █%-17s █%-15s █%-20s                                   █\n", "Name", "Location", "Contact Number", "Service Mode", "Payment Option", "Food Category", "Price Range", "Popular Food Items");
        printf("\t█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█\n");

        for (int i = 0; i < nEntryCount; i++) {
            if (strcmp(directory[i].sServingMode, sServiceMode[nServiceModeIndex]) == 0) {
                printf("\t %-15s  %-20s  %-20s  %-17s  %-20s  %-17s  %-15s ",
                    directory[i].sName,
                    directory[i].sLocation,
                    directory[i].sContactNumber,
                    directory[i].sServingMode,
                    directory[i].sPaymentOptions,
                    directory[i].sFoodCatergory,
                    directory[i].sPriceRange);
                for (j = 0; j < directory[i].nFoodItems; j++)
                    printf(" %-10s", directory[i].sFoodItems[j]);
            }
            if(strcmp(directory[i].sServingMode, sServiceMode[nServiceModeIndex]) == 0)
                printf("\n");
        }

        // Print Food Establishments Accd. to Payment Option
        printf("\n\tShowing food establishments according to Payment Option: %s\n", sPaymentOption[nPaymentOptionIndex]);
        printf("\t▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄\n");
        printf("\t█%-15s █%-20s █%-20s █%-17s █%-20s █%-17s █%-15s █%-20s                                   █\n", "Name", "Location", "Contact Number", "Service Mode", "Payment Option", "Food Category", "Price Range", "Popular Food Items");
        printf("\t█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█\n");

        for (int i = 0; i < nEntryCount; i++) {
            if (strcmp(directory[i].sPaymentOptions, sPaymentOption[nPaymentOptionIndex]) == 0) {
                printf("\t %-15s  %-20s  %-20s  %-17s  %-20s  %-17s  %-15s ",
                    directory[i].sName,
                    directory[i].sLocation,
                    directory[i].sContactNumber,
                    directory[i].sServingMode,
                    directory[i].sPaymentOptions,
                    directory[i].sFoodCatergory,
                    directory[i].sPriceRange);
                for (j = 0; j < directory[i].nFoodItems; j++)
                    printf(" %-10s", directory[i].sFoodItems[j]);
            }
            if(strcmp(directory[i].sPaymentOptions, sPaymentOption[nPaymentOptionIndex]) == 0)
                printf("\n");
        }

        // Print Food EstablishmentsAccd. to Food Category
        printf("\n\tShowing food establishments according to Food Catergory: %s\n", sFoodCategory[nFoodCategoryIndex]);
        printf("\t▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄\n");
        printf("\t█%-15s █%-20s █%-20s █%-17s █%-20s █%-17s █%-15s █%-20s                                   █\n", "Name", "Location", "Contact Number", "Service Mode", "Payment Option", "Food Category", "Price Range", "Popular Food Items");
        printf("\t█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█\n");

        for (int i = 0; i < nEntryCount; i++) {
            if (strcmp(directory[i].sFoodCatergory, sFoodCategory[nFoodCategoryIndex]) == 0) {
                printf("\t %-15s  %-20s  %-20s  %-17s  %-20s  %-17s  %-15s ",
                    directory[i].sName,
                    directory[i].sLocation,
                    directory[i].sContactNumber,
                    directory[i].sServingMode,
                    directory[i].sPaymentOptions,
                    directory[i].sFoodCatergory,
                    directory[i].sPriceRange);
                for (j = 0; j < directory[i].nFoodItems; j++)
                    printf(" %-10s", directory[i].sFoodItems[j]);
            }
        if(strcmp(directory[i].sFoodCatergory, sFoodCategory[nFoodCategoryIndex]) == 0)
                printf("\n");
        }

        // Print Food Establishments Accd. to Price Range
        printf("\n\tShowing food establishments according to Price Range: %s\n", sPriceRange[nPriceRangeIndex]);
        printf("\t▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄\n");
        printf("\t█%-15s █%-20s █%-20s █%-17s █%-20s █%-17s █%-15s █%-20s                                   █\n", "Name", "Location", "Contact Number", "Service Mode", "Payment Option", "Food Category", "Price Range", "Popular Food Items");
        printf("\t█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄█\n");

        for (int i = 0; i < nEntryCount; i++) {
            if (strcmp(directory[i].sPriceRange, sPriceRange[nPriceRangeIndex]) == 0) {
                printf("\t %-15s  %-20s  %-20s  %-17s  %-20s  %-17s  %-15s ",
                    directory[i].sName,
                    directory[i].sLocation,
                    directory[i].sContactNumber,
                    directory[i].sServingMode,
                    directory[i].sPaymentOptions,
                    directory[i].sFoodCatergory,
                    directory[i].sPriceRange);
                for (j = 0; j < directory[i].nFoodItems; j++)
                    printf(" %-10s", directory[i].sFoodItems[j]);
            }
            if(strcmp(directory[i].sPriceRange, sPriceRange[nPriceRangeIndex]) == 0)
                printf("\n");
            
        }

        printf("\n\n\t\t\t\t\t\t                                               Press any key to continue.\n");
        _getch();
    } else {
        system("cls");
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t\t                       ███╗   ██╗ ██████╗     ███████╗███╗   ██╗████████╗██████╗ ██╗███████╗███████╗  \n");
        printf("\t\t\t\t\t\t                       ████╗  ██║██╔═══██╗    ██╔════╝████╗  ██║╚══██╔══╝██╔══██╗██║██╔════╝██╔════╝ \n");
        printf("\t\t\t\t\t\t                       ██╔██╗ ██║██║   ██║    █████╗  ██╔██╗ ██║   ██║   ██████╔╝██║█████╗  ███████╗   \n");  
        printf("\t\t\t\t\t\t                       ██║╚██╗██║██║   ██║    ██╔══╝  ██║╚██╗██║   ██║   ██╔══██╗██║██╔══╝  ╚════██║ \n");
        printf("\t\t\t\t\t\t                       ██║ ╚████║╚██████╔╝    ███████╗██║ ╚████║   ██║   ██║  ██║██║███████╗███████║    \n");
        printf("\t\t\t\t\t\t                       ╚═╝  ╚═══╝ ╚═════╝     ╚══════╝╚═╝  ╚═══╝   ╚═╝   ╚═╝  ╚═╝╚═╝╚══════╝╚══════╝\n"); 
        printf("\n");
        printf("\t\t\t\t\t\t                                                  You have [%d] Entries \n", (nEntryCount));
        printf("\t\t\t\t\t\t                                               Press any key to continue.\n");
        _getch();
    }
    
}

void aboutPage() // About Page
{
    displayAboutScreen();
    _getch();
}
int main ()
{
    int nNavigation1 = 0;                               // Variable to store navigation key
    int nSelectedOption1 = 0;                           // Tracks current selected option in main menu
    int nEntryCount = 0;                                // Number of food entries currently in the directory
    foodEstablishmentType directory[MAX_ENTRIES];       // Array of food establishments

    strcpy(directory[0].sName, "");                     // Initialize First Array Name to Null [for checking]
    loadFromTextFile(directory, &nEntryCount);
    iHideCursor();                                      // Hide cursor for UI cleanliness
    while (1)                                           // Infinite loop for main menu navigation
    {
        displayMainScreen(nSelectedOption1);            // Display the main menu with current highlight
        nNavigation1 = _getch();                        // Get key input

        if (nNavigation1 ==  224)                       // Detect special keys (arrow keys)
        {
            nNavigation1 = _getch();                    // Get the actual arrow key code

            // LEFT arrow - move selection left if not already at first option
            if ((nNavigation1 == 75) && (nSelectedOption1 > 0))
                nSelectedOption1--;
            // RIGHT arrow - move selection right if not at last option
            else if ((nNavigation1 == 77) & (nSelectedOption1 < (MAX_MAINCHOICE - 1)))
                nSelectedOption1++;
        } 
        else if (nNavigation1 == 13)                    // ENTER key pressed
        {
            switch(nSelectedOption1)                    // Perform action based on selected menu option
            {
                case 0:
                    userMode(directory, nEntryCount);   // Enter User Mode
                    break;
                case 1:
                    aboutPage();                        // Show About Page
                    break;
                case 2:
                    if (strcmp(directory[0].sName, "") == 0)
                    {
                        displaySaveFailed();
                        delayOneSecond();
                        system("cls");
                        return 0;                           // Exit Program
                    } else {
                        saveToTextFile(directory, nEntryCount);
                        system("cls");
                        return 0;                           // Exit Program
                    }
                    break;   
            }
        } 
        else if (nNavigation1 == 27)                    // ESC key pressed
            adminMode(directory, &nEntryCount);         // Enter Admin Mode (requires pointer to count)
    }

    return 0;
}



/* displayMainScreenChoices displays a stylized ASCII menu title for the selected screen tab
        @param n - integer indicating which tab to highlight (0=User Mode, 1=About, 2=Exit)
        @return void
        Pre-condition: n must be 0, 1 or 2
*/



/* displayAdminScreenChoices displays a stylized ASCII menu title for the selected admin screen tab
        @param n - integer indicating which tab to highlight (0=Add Entry, 1=Edit Entry, 2=Delete Entry, 3=Back)
        @return void
        Pre-condition: n must be 0, 1, 2 or 3
*/

/* displayMainScreen renders the main menu interface with navigation options
        @param nSelectedOption1 - integer indicating currently highlighted menu option
        @return void
        Pre-condition: nSelectedOption1 must be a valid menu index (0-2)
*/



/* displayAdminScreen renders the admin mode interface with management options
        @param nSelectedOption2 - integer indicating currently highlighted admin option
        @return void
        Pre-condition: nSelectedOption2 must be a valid menu index (0-3)
*/



/* displayAboutScreen renders the program information and usage instructions
        @return void
        Pre-condition: None
*/



/* displayLoadSuccess shows a success message when data loads correctly
        @return void
        Pre-condition: None
*/



/* displayLoadFailed shows an error message when data fails to load
        @return void
        Pre-condition: None
*/



/* displaySaveSuccess shows a success message when data saves correctly
        @return void
        Pre-condition: None
*/



/* displaySaveFailed shows an error message when data fails to save
        @return void
        Pre-condition: None
*/



/* delayOneSecond - Pauses program execution for one second
        @param - none
        @return - void (no return value)
        Pre-condition: Program must be running on either Windows or Unix-like system
                       For Windows: Windows.h header must be included
*/



/* nameIsFound checks if a food establishment name already exists in the directory
        @param directory - array of foodEstablishmentType containing existing entries
        @param sName - string containing the name to search for (max 50 chars)
        @param nEntryCount - current number of valid entries in the directory
        @return 1 if name is found (already exists), 0 if name is not found
        Pre-conditions: directory contains nEntryCount valid entries
                        sName is a null-terminated string
                        Comparison is case-sensitive
*/



/* loadFromTextFile - Loads food establishment data from a text file into memory
        @param directory - array of foodEstablishmentType structures to store loaded data
        @param nEntryCount - pointer to integer that will receive the loaded entry count
        @return - void (no return value)
        Pre-condition: "foodEstablishments.txt" file must exist in the program directory
                        File must be properly formatted (see implementation details)
                        directory array must have sufficient capacity (MAX_ENTRIES)
                        displayLoadFailed() and displayLoadSuccess() functions must be available
                        delayOneSecond() function must be available
*/



/* saveToTextFile - Saves food establishment data from memory to a text file
        @param directory - array of foodEstablishmentType structures containing data to save
        @param nEntryCount - integer count of currently stored valid entries to save
        @return - void (no return value)
        Pre-condition: directory contains at least nEntryCount valid entries
                        Program has write permissions in the program directory
                        displaySaveFailed() and displaySaveSuccess() functions must be available
                        delayOneSecond() function must be available
*/



/* add - Adds a new food establishment entry to the directory
        @param directory - array of foodEstablishmentType where new entry will be added
        @param nEntryCount - pointer to current number of entries (will be incremented)
        Pre-conditions: directory is initialized with sufficient capacity (MAX_ENTRIES)
                        nEntryCount points to valid integer ≤ MAX_ENTRIES
                        All string constants (sLocation, sServiceMode, etc.) are properly defined
                        Helper functions (iClear, iSetColor, nameIsFound) are available
                        Terminal supports ANSI escape codes for formatting
*/



/* edit - Modifies an existing food establishment entry in the directory
        @param directory - pointer to array of food establishment records to modify
        @param nEntryCount - pointer to integer tracking current number of entries
        @return - void (no return value)
        Pre-condition: directory contains at least *nEntryCount initialized entries
                        *nEntryCount > 0 (at least one entry exists)
                        All strings in directory entries are properly null-terminated
                        MAX_LOCATIONCHOICES, MAX_SERVINGCHOICES etc. constants are properly defined
                        iClear() and iSetColor() functions are available for screen manipulation
*/



/* delete - Removes a food establishment entry from the directory
        @param directory - pointer to array of food establishment records
        @param nEntryCount - pointer to integer tracking current number of entries
        @return - void (no return value)
        Pre-condition: directory is initialized with at least *nEntryCount valid entries
                        *nEntryCount must be ≥ 0
                        All strings in directory entries are properly null-terminated
                        iClear() and iSetColor() functions are available for screen manipulation
*/



/* adminMode - Provides administrative interface for managing food establishment directory
        @param directory - Pointer to array of foodEstablishmentType structures
        @param nEntryCount - Pointer to current count of directory entries
        Pre-conditions: directory is properly initialized
                        nEntryCount points to valid integer representing current entries
                        displayAdminScreen(), add(), edit(), delete() functions are available
                        Console supports ANSI escape codes for display
*/



/* userMode - Allows users to search and filter food establishments by multiple criteria
        @param directory - pointer to array of food establishment records to search through
        @param nEntryCount - integer count of currently stored valid entries in the directory
        @return - void (no return value)
        Pre-condition: directory is initialized with at least nEntryCount valid entries
                        All string fields in directory entries are properly null-terminated
                        nEntryCount does not exceed MAX_ENTRIES
                        Required display functions (iClear, iSetColor) are properly implemented
*/



/* aboutPage - Displays the program's about information screen
        Pre-conditions: displayAboutScreen() function is properly implemented
                        Console is initialized and ready for output
*/