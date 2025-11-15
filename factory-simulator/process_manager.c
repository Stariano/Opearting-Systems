/* process_manager.c */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include "queue.h"

/* Arguments passed to each process_manager thread */
typedef struct {
    int id;
    int belt_size;
    int num_elements;
    int index;
    int total;
    sem_t *start_sems;
} pm_args_t;

/* Shared args for producer & consumer */
typedef struct {
    queue_t *queue;
    int id;
    int num_elements;
} worker_args_t;

/* Producer thread: creates elements and enqueues them */
static void* producer_fn(void *arg) {
    worker_args_t *w = arg;
    for (int i = 0; i < w->num_elements; i++) {
        struct element *e = malloc(sizeof(*e));
        if (!e) {
            fprintf(stderr, "[ERROR][queue] There was an error while using queue with id: %d.\n",
                    w->id);
            pthread_exit((void*)-1);
        }
        e->num_edition = i;
        e->id_belt     = w->id;
        e->last        = (i == w->num_elements - 1);
        if (queue_put(w->queue, e) != 0) {
            free(e);
            pthread_exit((void*)-1);
        }
    }
    pthread_exit(0);
}

/* Consumer thread: dequeues elements and frees them */
static void* consumer_fn(void *arg) {
    worker_args_t *w = arg;
    for (int i = 0; i < w->num_elements; i++) {
        struct element *e = queue_get(w->queue);
        if (!e) {
            pthread_exit((void*)-1);
        }
        free(e);
    }
    pthread_exit(0);
}

/* Entry point for each process_manager thread */
void *process_manager_thread(void *arg) {
    pm_args_t *args = arg;

    /* Enforce the ordering of waiting messages */
    sem_wait(&args->start_sems[args->index]);
    printf("[OK][process_manager] Process_manager with id %d waiting to produce %d elements.\n",
           args->id, args->num_elements);
    if (args->index + 1 < args->total) {
        sem_post(&args->start_sems[args->index + 1]);
    }

    /* Create the belt (queue) */
    queue_t *q = queue_init(args->belt_size);
    if (!q) {
        fprintf(stderr, "[ERROR][process_manager] There was an error executing process_manager with id %d.\n",
                args->id);
        pthread_exit((void*)-1);
    }
    printf("[OK][process_manager] Belt with id %d has been created with a maximum of %d elements.\n",
           args->id, args->belt_size);

    /* Spin up producer & consumer */
    pthread_t prod, cons;
    worker_args_t wargs = { .queue = q, .id = args->id, .num_elements = args->num_elements };
    if (pthread_create(&prod, NULL, producer_fn, &wargs) != 0 ||
        pthread_create(&cons, NULL, consumer_fn, &wargs) != 0) {
        fprintf(stderr, "[ERROR][process_manager] There was an error executing process_manager with id %d.\n",
                args->id);
        queue_destroy(q);
        pthread_exit((void*)-1);
    }

    /* Wait for them both */
    void *r1, *r2;
    pthread_join(prod, &r1);
    pthread_join(cons, &r2);
    if (r1 != 0 || r2 != 0) {
        fprintf(stderr, "[ERROR][process_manager] There was an error executing process_manager with id %d.\n",
                args->id);
        queue_destroy(q);
        pthread_exit((void*)-1);
    }

    printf("[OK][process_manager] Process_manager with id %d has produced %d elements.\n",
           args->id, args->num_elements);

    /* Clean up */
    if (queue_destroy(q) != 0) {
        fprintf(stderr, "[ERROR][process_manager] There was an error executing process_manager with id %d.\n",
                args->id);
        pthread_exit((void*)-1);
    }

    pthread_exit(0);
}

