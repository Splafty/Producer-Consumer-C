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
#include <string.h>

//atexit
void atexit_handler(); 

//Global variables
char* prod_sem_name = NULL;
char* kons_sem_name = NULL;
char* shm_name = NULL;

int main(int argc, char *argv[])
{
    if (argc != 8) 
    {
        error_handler("Wrong number of arguments in main (cw7)");
    }

    char *prod_program_name = argv[1];
    char *kons_program_name = argv[2];
    char *prod_txt = argv[3];
    char *kons_txt = argv[4];
    prod_sem_name = argv[5];
    kons_sem_name = argv[6];
    shm_name = argv[7];

    //atexit
    if(atexit(atexit_handler) != 0) 
    {
        atexit_handler();   
        error_handler("atexit error (cw7)");
    }

    //Signal error
    if(signal(SIGINT, sig_handler) == SIG_ERR) 
    {
        error_handler("signal error");
    }

    //Formatting
    printf("-----------------------===={ PROJECT }====----------------------\n");

    //Create shared memory
    create_shm(shm_name, sizeof(SegmentPD));

    //Create producent semaphore
    sem_t *prod_sem_pointer = create_sem(prod_sem_name, NBUF);
    printf("| Value of the created semaphore:   %16d           |\n", value_sem(prod_sem_pointer));
    printf("| Address of the created semaphore: %16p           |\n", (void *)prod_sem_pointer);

    //Create konsument semaphore
    sem_t *kons_sem_pointer = create_sem(kons_sem_name, 0);
    printf("| Value of the created semaphore:   %16d           |\n", value_sem(kons_sem_pointer));
    printf("| Address of the created semaphore: %16p           |\n", (void *)kons_sem_pointer);

    //Formatting
    printf("-----------------------===={ PROD/KONS }====--------------------\n");

    //Producent file path
    char prod_path[50];
    if(snprintf(prod_path, 50, "./%s", prod_program_name) < 0) 
    {
        error_handler("producent path error");
    }

    //Konsument file path
    char kons_path[50];
    if(snprintf(kons_path, 50, "./%s", kons_program_name) < 0) 
    {
        error_handler("konsument path error");
    }

    //Launching Producent
    switch(fork()) 
    {
        case -1:
            error_handler("fork 1 error");
        case 0:
            execlp(prod_path, prod_program_name, prod_txt, prod_sem_name, kons_sem_name, shm_name, NULL);
            error_handler("producent exec error");
    }

    //Launching Konsument
    switch(fork()) 
    {
        case -1:
            error_handler("fork 2 error");
        case 0:
            execlp(kons_path, kons_program_name, kons_txt, prod_sem_name, kons_sem_name, shm_name, NULL);
            error_handler("konsument exec error");
    }

    while(wait(NULL) != -1); //Waiting for child processes
    return 0;
}

void atexit_handler() 
{
    //Removing shared memory
    if(shm_name != NULL) 
    {
        delete_shm(shm_name);
    }

    //Removing semaphores
    if(prod_sem_name != NULL)
    {
        unlink_sem(prod_sem_name);
    }

    if(kons_sem_name != NULL)
    {  
        unlink_sem(kons_sem_name);
    }
}