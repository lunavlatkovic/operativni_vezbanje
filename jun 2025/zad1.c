#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define SIZE 4

int buffer[SIZE];
int suma=0;

sem_t drugaNit;
sem_t prvaNit; //main

//generise brojeve i redja u bafer , proizvodjac
void *producer(void *arg){
    (void) arg; //da ne bi dalo upozorenje sto ne koristimo ulazni arg

    while(1){
        sem_wait(&drugaNit); //ako je vr 1 onda ce proci i posle smanjiti na 0
        if(suma>250){
            break;
        }
        for(int i=0; i<SIZE; i++){
            buffer[i]=rand() % 100; //0-100
        }
        sem_post(&prvaNit); //stvalja vr prve niti na 1 sot znaci da moze ona da radi
    }

    return NULL;
}

//customer cita br iz bafera i sabira ih
int main(){
    srand((unsigned)time(NULL));

    sem_init(&prvaNit, 0, 0);
    sem_init(&drugaNit, 0, 1);

    pthread_t prod;
    pthread_create(&prod, NULL, producer, NULL);

    while(1){
        sem_wait(&prvaNit);
        suma=0;

        for(int i=0; i<SIZE; i++){
            suma+=buffer[i];
        }
        if(suma<50)
            printf("Zbir skupa = %d -> Zbir je MANJI od 50\n", suma);
        else
            printf("Zbir skupa = %d -> Zbir je VECI ILI JEDNAK od 50\n", suma);

        if(suma>250){
            sem_post(&drugaNit);
            break;
        }
        sem_post(&drugaNit);//ovo se desava ako NIJE 250 
        
    }

    pthread_join(prod, NULL);
    sem_destroy(&drugaNit);
    sem_destroy(&prvaNit);

    printf("Kraj: kumulativni zbir > 250 (=%d)\n", suma);

    return 0;
}