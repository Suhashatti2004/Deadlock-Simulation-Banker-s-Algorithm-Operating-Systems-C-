#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

pthread_mutex_t resourceA;
pthread_mutex_t resourceB;

volatile int progress_counter = 0;

void random_delay() {
    usleep((rand() % 300 + 50) * 1000);  // 50ms to 350ms (tighter window → more races)
}

void* print_numbers(void* arg) {
    int i = 1;
    while (1) {
        random_delay();

        // 70% chance to take A then B, 30% chance to take B then A
        if (rand() % 10 < 7) {
            pthread_mutex_lock(&resourceA);
            printf("[Numbers] Locked A | %d\n", i++);
            fflush(stdout);

            random_delay();

            printf("[Numbers] Trying to lock B\n");
            pthread_mutex_lock(&resourceB);  // can deadlock
            printf("[Numbers] Locked B\n");

            pthread_mutex_unlock(&resourceB);
            pthread_mutex_unlock(&resourceA);
        } else {
            pthread_mutex_lock(&resourceB);
            printf("[Numbers] Locked B | %d\n", i++);
            fflush(stdout);

            random_delay();

            printf("[Numbers] Trying to lock A\n");
            pthread_mutex_lock(&resourceA);  // can deadlock
            printf("[Numbers] Locked A\n");

            pthread_mutex_unlock(&resourceA);
            pthread_mutex_unlock(&resourceB);
        }

        progress_counter++;
    }
    return NULL;
}

void* print_suhas(void* arg) {
    while (1) {
        random_delay();

        // Opposite bias to increase circular wait probability
        if (rand() % 10 < 7) {
            pthread_mutex_lock(&resourceB);
            printf("[Suhas] Locked B | suhas...\n");
            fflush(stdout);

            random_delay();

            printf("[Suhas] Trying to lock A\n");
            pthread_mutex_lock(&resourceA);  // can deadlock
            printf("[Suhas] Locked A\n");

            pthread_mutex_unlock(&resourceA);
            pthread_mutex_unlock(&resourceB);
        } else {
            pthread_mutex_lock(&resourceA);
            printf("[Suhas] Locked A | suhas...\n");
            fflush(stdout);

            random_delay();

            printf("[Suhas] Trying to lock B\n");
            pthread_mutex_lock(&resourceB);  // can deadlock
            printf("[Suhas] Locked B\n");

            pthread_mutex_unlock(&resourceB);
            pthread_mutex_unlock(&resourceA);
        }

        progress_counter++;
    }
    return NULL;
}

void* watchdog(void* arg) {
    int last_progress = 0;

    while (1) {
        sleep(2);

        if (progress_counter == last_progress) {
            printf("\n⚠️ WATCHDOG: No progress detected. Deadlock CONFIRMED.\n");
            fflush(stdout);
        } else {
            printf("[Watchdog] System healthy. Progress=%d\n", progress_counter);
            fflush(stdout);
        }

        last_progress = progress_counter;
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
