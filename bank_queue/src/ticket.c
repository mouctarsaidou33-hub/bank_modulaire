#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ticket.h"

/* Compteur prive au module : garantit l'unicite des identifiants de ticket */
static int prochainIdentifiant = 1;

Ticket *ticket_creer(const char *nom, Categorie categorie) {
    Ticket *t = (Ticket *) malloc(sizeof(Ticket));
    if (t == NULL) {
        fprintf(stderr, "Erreur allocation memoire pour un ticket.\n");
        exit(EXIT_FAILURE);
    }
    t->identifiant = prochainIdentifiant++;
    strncpy(t->nom, nom, TAILLE_NOM - 1);
    t->nom[TAILLE_NOM - 1] = '\0';
    t->horodatage = time(NULL);
    t->categorie = categorie;
    t->suivant = NULL;
    return t;
}
