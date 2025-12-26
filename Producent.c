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
int prod_txt_fd = -1;
int shm = -1;
SegmentPD* mapped_shm = NULL;
sem_t *sem_producent = NULL;
sem_t *sem_konsument = NULL;

int main(int argc, char *argv[]) 
{
    if (argc != 5) 
    {
        error_handler("Wrong number of arguments in main (producent)");
    }

    char *prod_txt = argv[1];
    char *prod_sem_name = argv[2];
    char *kons_sem_name = argv[3];
    char *shm_name = argv[4];

    //atexit
    if(atexit(atexit_handler) != 0) 
    {
        atexit_handler();   
        error_handler("atexit error (producent)");
    }

    //Signal error
    if(signal(SIGINT, sig_handler) == SIG_ERR) 
    {
        error_handler("signal error");
    }

    //Opening file
    prod_txt_fd = open(prod_txt, O_RDONLY, 0644);
    if(prod_txt_fd == -1) 
    {
        error_handler("open error (producent)");
    }

    //Shared memory 
    shm = open_shm(shm_name);
    SegmentPD *mapped_shm = map_shm(shm, PROT_WRITE);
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
    int read_bytes = 0;

    while((read_bytes = read(prod_txt_fd, buffer, NELE-1)) > 0) 
    {
        buffer[read_bytes] = '\0';

        wait_sem(sem_producent);

        strncpy(mapped_shm->bufor[mapped_shm->wstaw], buffer, NELE);

        printf("| -[PROD]- | Sem value: %2d | Index: %2d | ", value_sem(sem_producent), mapped_shm->wstaw);
        printf("Size: %ldB | Text: %s |\n", strlen(mapped_shm->bufor[mapped_shm->wstaw]), mapped_shm->bufor[mapped_shm->wstaw]);

        mapped_shm->wstaw = (mapped_shm->wstaw + 1) % NBUF;
        
        post_sem(sem_konsument);
    }
    
    //Sending '\0'
    wait_sem(sem_producent);

    strcpy(mapped_shm->bufor[mapped_shm->wstaw], "");
    
    printf("| -[KONS]- | Sem value: %2d | Index: %2d | ", value_sem(sem_konsument), mapped_shm->wstaw);
    printf("Size: %ldB | Text: %4s |\n", strlen(mapped_shm->bufor[mapped_shm->wstaw]), mapped_shm->bufor[mapped_shm->wstaw]);

    mapped_shm->wstaw = (mapped_shm->wstaw + 1) % NELE;

    post_sem(sem_konsument);
    
    printf("-----------------===={ PRODUCENT FINISHED }====-----------------\n");
    return 0;
}


//atexit
void atexit_handler() 
{
    if(prod_txt_fd != -1) 
    {
        if(close(prod_txt_fd) == -1) 
        {
            error_handler("close error (producent)");
        }
    }

    //Removing shared memory
    unmap_shm(mapped_shm);
    close_shm(shm);

    //Removing semaphores
    close_sem(sem_producent);
    close_sem(sem_konsument);
}