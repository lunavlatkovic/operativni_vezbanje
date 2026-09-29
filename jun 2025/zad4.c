#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h> //rad sa direktorijumima
#include <sys/types.h> //za fje kao sto su pid_t ...i stat, opendir
#include <sys/stat.h> //da uzmemo inf o fajlu koji nadjemo npr za kb sto nam treba
#include <limits.h> //za limite

//rekurzivna fja koja pretrazuje sve poddirektorijume po dubini dok ne nadje najmanji fajl
void obradi(char *direktorijum, int nivo, char **imeNajmanje, int *velicinaNajmanje, int dubina){
    //dir u kom smo trenutno, trenutna dubina gde se nalazimo, putanja do najmanjeg fajla za sada, velicina njegova i max dubina

    if(nivo==dubina)
        return;

    DIR *dp;
    if((dp=opendir(direktorijum))==NULL){
        printf("Greska prilikom otvaranja direktorijuma.\n");
        exit(1);
    }

    struct dirent *dirp; //treba nam struktura dirent da bi u nju smestali sta nam readdir daje, pokazivac je jer ne znamo velicinu
    struct stat statbuf; //mi pravimo objekat i dajemo mu odredjenu mem pa dajemo da se u njega upise sta treba
    char path[256];

    while((dirp=readdir(dp))!=NULL){
        //preskacemo
        //proverava da li je naziv trenutne stavke tekuci dir, ili roditeljski da izbegnemo beskonacku rekurziju
        if(strcmp(dirp->d_name, ".")== 0 || strcmp(dirp->d_name, "..")==0){
            continue;
        }

        strcpy(path, direktorijum); //kopiramo putanju
        strcat(path, "/"); //string concatinate- dodaje kosu crtu na krjau putanje
        strcat(path, dirp->d_name); //putanji dodaje fajl ili folder koji smo sad rpocitali iz dir->d_name

        int result;
        if((result=stat(path, &statbuf))==-1){
            printf("Neuspesno citanje podataka o objektu: %s\n", dirp->d_name);
            continue;
        }
        //proveri da li je stavr na koju smo naisli direktorijum i ako jeste da udje u nju
        if (S_ISDIR(statbuf.st_mode)) //da li je ovaj objekat folder
        {
            obradi(path, nivo + 1, imeNajmanje, velicinaNajmanje, dubina); //pretrazimo sta je unutra, opet pozivamo samu sebe
        }
        else if(S_ISREG(statbuf.st_mode)){ //ako nije folder, onda da li je datoteka?
             if (statbuf.st_size > 1024 && //da li je velicina fajla veca od 1kb
                strlen(path) > 4 && //da li putanja ima vise od 4 karaktera tj da li je nesto.txt (sigurno vise od 4 kar)
                strcmp(path + strlen(path) - 4, ".txt") == 0) //da li se naziv fajla zavrsava na txt tako sto se pomerimo na poslednja 4 kar
            { //ako vrati 0 znaci da su txt na kraju
                if (statbuf.st_size < *velicinaNajmanje) //sad gledamo da li je to najmanji fajl za sada
                {
                    *velicinaNajmanje = statbuf.st_size;
                    strcpy(*imeNajmanje, path); //ako je manji pamtimo sad putanju do tog novog fajla
                }
            }
        }
    }
}



//primamo niz reci pa mora ** zvezdice tj niz pokazivaca
//prvi arg je putanja do direktorijuma, drugi arg nivo dubine u koju se ide
int main(int argc, char **argv){
    if(argc!=3){
        printf("Neodgovarajuci broj argumenta.\n");
        exit(1);
    }
    //cuvamo adresu da bi rekurzivnoj fji slali po referenci da bi se menjala prava vrednost a ne kopija
    char *imeNajmanje=(char *)malloc(255 *sizeof(char)); //zauzimamo mesto za putanju od 255 bajta tj karaktera
    int velicinaNajmanje = INT_MAX; //velicina fajla

    obradi(argv[1], 0, &imeNajmanje, &velicinaNajmanje, atoi(argv[2]));

    printf("\nNajmanja: %s\nVelicina: %d B\n\n", imeNajmanje, velicinaNajmanje);

    free(imeNajmanje);
    
    return 0;
}