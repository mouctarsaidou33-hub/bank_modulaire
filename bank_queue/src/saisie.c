#include <stdio.h>
#include <string.h>
#include "saisie.h"

void vider_tampon_entree(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { /* vide */ }
}

int lire_entier(const char *message) {
    int valeur;
    printf("%s", message);
    while (scanf("%d", &valeur) != 1) {
        printf("Entree invalide. Veuillez saisir un nombre entier : ");
        vider_tampon_entree();
    }
    vider_tampon_entree();
    return valeur;
}

void lire_chaine(const char *message, char *tampon, int taille) {
    printf("%s", message);
    if (fgets(tampon, taille, stdin) != NULL) {
        tampon[strcspn(tampon, "\n")] = '\0';
    }
    if (strlen(tampon) == 0) {
        strncpy(tampon, "Client", taille - 1);
    }
}

Categorie lire_categorie(void) {
    int choix = lire_entier("Categorie (1 = VIP, 2 = Ordinaire) : ");
    return (choix == 1) ? VIP : ORDINAIRE;
}
