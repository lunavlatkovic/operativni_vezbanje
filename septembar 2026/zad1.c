#include <stdio.h> //print i scan
#include <stdlib.h> //niti
#include <pthread.h> //niti
#include <unistd.h> //pauza
#include <time.h>

#define SMER_LD 0 //LEVO --> DESNO
#define SMER_DL 1 //DESNO --> LEVO

int trenutni_smer=-1; //na pocetku -1, posle ili 1 ili 0 zavisi koji je smer na mostu
int vozila_na_mostu=0; //K
int max_vozila_na_mostu=0; 
int prelasci[2]={0,0}; //niz od 2 elemnta koji broji koliko je prelaska bilo levo desno (prvi element niza) i desno levo 

pthread_mutex_t mutex; //mutex koristimo jer ta nit koja je zakljucala samo ona moz da otkljuca 
//kod semafora moze i neka druga nit a ovde to ne smemo da dozvolimo
//mutex koristimo za muteral exclusion- u jendom trenutku samo jedan nit dira promenljivu, tj kad u zad imamo USLOV
//semafor koristimo za redosled kad jedn anit mora da ceka drugu da nes zavrsi, tj kad u zad imamo redosled kao neki nzm 

pthread_cond_t uslov;


//struktura za prosledjivanje podataka niti tj vozilu
typedef struct {
    int id;
    int smer;
} Vozilo; 

//ponasanje svake niti
void *simuliraj_vozilo(void *arg){
    Vozilo *v=(Vozilo *)arg;
    char *smer_str= (v->smer == SMER_LD) ? "L->D" : "D->L"; //smer mu dodelimo ld ako je 0 ako ne onda 1

    //ulazak na kriticnu sekciju, provera stanja mosta
    pthread_mutex_lock(&mutex); //prvo zakljucamo
    //DOK JE MOST ZAUZET I VOZILA IDU U SUPROTNOM SMERU, VOZILO CEKA
    while(trenutni_smer!=-1 && trenutni_smer!=v->smer){
        pthread_cond_wait(&uslov, &mutex);
    }

     if (trenutni_smer == -1) {

        trenutni_smer = v->smer;

    }
    
    vozila_na_mostu++;

    //azuriramo max vozila na mostu
    if(vozila_na_mostu>max_vozila_na_mostu){
        max_vozila_na_mostu=vozila_na_mostu;
    }

    printf("Vozilo %d (smer %s) uslo na most (trenutno na mostu: %d)\n", v->id, smer_str, vozila_na_mostu);

    pthread_mutex_unlock(&mutex);

    //simulacija prelaska mosta- nasumicno vreme 
    int vreme_prelaza=1+rand() %2;
    sleep(vreme_prelaza);

    //izlazak sa mosta
    pthread_mutex_lock(&mutex);
    vozila_na_mostu--;
    prelasci[v->smer]++;

    printf("Vozilo %d (smer %s) preslo most.\n", v->id, smer_str);

    //ako je poslednje vozilo napustilo most, resetujemo smer i budimo ostala vozila koja cekaju
    if(vozila_na_mostu==0){
        trenutni_smer=-1;
        pthread_cond_broadcast(&uslov);
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(int arg, char *argv[]){
    //mormao da rposledimo broj vozila kroz komandnu liniju, ovo 2 proverava da ima tacno 2 argmunta pri pokretanju
    if(arg !=2){
        //podsetnik da treba da se pored pokretanja unese i argument
        printf("Upotreba : %s <broj vozila> \n", argv[0]);
        return 1;
    }

    int N=atoi(argv[1]);
    if(N<=0){
        printf("Broj vozila N mora biti veći od 0.\n");
        return 1;
    }

    //inicijalizacija generatora slucajnih brojeva
    srand(time(NULL));

    pthread_t *niti=malloc(N*sizeof(pthread_t)); //pravimo dinamicki niz u mem za identifikatore niti, *niti je pkazivac na prvi el niza
    Vozilo *vozila=malloc(N*sizeof(Vozilo)); //alociramo mem za niz struktura vozilo

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&uslov, NULL);

    //kreiranje N vozila
    for(int i=0; i<N; i++){
        vozila[i].id=i+1; //voizlo 1 2 3 4..
        vozila[i].smer=rand() %2; //rendom smer ili 0 ili 1

        pthread_create(&niti[i], NULL, simuliraj_vozilo, &vozila[i]);
    }

    //glavna nit ceka da sva voizla prejdu most 
    for(int i=0; i<N; i++){
        pthread_join(niti[i], NULL); //cekmao sve niti da zavrse ovim
    }

    //ispis koji se trazi u zad
    printf("\n------------------------------------------\n");
    printf("rezultat simulaicje\n");
    printf("-------------\n");
    printf("Max broj vozila istovremeno na mostu je : %d\n",max_vozila_na_mostu );
    printf("ukupan broj prelaska u smeru L->D: %d\n", prelasci[SMER_LD]);
    printf("ukupan broj prelaska u smeru D->L: %d\n", prelasci[SMER_DL]);

    //unistavanje resursa i oslobadjanje mem

    pthread_mutex_destroy(&mutex);

    pthread_cond_destroy(&uslov);

    free(niti);

    free(vozila);



    return 0;
}