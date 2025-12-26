#define NBUF 20 //Buffer element size
#define NELE 5 //Buffer size

//Shared memory segment
typedef struct
{
    char bufor[NBUF][NELE];
    int wstaw, wyjmij;
} SegmentPD;

void error_handler(char *error_msg);
void create_shm(char* shm_name, int size);
int open_shm(char* name);
void close_shm(int shared_memory);
void delete_shm(char* name);
void remove_shm(char *name, int shared_memory);
SegmentPD* map_shm(int shm, int prot);
void unmap_shm(SegmentPD* ptr);
void close_all();
void sig_handler(int signum); 