#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

int account_A = 1000;
int account_B = 1000;

pthread_mutex_t lock_A;
pthread_mutex_t lock_B;

void *transfer_A_to_B(void *arg) {
    pthread_mutex_lock(&lock_A);
    printf("thread 1: locked A, waiting for B...\n");
    usleep(1000);

    pthread_mutex_lock(&lock_B);
    account_A -= 100;
    account_B += 100;
    printf("thread 1: transfer complete\n");

    pthread_mutex_unlock(&lock_B);
    pthread_mutex_unlock(&lock_A);
    return NULL;
}

void *transfer_B_to_A(void *arg) {
    pthread_mutex_lock(&lock_B);
    printf("thread 2: locked B, waiting for A...\n");
    usleep(1000);

    pthread_mutex_lock(&lock_A);
    account_B -= 200;
    account_A += 200;
    printf("thread 2: transfer complete\n");

    pthread_mutex_unlock(&lock_A);
    pthread_mutex_unlock(&lock_B);
    return NULL;
}

int main() {
    pthread_mutex_init(&lock_A, NULL);
    pthread_mutex_init(&lock_B, NULL);

    pthread_t t1, t2;
    pthread_create(&t1, NULL, transfer_A_to_B, NULL);
    pthread_create(&t2, NULL, transfer_B_to_A, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("final -> A: %d, B: %d\n", account_A, account_B);

    pthread_mutex_destroy(&lock_A);
    pthread_mutex_destroy(&lock_B);
    return 0;
}
