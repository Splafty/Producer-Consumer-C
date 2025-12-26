#include <semaphore.h>
sem_t *create_sem(char *name, int value);
sem_t *open_sem(char *name);
int value_sem(sem_t *sem);
void post_sem(sem_t *sem);
void wait_sem(sem_t *sem);
void close_sem(sem_t *sem);
void unlink_sem(char *name);
void remove_sem(char *name, sem_t *sem);