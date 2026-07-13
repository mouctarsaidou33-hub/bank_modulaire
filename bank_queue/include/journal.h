#ifndef JOURNAL_H
#define JOURNAL_H

#include "ticket.h"

/* ============================================================================
 *  MODULE : Journalisation
 * ============================================================================
 */
void journal_ecrire(const char *evenement, const Ticket *t, long tempsAttente);

#endif /* JOURNAL_H */
