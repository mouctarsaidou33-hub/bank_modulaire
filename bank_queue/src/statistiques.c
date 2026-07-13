#include <stdio.h>
#include "statistiques.h"

void stats_enregistrer_traitement(Statistiques *stats, const Ticket *t, long tempsAttente) {
    if (t->categorie == VIP) {
        stats->tempsAttenteTotalVIP += tempsAttente;
        stats->nombreTraitesVIP++;
    } else {
        stats->tempsAttenteTotalOrd += tempsAttente;
        stats->nombreTraitesOrd++;
    }
}

void stats_afficher(const Statistiques *stats, const FileAttente *fileVIP,
                     const FileAttente *fileOrdinaire) {
    printf("\n=== Statistiques du systeme ===\n");
    printf("Clients VIP traites       : %d\n", stats->nombreTraitesVIP);
    printf("Clients Ordinaires traites: %d\n", stats->nombreTraitesOrd);

    if (stats->nombreTraitesVIP > 0) {
        double moyenneVIP = (double) stats->tempsAttenteTotalVIP / stats->nombreTraitesVIP;
        printf("Temps d'attente moyen VIP : %.2f s\n", moyenneVIP);
    } else {
        printf("Temps d'attente moyen VIP : N/A (aucun client traite)\n");
    }

    if (stats->nombreTraitesOrd > 0) {
        double moyenneOrd = (double) stats->tempsAttenteTotalOrd / stats->nombreTraitesOrd;
        printf("Temps d'attente moyen Ord.: %.2f s\n", moyenneOrd);
    } else {
        printf("Temps d'attente moyen Ord.: N/A (aucun client traite)\n");
    }

    printf("Clients en attente VIP    : %d\n", fileVIP->taille);
    printf("Clients en attente Ordin. : %d\n", fileOrdinaire->taille);
    printf("================================\n");
}
