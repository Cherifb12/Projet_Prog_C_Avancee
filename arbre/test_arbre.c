#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sequence.h"
#include "sequence.h"
#include "arbre.h"
#include "list.h"
#include "hash.h"

int main() {
    struct strhash_table *ht = strhash_create(300);
    struct noeud *racine = noeud_creer("");
    sequence_initialize(ht);
    printf("Initialisation terminée.\n");
    // Ajouter des mots et vérifier leur ajout dans l'arbre
    sequence_itStart();
    // Test 1 : Ajouter les mots un par un et vérifier leur occurrence
    
    sequence_initialize(ht);
    //sequence_print();
    //printf("\n");

    //printf("tester la fonction itstart");
    //sequence_itStart();
    //print("\n");
    sequence_itStart();
    sequence_addWord("Le",ht);
    printf("le mot ajouté est : %s\n", sequence_nextWord());
    sequence_progress();
    
    sequence_addWord("petit",ht);
    printf("le mot ajouté est : %s\n", sequence_nextWord());
    sequence_progress();
    chercher_ou_completer_seq_n_gramme(racine);
    sequence_addWord("chaperon",ht);
    printf("le mot ajouté est : %s\n", sequence_nextWord());
    sequence_progress();
    chercher_ou_completer_seq_n_gramme(racine);
    sequence_addWord("rouge",ht);
    printf("le mot ajouté est : %s\n", sequence_nextWord());
    sequence_progress();
    chercher_ou_completer_seq_n_gramme(racine);
    sequence_addWord("heureuse",ht);
    printf("le mot ajouté est : %s\n", sequence_nextWord());
    sequence_progress();

    chercher_ou_completer_seq_n_gramme(racine);
    const char *mot1 = "contente";
     chercher_ou_ajouter_mot(racine,mot1, ht); 
     const char *mot2 = "joyeuse";
     chercher_ou_ajouter_mot(racine,mot2, ht); 
     const char *mot3 = "contente";
     chercher_ou_ajouter_mot(racine,mot3, ht); 
     const char *mot4 = "contente";
     chercher_ou_ajouter_mot(racine,mot4, ht); 
    // Afficher les mots avec leurs occurrences
    printf("\nAffichage des mots et leurs occurrences :\n");
    for (unsigned int i = 0; i < racine->fils->taille; i++) {
        struct noeud *fils = get_element(racine->fils, i);
        printf("Mot : %s, Occurrences : %d\n", fils->mot, fils->nb_occur);
    }

    // Trouver et afficher le mot avec le plus grand nombre d'occurrences
    const char *mot_max = mot_max_occur(racine);
    printf("\nLe mot avec le plus grand nombre d'occurrences est : %s\n", mot_max);

    // Libération
    noeud_destruction(racine);
    strhash_free(ht);

    return 0;
}