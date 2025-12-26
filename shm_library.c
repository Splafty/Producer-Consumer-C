#define _POSIX_C_SOURCE 200809L

#include "shm_library.h"
#include "sem_library.h"
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/wait.h>

//Error handler
void error_handler(char *error_msg) 
{
    perror(error_msg);
    exit(EXIT_FAILURE);
}

//Create shared memory
void create_shm(char* shm_name, int size) 
{
    int shared_memory = shm_open(shm_name, O_CREAT | O_EXCL | O_RDWR, 0644);
    if(shared_memory == -1) 
    {
        error_handler("create_shm error");
    }

    int size_shm = sizeof(SegmentPD);
    if(ftruncate(shared_memory, size_shm) == -1) 
    {
        error_handler("size_shm error");
    }

    printf("| Descriptor of the opened SHM: %d, Size: %d                   |\n", shared_memory, size_shm);
    close_shm(shared_memory);
}

//Open shared memory
int open_shm(char* name) 
{
    int shared_memory = shm_open(name, O_RDWR, 0644);
    if(shared_memory == -1) 
    {
        error_handler("open_shm error");
    }
    return shared_memory;
}

//Close shared memory
void close_shm(int shared_memory) 
{
    if(close(shared_memory) == -1) 
    {
        error_handler("close_shm error");
    }
}

//Delete shared memory
void delete_shm(char* name) 
{
    if(shm_unlink(name) == -1) 
    {
        error_handler("delete_shm error");
    }
}

//Remove shared memory
void remove_shm(char *name, int shared_memory)
{
    if(close(shared_memory) == -1) 
    {
        error_handler("close_shm error");
    }

    if(shm_unlink(name) == -1) 
    {
        error_handler("delete_shm error");
    }
}


//Map shared memory
SegmentPD* map_shm(int shm, int prot) 
{
    void* pointer = mmap(NULL, sizeof(SegmentPD), prot, MAP_SHARED, shm, 0);
    if(pointer == MAP_FAILED) 
    {
        error_handler("map_shm error");
    }
    return (SegmentPD*)pointer;
}

//Unmap shared memory
void unmap_shm(SegmentPD* pointer) 
{
    if(munmap(pointer, sizeof(SegmentPD)) == -1) 
    {
        error_handler("unmap_shm error");
    }
}

//Close all
void close_all()
{
    pid_t GID = getgid();
    kill(-GID, SIGTERM);
    printf("Closed all\n");
}

//Signal handler
void sig_handler(int signum) 
{
    printf("SIGINT intercepted, closing all\n");
    close_all();                 
    while(wait(NULL) != -1); //Waiting for child processes
    exit(EXIT_SUCCESS);   
}
