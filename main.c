#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE_E          256
#define SIZE_V          SIZE_E/2
#define TRUE            1==1
#define FALSE           !TRUE

typedef struct equation_split {
    int values[SIZE_V]; //Stores the values which are in the equation
    unsigned int counterV;
    char operators[SIZE_V]; //Stores the operators found in the equation
    unsigned int counterO;
    int answer; //Stores the current sum/product/quotient/difference
} e_split;

typedef enum {
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_RPAREN,
    TOKEN_LPAREN
} TokenType;

//Returns an integer value for which operator is used
int whichOperator(char operator)
{
    switch (operator)  {
        case '+':
            return 1;
        case '-':
            return 2;
        case 'd':
            return 3;
        case '*':
            return 4;
        default:
            return 0;
    }
    return -1;
}

//Returns the calculation between two values
//Must be given an integer value to recognize which operator to use
float stepCalculation(float a, float b, char op)
{
    int operator = whichOperator(op);
    printf("%d\n", operator);
    switch (operator)  {
        case 1:
            return a+b;
        case 2:
            return a-b;
        case 3:
            return a/b;
        case 4:
            return a*b;
        default:
            printf("No operator given!\n");
            return 0.0;
    }
    printf("Error!");
    return -1.0;
}

//Splits operators from values in the equation given
e_split sortEquation(char e_input[SIZE_E])
{
    e_split equation;
    equation.counterO = 0;
    equation.counterV = 0;
    int num = 0;

    int counter = 0;    //Itterates through the array
    int building_number = FALSE;    //Checks to see if array is building a number

    while(e_input[counter] != '\0') {
        //Builds the number
        if(isdigit((unsigned char)e_input[counter]) == TRUE) {
            building_number = TRUE;
            num = num * 10 + (int)(e_input[counter] - 48);  //Follow the logic yourself
        }
        else {
            if(building_number) {
                equation.values[equation.counterV++] = num; //Puts number in value array
                building_number = FALSE;
                num = 0;
            }
            if(whichOperator(e_input[counter]) != 0) {
                equation.operators[equation.counterO] = e_input[counter];   //Puts operator in operator array
                equation.counterO++;
            }
        }   
        counter++;     
    }

    //If last input in a value
    if (building_number) {
        equation.values[equation.counterV++] = num;
    }

    return equation;
}

int main(void)
{
    printf("\t\t(+/-/*/d (for division) DO NOT USE SPACE)\n");

    char equation_input[SIZE_E];
    
    printf("Input equation: ");
    scanf("%s", &equation_input);

    sortEquation(equation_input);
    
    return 0;
}