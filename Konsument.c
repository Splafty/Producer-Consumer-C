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
int kons_txt_fd = -1;
int shm = -1;
SegmentPD *mapped_shm = NULL;
sem_t *sem_producent = NULL;
sem_t *sem_konsument = NULL;

int main(int argc, char *argv[])
{
    if (argc != 5) 
    {
        error_handler("Wrong number of arguments in main (konsument)");
    }

    char *kons_txt = argv[1];
    char *prod_sem_name = argv[2];
    char *kons_sem_name = argv[3];
    char *shm_name = argv[4];

    //atexit
    if(atexit(atexit_handler) != 0) 
    {
        atexit_handler();   
        error_handler("atexit error (konsument)");
    }

    //Signal error
    if(signal(SIGINT, sig_handler) == SIG_ERR) 
    {
        error_handler("signal error (konsument)");
    }

    //Opening file
    kons_txt_fd = open(kons_txt, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if(kons_txt_fd == -1) 
    {
        error_handler("open error (konsument)");
    }

    //Shared memory 
    shm = open_shm(shm_name);
    SegmentPD *mapped_shm = map_shm(shm, PROT_READ | PROT_WRITE);
    printf("----------------------------------------------------------------\n");
    printf("| Descriptor of the opened SHM:     %16d           |\n", shm);

    //Semaphores
    sem_producent = open_sem(prod_sem_name);
    printf("| Address of the created semaphore: %16p           |\n", (void *)sem_producent);
    sem_konsument = open_sem(kons_sem_name);
    printf("| Address of the created semaphore: %16p           |\n", (void *)sem_konsument);
    printf("----------------------------------------------------------------\n");

    //Buffer
    char buffer[NELE];
    int written_bytes = 0;
    
    while(1) 
    {
        wait_sem(sem_konsument);

        printf("| -[KONS]- | Sem value: %2d | Index: %2d | ", value_sem(sem_konsument), mapped_shm->wyjmij);
        printf("Size: %ldB | Text: %4s |\n", strlen(mapped_shm->bufor[mapped_shm->wyjmij]), mapped_shm->bufor[mapped_shm->wyjmij]);

        strncpy(buffer, mapped_shm->bufor[mapped_shm->wyjmij], NELE);
        mapped_shm->wyjmij = (mapped_shm->wyjmij + 1) % NBUF;

        post_sem(sem_producent);

        //Chceck if finished
        if(strlen(buffer) == 0) 
        {
            break;
        }

        //Writing to file
        if((written_bytes = write(kons_txt_fd, buffer, strlen(buffer))) != strlen(buffer)) 
        {
            error_handler("write error (konsument)");
        }

        sleep(rand() % 2);
    }

    printf("-----------------===={ KONSUMENT FINISHED }====-----------------\n");
    return 0;
}


//atexit
void atexit_handler() 
{
    if(kons_txt_fd != -1) 
    {
        if(close(kons_txt_fd) == -1) 
        {
            error_handler("close error (konsument)");
        }
    }

    //Removing shared memory
    unmap_shm(mapped_shm);
    close_shm(shm);

    //Removing semaphores
    close_sem(sem_producent);
    close_sem(sem_konsument);
}