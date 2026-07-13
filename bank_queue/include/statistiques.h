#ifndef STATISTIQUES_H
#define STATISTIQUES_H

#include "ticket.h"
#include "file_attente.h"

typedef struct {
    long tempsAttenteTotalVIP;
    long tempsAttenteTotalOrd;
    int nombreTraitesVIP;
    int nombreTraitesOrd;
} Statistiques;

/* ============================================================================
 *  MODULE : Statistiques
 * ============================================================================
 */
void stats_enregistrer_traitement(Statistiques *stats, const Ticket *t, long tempsAttente);
void stats_afficher(const Statistiques *stats, const FileAttente *fileVIP,
                     const FileAttente *fileOrdinaire);

#endif /* STATISTIQUES_H */
