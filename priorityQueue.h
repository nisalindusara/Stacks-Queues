#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

//Libraries
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//enumerations
typedef enum { HIGH, MEDIUM, LOW } Priority;

//structures

typedef struct Task
{
    char name[50];
    Priority priority;
    struct Task* next;
} Task;

typedef struct Queue
{
    Task* front;
    Task* rear;
} Queue;

#endif