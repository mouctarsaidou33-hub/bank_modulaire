#include <stdio.h>
#include <time.h>
#include "file_attente.h"

void file_initialiser(FileAttente *f) {
    f->tete = NULL;
    f->queue = NULL;
    f->taille = 0;
}

int file_est_vide(const FileAttente *f) {
    return f->taille == 0;
}

/* Enfiler : ajoute un ticket en fin de file (FIFO) */
void file_enfiler(FileAttente *f, Ticket *t) {
    t->suivant = NULL;
    if (f->queue == NULL) {
        f->tete = t;
        f->queue = t;
    } else {
        f->queue->suivant = t;
        f->queue = t;
    }
    f->taille++;
}

/* Defiler : retire et retourne le ticket en tete de file (FIFO) */
Ticket *file_defiler(FileAttente *f) {
    if (file_est_vide(f)) return NULL;
    Ticket *t = f->tete;
    f->tete = f->tete->suivant;
    if (f->tete == NULL) f->queue = NULL;
    f->taille--;
    t->suivant = NULL;
    return t;
}

/* Temps d'attente (en secondes) du client en tete de file, sans le retirer */
long file_temps_attente_tete(const FileAttente *f) {
    if (file_est_vide(f)) return 0;
    return (long) difftime(time(NULL), f->tete->horodatage);
}

void file_afficher(const FileAttente *f, const char *libelle) {
    printf("\n--- File %s (%d client(s)) ---\n", libelle, f->taille);
    if (file_est_vide(f)) {
        printf("  (file vide)\n");
        return;
    }
    Ticket *courant = f->tete;
    int rang = 1;
    while (courant != NULL) {
        long attente = (long) difftime(time(NULL), courant->horodatage);
        printf("  %d. Ticket #%d - %s - attente: %lds\n",
               rang, courant->identifiant, courant->nom, attente);
        courant = courant->suivant;
        rang++;
    }
}
