#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

pthread_mutex_t resourceA;
pthread_mutex_t resourceB;

volatile int progress_counter = 0;

void random_delay() {
    usleep((rand() % 300 + 50) * 1000);
}

void* print_numbers(void* arg) {
    int i = 1;
    while (1) {
        random_delay();

        pthread_mutex_lock(&resourceA);
        printf("[Numbers] Locked A | %d\n", i++);
        fflush(stdout);

        random_delay();

        pthread_mutex_lock(&resourceB);
        printf("[Numbers] Locked B\n");

        progress_counter++;

        pthread_mutex_unlock(&resourceB);
        pthread_mutex_unlock(&resourceA);
    }
    return NULL;
}

void* print_suhas(void* arg) {
    while (1) {
        random_delay();

        pthread_mutex_lock(&resourceA);
        printf("[Suhas] Locked A | suhas...\n");
        fflush(stdout);

        random_delay();

        pthread_mutex_lock(&resourceB);
        printf("[Suhas] Locked B\n");

        progress_counter++;

        pthread_mutex_unlock(&resourceB);
        pthread_mutex_unlock(&resourceA);
    }
    return NULL;
}

void* watchdog(void* arg) {
    int last_progress = 0;

    while (1) {
        sleep(2);

        if (progress_counter == last_progress) {
            printf("\n⚠️ WATCHDOG: No progress detected (possible stall)!\n");
        } else {
            printf("[Watchdog] System healthy. Progress=%d\n", progress_counter);
        }

        last_progress = progress_counter;
        fflush(stdout);
    }
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;

    srand(time(NULL));

    pthread_mutex_init(&resourceA, NULL);
    pthread_mutex_init(&resourceB, NULL);

    pthread_create(&t1, NULL, print_numbers, NULL);
    pthread_create(&t2, NULL, print_suhas, NULL);
    pthread_create(&t3, NULL, watchdog, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    pthread_mutex_destroy(&resourceA);
    pthread_mutex_destroy(&resourceB);

    return 0;
}
