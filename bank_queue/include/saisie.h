#ifndef SAISIE_H
#define SAISIE_H

#include "ticket.h"

/* ============================================================================
 *  MODULE : Fonctions utilitaires de saisie
 * ============================================================================
 */
void vider_tampon_entree(void);
int  lire_entier(const char *message);
void lire_chaine(const char *message, char *tampon, int taille);
Categorie lire_categorie(void);

#endif /* SAISIE_H */
