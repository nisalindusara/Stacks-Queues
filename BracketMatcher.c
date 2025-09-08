#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STACK_SIZE 100

char stack[STACK_SIZE];
int tos = -1;

int isEmpty()
{
    return tos == -1;
}

int isFull()
{
    return tos == STACK_SIZE - 1;
}

int push(char bracket)
{
    if(!isFull())
    {
        stack[++tos] = bracket;
        return 1;
    }
    else return 0;
}

int pop()
{
    if(!isEmpty()) return stack[tos--];
    else return -1;
}

const char* getInput()
{
    size_t size = 32;   //32 bits = 4 Bytes
    size_t len = 0;
    
    char* buffer = malloc(size);
    if(!buffer) return NULL;
    
    int ch;
    while ( (ch = getchar()) != '\n' && ch != EOF )
    {
        if(len + 1 >= size)
        {
            size *= 2;
            char *new_buffer = realloc(buffer, size);
            if(!new_buffer)
            {
                free(buffer);
                return NULL;
            }
            buffer = new_buffer;
        }
        buffer[len++] = ch;
    }
    buffer[len] = '\0';
    return buffer;
}

int main()
{
    const char* ptr = getInput();
    if(!ptr)
    {
        exit(1);
    }
    
    int numCharacters = strlen(ptr);
    for(int i = 0; i < numCharacters; i++)
    {
        char ch = *(ptr + i);
        if( ch == '{' || ch == '(' || ch == '[')
        {
            push(ch);
            printf("pushed char: %c\n", *(ptr+i));
        }
        else if(ch == '}' || ch == ')' || ch == ']')
        {
            switch(pop())
            {
                case '(': 
                    if(ch == ')') break;
                    else 
                    {
                        printf("The brackets are not in correct order.\n");
                        goto A;
                    }
                case '{': 
                    if(ch == '}') break;
                    else 
                    {
                        printf("The brackets are not in correct order.\n");
                        goto A;
                    }
                case '[': 
                    if(ch == ']') break;
                    else 
                    {
                        printf("The brackets are not in correct order.\n");
                        goto A;
                    }
            }
        }
    }
    printf("The brackets are in order");
    A:free((void*)ptr);
}