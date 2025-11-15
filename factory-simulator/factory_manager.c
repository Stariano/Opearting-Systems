/* factory_manager.c */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <ctype.h>

/* Prototype of the process_manager entry point */
void *process_manager_thread(void *arg);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "[ERROR][factory_manager] Invalid file.\n");
        return -1;
    }
    FILE *f = fopen(argv[1], "r");
    if (!f) {
        fprintf(stderr, "[ERROR][factory_manager] Invalid file.\n");
        return -1;
    }

    int max_processes;
    if (fscanf(f, "%d", &max_processes) != 1 || max_processes <= 0) {
        fprintf(stderr, "[ERROR][factory_manager] Invalid file.\n");
        fclose(f);
        return -1;
    }

    int *ids    = malloc(sizeof(int) * max_processes);
    int *sizes  = malloc(sizeof(int) * max_processes);
    int *counts = malloc(sizeof(int) * max_processes);
    if (!ids || !sizes || !counts) {
        fprintf(stderr, "[ERROR][factory_manager] Invalid file.\n");
        fclose(f);
        return -1;
    }

    int num_belts = 0;
    while (num_belts < max_processes) {
        int bid, bsize, belem;
        int r = fscanf(f, "%d %d %d", &bid, &bsize, &belem);
        if (r == EOF) {
            break;
        }
        if (r != 3) {
            fprintf(stderr, "[ERROR][factory_manager] Invalid file.\n");
            fclose(f);
            return -1;
        }
        if (bsize <= 0 || belem < 0) {
            fprintf(stderr, "[ERROR][factory_manager] Invalid file.\n");
            fclose(f);
            return -1;
        }
        ids[num_belts]    = bid;
        sizes[num_belts]  = bsize;
        counts[num_belts] = belem;
        num_belts++;
    }

    if (num_belts == 0 || num_belts > max_processes) {
        fprintf(stderr, "[ERROR][factory_manager] Invalid file.\n");
        fclose(f);
        return -1;
    }

    /* Ensure no non‐whitespace remains in the file */
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (!isspace(c)) {
            fprintf(stderr, "[ERROR][factory_manager] Invalid file.\n");
            fclose(f);
            return -1;
        }
    }
    fclose(f);

    /* Set up semaphores for ordering */
    sem_t *start_sems = malloc(sizeof(sem_t) * num_belts);
    for (int i = 0; i < num_belts; i++) {
        sem_init(&start_sems[i], 0, (i == 0) ? 1 : 0);
    }

    /* Launch process_manager threads */
    pthread_t *threads = malloc(sizeof(pthread_t) * num_belts);
    struct {
        int id, belt_size, num_elements, index, total;
        sem_t *start_sems;
    } *args = malloc(sizeof(*args) * num_belts);

    for (int i = 0; i < num_belts; i++) {
        args[i].id           = ids[i];
        args[i].belt_size    = sizes[i];
        args[i].num_elements = counts[i];
        args[i].index        = i;
        args[i].total        = num_belts;
        args[i].start_sems   = start_sems;

        if (pthread_create(&threads[i], NULL, process_manager_thread, &args[i]) != 0) {
            fprintf(stderr, "[ERROR][factory_manager] Process_manager with id %d has been created.\n",
                    ids[i]);
        } else {
            printf("[OK][factory_manager] Process_manager with id %d has been created.\n",
                   ids[i]);
        }
    }

    /* Wait for them to finish */
    for (int i = 0; i < num_belts; i++) {
        void *retval;
        pthread_join(threads[i], &retval);
        if (retval == 0) {
            printf("[OK][factory_manager] Process_manager with id %d has finished.\n",
                   ids[i]);
        } else {
            fprintf(stderr, "[ERROR][factory_manager] Process_manager with id %d has finished with errors.\n",
                    ids[i]);
        }
    }

    printf("[OK][factory_manager] Finishing.\n");

    /* Cleanup */
    for (int i = 0; i < num_belts; i++) {
        sem_destroy(&start_sems[i]);
    }
    free(ids);
    free(sizes);
    free(counts);
    free(start_sems);
    free(threads);
    free(args);

    return 0;
}

