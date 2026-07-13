#ifndef FILE_ATTENTE_H
#define FILE_ATTENTE_H

#include "ticket.h"

typedef struct {
    Ticket *tete;
    Ticket *queue;
    int taille;
} FileAttente;

/* ============================================================================
 *  MODULE : FileAttente
 * ============================================================================
 */
void file_initialiser(FileAttente *f);
int  file_est_vide(const FileAttente *f);
void file_enfiler(FileAttente *f, Ticket *t);
Ticket *file_defiler(FileAttente *f);
long file_temps_attente_tete(const FileAttente *f);
void file_afficher(const FileAttente *f, const char *libelle);

#endif /* FILE_ATTENTE_H */
