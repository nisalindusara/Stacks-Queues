#include "priorityQueue.h"

void enqueue(Queue* q, Task* task) 
{
    task->next = NULL;
    if (q->rear == NULL) 
    {
        q->front = q->rear = task;
    } 
    else 
    {
        q->rear->next = task;
        q->rear = task;
    }
}

Task* dequeue(Queue* q) 
{
    if (q->front == NULL) return NULL;
    Task* temp = q->front;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    return temp;
}

void addTask(Queue* highQ, Queue* medQ, Queue* lowQ, Queue* allQ, const char* name, Priority p) 
{
    Task* newTask = malloc(sizeof(Task));
    strcpy(newTask->name, name);
    newTask->priority = p;
    newTask->next = NULL;

    // Store in unified queue
    enqueue(allQ, newTask); 

    // Clone to priority queue
    Task* priorityTask = malloc(sizeof(Task));
    strcpy(priorityTask->name, name);
    priorityTask->priority = p;
    priorityTask->next = NULL;

    if (p == HIGH) 
    {
        enqueue(highQ, priorityTask);
    }
    else
    {
        if (p == MEDIUM) enqueue(medQ, priorityTask);
        else enqueue(lowQ, priorityTask);
    }
}

Task* dequeuePriority(Queue* highQ, Queue* medQ, Queue* lowQ) 
{
    if (highQ->front) return dequeue(highQ);
    if (medQ->front) return dequeue(medQ);
    if (lowQ->front) return dequeue(lowQ);
    return NULL;
}
