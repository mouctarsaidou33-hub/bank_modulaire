#ifndef ETAT_H
#define ETAT_H

#include "file_attente.h"
#include "statistiques.h"

/* ------------------------------ Etat global --------------------------------
 * Defini une seule fois dans main.c, partage par les modules qui en ont
 * besoin (actions, scheduler) via ces declarations externes.
 * ---------------------------------------------------------------------------
 */
extern FileAttente fileVIP;
extern FileAttente fileOrdinaire;
extern int compteurVIPConsecutifs;
extern Statistiques stats;

#endif /* ETAT_H */
