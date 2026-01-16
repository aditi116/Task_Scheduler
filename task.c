#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <windows.h>

typedef struct Task { 
    int id;                 
    int priority;           
    char description[200];  
    int isDone;             
    struct Task* next;      
} Task; 
typedef struct PriorityQueue { 
    Task* head;  
} PriorityQueue; 
Task* createTask(int id, int priority, const char* description) { 
    Task* newTask = (Task*)malloc(sizeof(Task)); 
    newTask->id = id; 
    newTask->priority = priority; 
    strncpy(newTask->description, description, 200); 
    newTask->next = NULL; 
    return newTask; 
} 
PriorityQueue* createPriorityQueue() { 
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue)); 
    pq->head = NULL; 
    return pq; 
} 
void addTask(PriorityQueue* pq, Task* task) { 
    if (pq->head == NULL || pq->head->priority > task->priority) { 
        task->next = pq->head; 
        pq->head = task; 
    } 
    else { 
        Task* current = pq->head; 
        while (current->next != NULL && current->next->priority <= task->priority) { 
            current = current->next; 
        } 
        task->next = current->next; 
        current->next = task; 
    } 
} 
Task* removeTask(PriorityQueue* pq, int id) { 
    if (pq->head == NULL) { 
    printf("No tasks to remove.\n"); 
    return NULL; 
    } 
    Task* current = pq->head; 
    Task* previous = NULL; 
    while (current != NULL && current->id != id) { 
        previous = current; 
        current = current->next; 
    } 
    if (current == NULL) { 
        printf("Task with ID %d not found.\n", id); 
        return NULL; 
    } 
    if (previous == NULL) { 
        pq->head = current->next;  
    } 
    else { 
    previous->next = current->next;  
    }
    printf("Task with ID %d removed successfully.\n", id); 
    return current;  
} 
void viewTasks(PriorityQueue* pq) { 
    if (pq->head == NULL) { 
        printf("No tasks available.\n"); 
        return; 
    } 
    Task* current = pq->head; 
    printf("Current Tasks:\n"); 
    while (current != NULL) { 
        printf("ID: %d, Priority: %d, Description: %s\n", current->id, current->priority, current->description); 
        current = current->next; 
    } 
} 
void executeTasks(PriorityQueue* pq) { 
    while (pq->head != NULL) { 
        Task* task = removeTask(pq, pq->head->id);  
        printf("Executing Task ID: %d, Description: %s\n", task->id, task->description); 
        free(task);  
    } 
} 
void showNextTask(PriorityQueue* pq) { 
    if (pq->head == NULL) { 
        printf("No tasks in the queue.\n"); 
        return; 
    } 
    printf("\nNext Task to Execute:\n"); 
    printf("ID: %d, Priority: %d, Description: %s\n",  
    pq->head->id,  
    pq->head->priority,  
    pq->head->description); 
} 
void markTaskAsDone(PriorityQueue* pq, int id) { 
    Task* current = pq->head; 
    Task* previous = NULL; 
    while (current != NULL) { 
        if (current->id == id) { 
            current->isDone = 1;  
            printf("Task with ID %d marked as done.\n", id); 
            if (previous == NULL) { 
                pq->head = current->next; 
            } 
            else { 
                previous->next = current->next; 
            } 
            free(current); 
            return;  
        } 
        previous = current; 
        current = current->next; 
    } 
    printf("Task with ID %d not found.\n", id); 
} 
int main() { 
    PriorityQueue* pq = createPriorityQueue(); 
    int choice; 
    do { 
        printf("\nTask Scheduler Menu:\n"); 
        printf("1. Add Task\n"); 
        printf("2. Remove Task\n"); 
        printf("3. Show Next Task\n"); 
        printf("4. View All Tasks\n"); 
        printf("5. Execute All Tasks\n"); 
        printf("6. Mark Task as Done\n"); 
        printf("7. Exit\n"); 
        printf("Enter your choice: "); 
        scanf("%d", &choice); 
        while (getchar() != '\n'); 
        if (choice == 1) { 
            int id, priority; 
            char description[256]; 
            printf("Enter Task ID: "); 
            scanf("%d", &id); 
            while (getchar() != '\n');  
            printf("Enter Task Description: "); 
            fgets(description, sizeof(description), stdin); 
            description[strcspn(description, "\n")] = 0;  
            printf("Enter Task Priority (1 being the lowest priority and 10 being the highest): "); 
            scanf("%d", &priority); 
            addTask(pq, createTask(id, priority, description)); 
            printf("Task added successfully!\n"); 
        } 
        else if (choice == 2) { 
            int id; 
            printf("Enter Task ID to remove: "); 
            scanf("%d", &id); 
            removeTask(pq, id); 
        } 
        else if (choice == 3) { 
            showNextTask(pq); 
        } 
        else if (choice == 4) {     
            viewTasks(pq); 
        } 
        else if (choice == 5) { 
            executeTasks(pq); 
            printf("All tasks have been executed.\n"); 
        } 
        else if (choice == 6) { 
            int id; 
            printf("Enter Task ID to mark as done: "); 
            scanf("%d", &id); 
            markTaskAsDone(pq, id); 
        } 
        else if (choice == 7) { 
            printf("Exiting program...\n"); 
            while (pq->head != NULL) { 
                Task* temp = pq->head; 
                pq->head = pq->head->next; 
                free(temp); 
            } 
            free(pq); 
        } 
        else { 
            printf("Invalid choice! Please try again.\n"); 
        } 
    } while (choice != 7); 
    return 0; 
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    return main();
} 