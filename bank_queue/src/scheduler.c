#include "scheduler.h"
#include "config.h"

Ticket *scheduler_prochain_client(FileAttente *fileVIP, FileAttente *fileOrdinaire,
                                   int *compteurVIPConsecutifs) {
    /* Regle 1 : verrou temporel */
    if (!file_est_vide(fileOrdinaire) &&
        file_temps_attente_tete(fileOrdinaire) > SEUIL_CRITIQUE_SEC) {
        *compteurVIPConsecutifs = 0;
        return file_defiler(fileOrdinaire);
    }

    /* Regle 2 : quota mobile VIP */
    if (!file_est_vide(fileVIP) && *compteurVIPConsecutifs < SEUIL_K) {
        (*compteurVIPConsecutifs)++;
        return file_defiler(fileVIP);
    }

    /* Regle 3 : bascule vers la file ordinaire */
    if (!file_est_vide(fileOrdinaire)) {
        *compteurVIPConsecutifs = 0;
        return file_defiler(fileOrdinaire);
    }

    /* Regle 4 : secours - la file ordinaire est vide, on traite un VIP
       meme au-dela du seuil K plutot que de laisser le guichet inactif */
    if (!file_est_vide(fileVIP)) {
        return file_defiler(fileVIP);
    }

    return NULL; /* aucune file n'a de client */
}
