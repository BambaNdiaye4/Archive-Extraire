#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define BUF 1024

struct meta {
    char nomfichier[255];
    mode_t mode;
    int taille;
};

void create_archive(char *archive, int nb, char *fichier[])
{
    int fdA, fdF, nbreLu;
    char buffer[1024];
    struct stat st;
    struct meta m;

    fdA = open(archive, O_CREAT | O_EXCL | O_RDWR | O_TRUNC, 0777);

    write(fdA, &nb, sizeof(int));
    for (int i = 0; i < nb; i++) {
        stat(fichier[i], &st);
        strcpy(m.nomfichier, fichier[i]);
        m.mode = st.st_mode;
        m.taille = st.st_size;
        write(fdA, &m, sizeof(m));
    }
    for (int i = 0; i < nb; i++) {
        fdF = open(fichier[i], O_RDONLY);
        while ((nbreLu= read(fdF, buffer, BUF)) > 0)
            write(fdA, buffer, nbreLu);
        close(fdF);
    }
    
    close(fdA);
}

void extraction(char *nomfichier)
{
    int fdA, fdF, nb, nbreLu;
    char buf[BUF];
    struct meta m;
    fdA = open(nomfichier, O_RDONLY);
    read(fdA, &nb, sizeof(int));
    for (int i = 0; i < nb; i++) {

        read(fdA, &m, sizeof(m));
        fdF = open(m.nomfichier, O_CREAT | O_WRONLY | O_TRUNC, m.mode);
        for (int i = m.taille; i > 0; i -= nbreLu) {
            nbreLu = read(fdA, buf, i > BUF ? BUF : i);
            write(fdF, buf, nbreLu);
        }
        close(fdF);
    }
    close(fdA);
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Usage :argument ins\n");
        printf("  %s du programme de l'archive files\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "-e") == 0) {
        extraction(argv[2]);
    }
    else {
        if (argc < 3) {
            printf("Usage :argument ins\n");
             return 1;
        }
        create_archive(argv[1], argc - 2, &argv[2]);
    }

    return 0;
}
