#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

int g_var = 1;
pthread_mutex_t mid;
void * inc_function(void *);
void *dec_function(void *);

int main(int argc,char **argv){
    pthread_t ptInc, ptDec;
    pthread_mutex_init(&mid , NULL);

    pthread_create(&ptInc,NULL,inc_function,NULL);
    pthread_create(&ptDec,NULL,dec_function,NULL);
}