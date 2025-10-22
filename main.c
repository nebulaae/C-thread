#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// Global thread IDs for Task 4
pthread_t thread1, thread2, thread3;

// Task 1: Two threads printing their own messages
void* thread_func(void* arg) {
    int thread_num = *(int*)arg;
    printf("Thread %d is started running\n", thread_num);
    return NULL;
}

// Task 2: Thread 1 - print numbers with your_id one by one
void* print_numbers(void* arg) {
    printf("start\n");
    for(int i = 2; i <= 5; i++) {
        printf("%d,", i);
        sleep(1); // Small delay to show sequential execution
    }
    printf("\n");
    printf("finish\n");
    return NULL;
}

// Task 2: Thread 2 - print characters H to L
void* print_characters(void* arg) {
    printf("start\n");
    for(char c = 'H'; c <= 'L'; c++) {
        printf("%c,", c);
        sleep(1);
    }
    printf("\n");
    printf("finish\n");
    return NULL;
}

// Task 2: Thread 3 - print your_name 5 times
void* print_name(void* arg) {
    printf("start\n");
    for(int i = 0; i < 5; i++) {
        printf("Alisher, ");
    }
    printf("\n");
    printf("finish\n");
    return NULL;
}

// Task 4: New thread function that prints a message
void* new_thread_func(void* arg) {
    printf("Here I am running a new thread\n");
    return NULL;
}

int main() {
    printf("=== TASK 1: Two Threads with Messages ===\n");
    pthread_t t1, t2;
    int num1 = 1, num2 = 2;
    
    pthread_create(&t1, NULL, thread_func, &num1);
    pthread_create(&t2, NULL, thread_func, &num2);
    
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    
    printf("\n=== TASK 2 & 3: Three Different Threads ===\n");
    
    // Create three threads
    pthread_create(&thread1, NULL, print_numbers, NULL);
    pthread_create(&thread2, NULL, print_characters, NULL);
    pthread_create(&thread3, NULL, print_name, NULL);
    
    // Task 3: Wait for all threads to finish
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);
    
    printf("\n=== TASK 4: Cancel and Create New Thread ===\n");
    
    // Create initial threads
    pthread_create(&thread1, NULL, print_numbers, NULL);
    pthread_create(&thread2, NULL, print_characters, NULL);
    pthread_create(&thread3, NULL, print_name, NULL);
    
    // Cancel thread 1
    pthread_cancel(thread1);
    
    // Create new thread (Thread 3) that performs a new task
    pthread_t new_thread;
    pthread_create(&new_thread, NULL, new_thread_func, NULL);
    
    // Wait for all active threads (including the new one)
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);
    pthread_join(new_thread, NULL);
    
    printf("\nAll tasks completed!\n");
    
    return 0;
}
