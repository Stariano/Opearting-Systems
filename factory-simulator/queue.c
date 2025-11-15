/* queue.c */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "queue.h"

struct queue {
    struct element **buffer;  
    int capacity;
    int count;
    int head;
    int tail;
    pthread_mutex_t mutex;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
};

queue_t* queue_init(int size) {
    queue_t *q = malloc(sizeof(queue_t));
    if (!q) {
        fprintf(stderr, "[ERROR][queue] There was an error while using queue.\n");
        return NULL;
    }
    q->buffer = malloc(sizeof(struct element*) * size);
    if (!q->buffer) {
        free(q);
        fprintf(stderr, "[ERROR][queue] There was an error while using queue.\n");
        return NULL;
    }
    q->capacity = size;
    q->count = 0;
    q->head = 0;
    q->tail = 0;
    if (pthread_mutex_init(&q->mutex, NULL) != 0 ||
        pthread_cond_init(&q->not_full, NULL) != 0 ||
        pthread_cond_init(&q->not_empty, NULL) != 0) {
        free(q->buffer);
        free(q);
        fprintf(stderr, "[ERROR][queue] There was an error while using queue.\n");
        return NULL;
    }
    return q;
}

int queue_destroy(queue_t *q) {
    if (!q) return -1;
    if (pthread_mutex_destroy(&q->mutex) != 0 ||
        pthread_cond_destroy(&q->not_full) != 0 ||
        pthread_cond_destroy(&q->not_empty) != 0) {
        fprintf(stderr, "[ERROR][queue] There was an error while using queue.\n");
        return -1;
    }
    free(q->buffer);
    free(q);
    return 0;
}

int queue_put(queue_t *q, struct element *ele) {
    if (pthread_mutex_lock(&q->mutex) != 0) {
        fprintf(stderr, "[ERROR][queue] There was an error while using queue with id: %d.\n",
                ele->id_belt);
        return -1;
    }
    while (q->count == q->capacity) {
        if (pthread_cond_wait(&q->not_full, &q->mutex) != 0) {
            pthread_mutex_unlock(&q->mutex);
            fprintf(stderr, "[ERROR][queue] There was an error while using queue with id: %d.\n",
                    ele->id_belt);
            return -1;
        }
    }
    q->buffer[q->tail] = ele;
    q->tail = (q->tail + 1) % q->capacity;
    q->count++;
    printf("[OK][queue] Introduced element with id %d in belt %d.\n",
           ele->num_edition, ele->id_belt);
    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->mutex);
    return 0;
}

struct element* queue_get(queue_t *q) {
    if (pthread_mutex_lock(&q->mutex) != 0) {
        fprintf(stderr, "[ERROR][queue] There was an error while using queue.\n");
        return NULL;
    }
    while (q->count == 0) {
        if (pthread_cond_wait(&q->not_empty, &q->mutex) != 0) {
            pthread_mutex_unlock(&q->mutex);
            fprintf(stderr, "[ERROR][queue] There was an error while using queue.\n");
            return NULL;
        }
    }
    struct element *ele = q->buffer[q->head];
    q->head = (q->head + 1) % q->capacity;
    q->count--;
    printf("[OK][queue] Obtained element with id %d in belt %d.\n",
           ele->num_edition, ele->id_belt);
    pthread_cond_signal(&q->not_full);
    pthread_mutex_unlock(&q->mutex);
    return ele;
}

int queue_empty(queue_t *q) {
    if (pthread_mutex_lock(&q->mutex) != 0) {
        fprintf(stderr, "[ERROR][queue] There was an error while using queue.\n");
        return -1;
    }
    int empty = (q->count == 0);
    pthread_mutex_unlock(&q->mutex);
    return empty;
}

int queue_full(queue_t *q) {
    if (pthread_mutex_lock(&q->mutex) != 0) {
        fprintf(stderr, "[ERROR][queue] There was an error while using queue.\n");
        return -1;
    }
    int full = (q->count == q->capacity);
    pthread_mutex_unlock(&q->mutex);
    return full;
}

