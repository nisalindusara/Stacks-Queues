#include <string.h>
#include <stdio.h>

#define NUM_STACK_SIZE 20

int operandStackOne[NUM_STACK_SIZE];
int operandStackTwo[NUM_STACK_SIZE];
int resultStack[NUM_STACK_SIZE];

int tosOne = -1, tosTwo = -1, tosResult = -1;

int isEmpty(int tos)
{
    return tos == -1;
}

int isFull(int tos)
{
    return tos == NUM_STACK_SIZE - 1;
}

int push(int* stack, int* tos, int value)
{
    if(!isFull(*tos))
    {
        (*tos)++;
        *( stack + (*tos) ) = value;
        return 1;
    }
    else return 0;
}

int pop(int* stack, int* tos)
{
    if(!isEmpty(*tos))
    {
        (*tos)--;
        return *(stack+(*tos+1));
    }
    else return -1;
}

int main()
{
    int operandOne;
    printf("Enter number one: ");
    scanf("%d", &operandOne);
    
    char operandOneStr[50];
    sprintf(operandOneStr, "%d", operandOne);

    int operandTwo;
    printf("Enter number two: ");
    scanf("%d", &operandTwo);

    char operandTwoStr[50];
    sprintf(operandTwoStr, "%d", operandTwo);
    //test code
    for(int i = 0; i < strlen(operandOneStr); i++)
    {
        printf("%c\n", operandOneStr[i]);
    }

    for(int i = 0; i < strlen(operandOneStr); i++)
    {
        push(operandStackOne, &tosOne, (int)(operandOneStr[i] - '0'));
    }

    for(int i = 0; i < strlen(operandTwoStr); i++)
    {
        push(operandStackTwo, &tosTwo, (int)(operandTwoStr[i] - '0'));
    }

    int minDigits;
    if(strlen(operandOneStr)>strlen(operandTwoStr)) minDigits = strlen(operandTwoStr);
    else minDigits = strlen(operandOneStr);

    int result, carry = 0;   
    for(int i = 0; i < minDigits; i++)
    {
        result = pop(operandStackOne, &tosOne) + pop(operandStackTwo, &tosTwo);
        
        if ( result >= 10)
        { 
            carry = 1; 
            result -= 10;
        }
        else 
        {
            carry = 0;
        }
        printf("%d\n", result);
        push(resultStack, &tosResult, result);
    }
    while (!isEmpty(tosOne))
    {
        result = pop(operandStackOne, &tosOne) + carry;
        carry = (result >= 10) ? 1 : 0;
        if (carry) result -= 10;
        push(resultStack, &tosResult, result);
    }

    while (!isEmpty(tosTwo))
    {
        result = pop(operandStackTwo, &tosTwo) + carry;
        carry = (result >= 10) ? 1 : 0;
        if (carry) result -= 10;
        push(resultStack, &tosResult, result);
    }
    if (carry)  push(resultStack, &tosResult, carry);



    for(int i = tosResult; i>=0; i--)
    {
        printf("%d", pop(resultStack, &tosResult));
    }
    printf("\n");
    
}