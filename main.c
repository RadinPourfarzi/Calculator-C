#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE_E          256
#define SIZE_V          SIZE_E/2
#define TRUE            1==1
#define FALSE           !TRUE

float parseTerm();
float parseTerm();
float parseNumber();
float parseFactor();
void skipWhiteSpaces();
float parseExpression();
int whichOperator(char operator);
float stepCalculation(float a, float b, char op);

const char *input;
const char **input_head_ptr;

void skipWhiteSpaces()
{
    while(*input == ' ') {  input++;  }
}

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

float parseNumber()
{
    skipWhiteSpaces();
    float value = 0;

    if(!isdigit((unsigned char)*input)) {
        printf("Expected Number! Got %c at %p\n", *input, input);
        return -101;
    }

    while(isdigit((unsigned char)(*input))) {
        value = value * 10 + (*input - '0');
        input++;
    }
    return value;
}

float parseFactor()
{
    skipWhiteSpaces();

    if(*input == '-') {
        input++;
        return -1 * parseFactor();
    }

    if(*input == '(') {
        input++;
        float value = parseExpression();
        skipWhiteSpaces();

        if(*input != ')') {
            printf("Missing closing parenthesis!");
        }
        else {
            input++;
        }
        return value;
    }

    return parseNumber();
}

float parseTerm()
{
    float value = parseFactor();

    while(TRUE) {
        skipWhiteSpaces();

        if(*input == '*' || *input == 'd') {
            char op = *input;
            input++;
            float rhs = parseFactor();
            value = stepCalculation(value, rhs, op);
        }
        else {
            break;
        }
    }
    return value;
}

float parseExpression()
{
    float value = parseTerm();

    while(TRUE) {
        skipWhiteSpaces();

        if(*input == '+' || *input == '-') {
            char op = *input;
            input++;
            float rhs = parseTerm();
            value = stepCalculation(value, rhs, op);
        }
        else {
            break;
        }
    }
    return value;
}

int main(void)
{
    printf("\t\t(+/-/*/d (for division) DO NOT USE SPACE)\n");

    char equation_input[SIZE_E];

    printf("Input equation: ");
    scanf("%255s", equation_input);

    input = equation_input;
    input_head_ptr = &input;

    float result = parseExpression();

    printf("Answer: %.2f\n", result);
    return 0;
}