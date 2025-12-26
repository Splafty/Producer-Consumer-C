#include "shm_library.h"
#include "sem_library.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/wait.h>

//Create semaphore
sem_t *create_sem(char *name, int value)
{
    sem_t *sem;
    sem = sem_open(name, O_CREAT | O_EXCL, 0644, value);
    if (sem == SEM_FAILED)
    {
        error_handler("create_sem error");
    }
    return sem;
}

//Open semaphore
sem_t *open_sem(char *name)
{
    sem_t *sem;
    sem = sem_open(name, O_CREAT);
    if (sem == SEM_FAILED)
    {
        error_handler("open_sem error");

    }
    return sem;
}

//Value of semaphore
int value_sem(sem_t *sem)
{
    int value;
    int result;
    result = sem_getvalue(sem, &value);
    if (result != 0)
    {
        error_handler("value_sem error");
    }

    return value;
}

//V(S) S++
void post_sem(sem_t *sem)
{
    int result;
    result = sem_post(sem);
    if (result != 0)
    {
        error_handler("post_sem error");
    }
}

//P(S) S--
void wait_sem(sem_t *sem)
{
    int result;
    result = sem_wait(sem);
    if (result != 0)
    {
        error_handler("wait_sem error");
    }
}

//Close semaphore
void close_sem(sem_t *sem)
{
    int result;
    result = sem_close(sem);
    if (result != 0)
    {
        error_handler("close_sem error");
    }
}

//Unlink semaphore
void unlink_sem(char *name)
{
    int result;
    result = sem_unlink(name);
    if (result != 0)
    {
        error_handler("unlink_sem error");
    }
}

//Remove semaphore
void remove_sem(char *name, sem_t *sem)
{
    int result1;
    int result2;

    result1 = sem_close(sem);
    if (result1 != 0)
    {
        error_handler("remove_sem_close error");
    }

    result2 = sem_unlink(name);
    if (result2 != 0)
    {
        error_handler("remove_sem_unlink error");
    }
}


