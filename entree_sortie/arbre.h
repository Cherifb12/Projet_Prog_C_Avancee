#ifndef _ARBRE_H_
#define _ARBRE_H_
#include "hash.h"
#include <stdlib.h>
#include "tab_dynamique.h"
#include "sequence.h"


// Structure représentant un noeud dans l'arbre 
struct noeud {
    const char *mot;                // Le mot du noeud
    unsigned int nb_occur;           // Le nombre d'occurrences du mot
    struct ma_table_dynam *fils; // Tableau dynamique (fils du noeud)
};

// Déclaration de la fonction pour créer un nouveau noeud
struct noeud *noeud_creer(const char *mot);

// Fonction pour libérer un nœud (et ses fils récursivement)
void noeud_destruction(struct noeud *n);

// Cherche un N-gramme dans l'arbre ou le complète si nécessaire
struct noeud *chercher_ou_completer_seq_n_gramme(struct noeud *racine);

// Recherche ou ajoute un mot dans les feuilles accessibles depuis un nœud
void chercher_ou_ajouter_mot(struct noeud *noeud, const char *mot, struct strhash_table *ht);

// Recherche le mot avec le plus grand nombre d'occurrences dans les feuilles accessibles
const char *mot_max_occur(struct noeud *noeud);

#endif /*_ARBRE_H_*/