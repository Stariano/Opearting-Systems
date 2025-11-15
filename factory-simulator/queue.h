/* queue.h */

#ifndef QUEUE_H
#define QUEUE_H

/* Element stored in the belt */
struct element {
    int num_edition;  /* order of creation */
    int id_belt;      /* belt identifier */
    int last;         /* 1 if this is the last element, else 0 */
};

typedef struct queue queue_t;

/* Initialize a queue with capacity num_elements.
 * Returns a pointer to the queue, or NULL on error. */
queue_t* queue_init(int num_elements);

/* Destroy the queue and free resources.
 * Returns 0 on success, -1 on error. */
int queue_destroy(queue_t *q);

/* Insert an element into the queue (blocks if full).
 * Returns 0 on success, -1 on error. */
int queue_put(queue_t *q, struct element *elem);

/* Remove an element from the queue (blocks if empty).
 * Returns pointer to element on success, NULL on error. */
struct element* queue_get(queue_t *q);

/* Returns 1 if queue is empty, 0 otherwise; -1 on error */
int queue_empty(queue_t *q);

/* Returns 1 if queue is full, 0 otherwise; -1 on error */
int queue_full(queue_t *q);

#endif /* QUEUE_H */

