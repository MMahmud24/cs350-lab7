#include <stdio.h>
#include <stdlib.h>
#include <pthread.h> // Compile with "-lpthread"

int total = 0; // to record total number of messages from the two threads
int print_counter = 0; 
pthread_t t1, t2;
pthread_mutex_t lock;

typedef struct {
    char **args;
    int argc;
    int thread_num;
} thread_args_t;

void * thread_work(void * arg) {
    thread_args_t *t_args = (thread_args_t *)arg;
    long self_counter = 0; // to record how many times printed by the current thread

    while (1) {
        pthread_mutex_lock(&lock);
        if (total <= 0) {
            pthread_mutex_unlock(&lock);
            break;
        }
        total--;
        print_counter++;
        int line_num = print_counter;
        pthread_mutex_unlock(&lock);

        printf("%d: In thread %d (TID=%lu): ", line_num, t_args->thread_num, (unsigned long)pthread_self());
        if (t_args->thread_num == 1) {
            for (int i = 0; i < t_args->argc; i++)
                printf("%s ", t_args->args[i]);
        } else {
            for (int i = t_args->argc - 1; i >= 0; i--)
                printf("%s ", t_args->args[i]);
        }
        printf("\n");
        self_counter++;
    }

    return (void *)self_counter;
}

int main(int argc, char * argv[]) {
    long t1_c = 0, t2_c = 0; // to record numbers of times printed by T1 and T2

    if (argc < 3) {
        printf("There must be 2 arguements following the binary!\n");
        return 0;
    }

    total = atoi(argv[1]);

    pthread_mutex_init(&lock, NULL);

    thread_args_t args1 = { argv + 2, argc - 2, 1 };
    thread_args_t args2 = { argv + 2, argc - 2, 2 };

    pthread_create(&t1, NULL, thread_work, &args1);
    pthread_create(&t2, NULL, thread_work, &args2);
    pthread_join(t1, (void **)&t1_c);
    pthread_join(t2, (void **)&t2_c);

    pthread_mutex_destroy(&lock);

    printf("In main thread: T1 printed %ld times. T2 printed %ld times.\n", t1_c, t2_c);

    return 0;
}
