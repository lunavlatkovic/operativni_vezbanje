#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

//u direktorijumu brojimo obicne fajlove(brreg), ukupnu velicinu obicnih fajlova,
//isto i za direkotrijume broj i veliicnu svih ukupno
//brojac simbolickih veza
void obradi(char *direktorijum, int *brojReg, long *velicinaReg, int *brDir, long *velicinaDir, int *brojLink, long *velicinaLink){
    DIR *dp=opendir(direktorijum);
    if(dp==NULL)
        return;
    struct dirent *dirp;
    struct stat statbuf;
    char path[1024];

    while((dirp=readdir(dp))!=NULL){
        // Preskačemo tačku i dve tačke da izbegnemo beskonačnu petlju
        if (strcmp(dirp->d_name, ".") == 0 || strcmp(dirp->d_name, "..") == 0)
        {
            continue;
        }
        // Sklapamo punu putanju do fajla/foldera
        strcpy(path, direktorijum);
        strcat(path, "/");
        strcat(path, dirp->d_name);

        // Koristimo lstat umesto stat da bismo ispravno prepoznali simboličke veze
        if (lstat(path, &statbuf) < 0)
        {
            continue;
        }
        // Proveravamo tip objekta i ažuriramo odgovarajuće brojače i veličine
        if (S_ISREG(statbuf.st_mode))
        {
            (*brojReg)++;
            (*velicinaReg) += statbuf.st_size;
        }
        else if (S_ISLNK(statbuf.st_mode))
        {
            (*brojLink)++;
            (*velicinaLink) += statbuf.st_size;
        }
        else if (S_ISDIR(statbuf.st_mode))
        {
            (*brDir)++;
            (*velicinaDir)+=statbuf.st_size;

            // Rekurzivni poziv za poddirektorijum
            obradi(path, brojReg, velicinaReg, brDir, velicinaDir, brojLink, velicinaLink);
        }
    }
    closedir(dp);
}

int main(int argc, char **argv){
    if (argc != 2)
    {
        printf("Upotreba: %s \n", argv[0]);
        return 1;
    }
    int brojReg = 0, brDir = 0, brojLink = 0;
    long velicinaReg = 0, velicinaDir = 0, velicinaLink = 0;

    // Pozivamo funkciju prosleđujući adrese promenljivih (po referenci)
    obradi(argv[1], &brojReg, &velicinaReg, &brDir, &velicinaDir, &brojLink, &velicinaLink);

    // Ispisujemo finalne rezultate
    printf("--- REZULTATI PRETRAGE ---\n");
    printf("Obične datoteke: broj = %d, ukupna veličina = %ld B\n", brojReg, velicinaReg);
    printf("Direktorijumi:    broj = %d, ukupna veličina = %ld B\n", brDir, velicinaDir);
    printf("Simboličke veze:  broj = %d, ukupna veličina = %ld B\n", brojLink, velicinaLink);

    return 0;
}