#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "ticket.h"
#include "file_attente.h"

/* ============================================================================
 *  MODULE : Ordonnancement (Scheduler)
 * ============================================================================
 *  compteurVIPConsecutifs est passe par pointeur pour que l'appelant
 *  conserve l'etat du quota mobile entre deux appels successifs.
 */
Ticket *scheduler_prochain_client(FileAttente *fileVIP, FileAttente *fileOrdinaire,
                                   int *compteurVIPConsecutifs);

#endif /* SCHEDULER_H */
