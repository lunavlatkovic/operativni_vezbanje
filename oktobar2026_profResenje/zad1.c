#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

//deljene prom

struct musterija
{
    int id;
    int dolazak;
    int trajanje;
    int gotova;
};

struct musterija *podaci;
int S, N, *cekaonica, pocetak=0, ceka=0; //s, n, red za cekaonicu ce bidi pun s id-evi niti


int main(int argc, char *argv[]){
    //po tekstu zadatka, treba nam 1 nit za frizera plus N niti za musterije i glavna nit koja sve to ceka
    //br stolica S i ukupan br musterija N arg komandne linije argc 3
    //dolazi u sluc tren, pauza itd nam treba <time>, <stdlib>, srand(time(NULL)), rand() %3 za 0..2, 1+rand za 1..3
    //za sleep nam treba unistd

    //ako je friz slobodan, zauzet, ima mesta, pun se koriste DELJENE promeljive, niz cekaonica za fifo
    //citjau i menjaju istovremeno pa mora mutex

    //friz kad nema musterije spava, kad ima budi se USLOVNE promeljive

    //redosled dolaska je fifo, cekaonica je red id-eva

    //friz zavrsava kad za sve N niti musterija uradimo join i one zavrse

    if(argc!=3)
        return 1;
    
    S=atoi(argv[1]);
    N=atoi(argv[2]);
    if (S < 0 || N < 0)
        return 1;
    //zauzimamo mesto za cekaonicu
    cekaonica=calloc(S ? (size_t)S : 1, sizeof *(cekaonica));
    podaci=calloc(N ? (size_t)N : 1, sizeof *podaci);


    return 0;
}