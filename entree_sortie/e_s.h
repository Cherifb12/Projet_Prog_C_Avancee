#ifndef _E_S_H_
#define _E_S_H_
#include <stdio.h>
#include "arbre.h"
#include "hash.h"

// Lire le texte et construire l'arbre
void process_input(struct noeud *racine, struct strhash_table *ht);

// Sauvegarder la base de données
void save_database(FILE *file, struct noeud *node, int depth);

// Charger la base de données
struct noeud *load_database(FILE *file, struct strhash_table *ht);

#endif /* _E_S_H_ */