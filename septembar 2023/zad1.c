#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define N 10

int niz[N];
int zbirNiza;

sem_t zbir, randomUpis; //zbir je sem za glavnu, ovo za pomocnu nit

void *randomUpisBrojeva(void *arg)
{
    while(1) //beskonacna petlja
    {
        sem_wait(&randomUpis); //cekamo da je free

        if(zbirNiza>1000) //prekidamo drugu nit kad stigne do 1000 mora uslov u obe da bude da bi se prekinule
            break;

        for(int i=0; i<N; i++)
            niz[i]=rand() %200; //u niz se upise rand broj od 1 do 199

        sem_post(&zbir); //postavlja zbir na 1
    }

    return NULL;
}

int main()
{
    srand(time(NULL)); //sluzi da se rand fja zasniva na vremenu i onda daje drugacije rand brojeve pri pokretanju

    sem_init(&zbir, 0, 0);
    sem_init(&randomUpis, 0, 1);

    pthread_t drugaNit;
    pthread_create(&drugaNit, NULL, (void *)randomUpisBrojeva, NULL); //nis ne prosledimo nego ona kreira sama br

    do{
        sem_wait(&zbir);

        zbirNiza=0;
        for(int i=0;i<N; i++)
            zbirNiza+=niz[i];

        if(zbirNiza>=800)
            printf("\nZbir niza je veci od 800\n");
        else
            printf("\nZbir niza je manji od 800\n");

        sem_post(&randomUpis); //postavlja drugu nit

    }while(zbirNiza<=1000);

    printf("\nZbir niza je veci od 1000");

    pthread_join(drugaNit, NULL); //pridruzimo drugu nit glavnoj da dji unistimo zaj vljd tj da se ceka

    sem_destroy(&zbir);
    sem_destroy(&randomUpis);

    return 0;
}