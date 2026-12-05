#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

struct statistika{
    size_t broj;
    long velicina;
} obicne, direktorijumi, veze;

void procesddir(const char *dir){
    DIR *dp=opendir(dir);
    if(dp==NULL){
        exit(1);
    }

    struct dirent *stavka; 
    while((stavka=readdir(dp))!=NULL){
        const char *ime= stavka->d_name; //u ime upisujemo naziv prve stavke pronadjene u direktorijumu
        if(strcmp(ime, ".")!=0 && strcmp(ime, "..")!=0){ //ako nije roditeljski dir ili sam taj direkotrijum idemo dalje
            size_t n= strlen(dir)+strlen(ime)+2; //n ce biti velicina nove putanje
            char *putanja=(char *)malloc(n*sizeof(char));
            sprintf(putanja, "%s/%s", dir, ime); //pravimo novu putanju

            struct stat st;
            if(lstat(putanja, &st)==0){
                if (S_ISREG(st.st_mode))
                {
                    obicne.broj++;
                    obicne.velicina += st.st_size;
                }
                else if (S_ISDIR(st.st_mode)){
                    direktorijumi.broj++;
                    direktorijumi.velicina+=st.st_size;
                    procesddir(putanja); //rekurzivni poziv
                }
                else if(S_ISLNK(st.st_mode)){
                    veze.broj++;
                    veze.velicina+=st.st_size;
                }
            }
            free(putanja);
        }
    }
    closedir(dp);
}

int main(int argc, char *argv[]){
    if(argc!=2)
    {
        return 1;
    }
    procesddir(argv[1]);
    printf("Obicne datoteke: %zu, ukupno %ld bajtova\n", obicne.broj, obicne.velicina);
    printf("Direktorijumi: %zu, ukupno %ld bajtova\n", direktorijumi.broj, direktorijumi.velicina);
    printf("Simbolicke veze: %zu, ukupno %ld bajtova\n", veze.broj, veze.velicina);

    return 0;
}