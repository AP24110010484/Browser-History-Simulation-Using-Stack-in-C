#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100
#define URL_LEN 256

char *stack_arr[MAX];
int top = -1;

// PUSH operation (Visit a new page)
void push(const char *url) {
    if (top >= MAX - 1) {
        printf("History is full.\n");
        return;
    }
    top++;
    stack_arr[top] = (char *)malloc(strlen(url) + 1);
    strcpy(stack_arr[top], url);
    printf("Visited: %s\n", url);
}

// POP operation (Go Back)
char *pop() {
    if (top < 0) {
        printf("No history to go back.\n");
        return NULL;
    }
    char *url = stack_arr[top];
    top--;
    return url;
}

// DISPLAY stack
void display() {
    if (top < 0) {
        printf("History is empty.\n");
        return;
    }
    printf("\n=== Browser History (Top = Most Recent) ===\n");
    for (int i = top; i >= 0; i--) {
        printf("[%d] %s\n", i, stack_arr[i]);
    }
    printf("===========================================\n");
}

// Free all allocated URLs
void free_stack() {
    for (int i = 0; i <= top; i++) {
        free(stack_arr[i]);
    }
}

int main() {
    int choice;
    char url[URL_LEN];
    char *last;

    while (1) {
        printf("\nMenu:\n");
        printf("1. Visit new page\n");
        printf("2. Back\n");
        printf("3. Show history\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {

            case 1:
                printf("Enter URL: ");
                fgets(url, URL_LEN, stdin);
                url[strcspn(url, "\n")] = '\0';
                push(url);
                break;

            case 2:
                last = pop();
                if (last) {
                    printf("Going back to: %s\n", last);
                    free(last);
                }
                break;

            case 3:
                display();
                break;

            case 4:
                free_stack();
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

