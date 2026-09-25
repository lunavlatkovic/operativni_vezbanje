#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

int S;
int N;

int frizer_zauzet=0; //0 slobodan, 1 zauzet
int trenutna_musterija=-1; //-1 je id trenutne musterije, na pocetku nema

int u_cekaonici=0;
int max_u_cekaonici=0;

int osisane=0;
int otisle=0;
int obradjene=0;

int *red; //niz koji ce da cuva redom kako su dolazile musterije?
//u main cemo da definisemo red da zauzima memoriju s puta size of int


pthread_mutex_t mutex;
pthread_cond_t ima_musterija; //sluzi za frizera da proverimo kad nema da firz spava

typedef struct{
    int id;
}Musterija;

//rad frizera
void *frizer(void *agr){
    //radi dok ne zavrsi sve musterije
    while(1){
        pthread_mutex_lock(&mutex);

        //dal je zavrsio
        if (obradjene == N) {
            pthread_mutex_unlock(&mutex);
            break;
        }
        //nema musterija
        if(trenutna_musterija==-1 && u_cekaonici==0){
            printf("Frizer spava.\n");
            pthread_cond_wait(&ima_musterija, &mutex);
            pthread_mutex_unlock(&mutex);

            continue;
        }
        //ako postoji musterija
        int id=trenutna_musterija;
        pthread_mutex_unlock(&mutex);

        printf("Musterija %d se sisa\n", id);

        sleep(1 + rand() % 3);

        printf("Musterija %d zavrsila.\n", id);

        pthread_mutex_lock(&mutex);

        osisane++;
        obradjene++;

        // Trenutna musterija je zavrsila
        trenutna_musterija = -1;
        frizer_zauzet = 0;

        // Ako neko ceka, uzimamo prvu musteriju iz reda
        if (u_cekaonici > 0) {

            int sledeca = red[0];

            for (int i = 0; i < u_cekaonici - 1; i++) {
                red[i] = red[i + 1];
            }

            u_cekaonici--;

            trenutna_musterija = sledeca;
            frizer_zauzet = 1;
        }

        pthread_mutex_unlock(&mutex);

    }
    return NULL;
}

//rad musterija
void *musterija(void *arg){
    Musterija *m=(Musterija *)arg;

    //dolazak u slucajnom trenutku [0,2], zato je 3
    sleep(radn() % 3);

    pthread_mutex_lock(&mutex);

    //kad stigne musterija prvo proveri dal je slobodan friz, ako ne ide da ceka ako moze, ako ne bega si
    //  !friz znaci false tj 0 je sto znaci slobodan je
    if(!frizer_zauzet){
        frizer_zauzet=1;
        trenutna_musterija=m->id;

        pthread_cond_signal(&ima_musterija); //signalira se da ima sad musterija, kad nema tad ce friz da spava
        pthread_mutex_unlock(&mutex);

        return NULL;
    }

    //ako je friz zauzet proveravamo cekaonicu
    if(u_cekaonici<S){
        red[u_cekaonici]=m->id; //dodajemo u red
        u_cekaonici++; //povecavamo indexe u redu 

        printf("Musterija %d ceka (u cekaonici: %d/%d)\n", m->id, u_cekaonici, S); //u cekaonici ima y/s ljudi

        //proveravamo klk ljudi sad ima
        if(u_cekaonici>max_u_cekaonici){
            max_u_cekaonici=u_cekaonici;
        }
        //posto je dosla nova musterija, saljemo signal
        pthread_cond_signal(&ima_musterija);
    }
    else{
        printf("Musterija %d otisla - nema mesta\n", m->id);
        otisle++;
        obradjene++;
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int maint(int arg, char *argv[]){

    red=malloc(S*sizeof(int));
    return 0;
}