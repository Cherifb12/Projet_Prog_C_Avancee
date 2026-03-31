#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sequence.h"
#include "hash.h"
#include "list.h"

//#define Lg_N_gramme 3
//#define TAILLE (Lg_N_gramme + 1)

int main(void) {
    // d'abord on crée la table de hachage pour les tests
    struct strhash_table *ht = strhash_create(1000);
    if (!ht) {
        printf("Erreur lors de la création de la table de hashage\n");
        return 1;
    }
    //printf("tester la fonction d'initialisation (étape 1)");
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
    sequence_addWord("chaperon",ht);
    printf("le mot ajouté est : %s\n", sequence_nextWord());
    sequence_progress();
    sequence_addWord("rouge",ht);
    printf("le mot ajouté est : %s\n", sequence_nextWord());
    sequence_progress();
    sequence_addWord("heureuse",ht);
    printf("le mot ajouté est : %s\n", sequence_nextWord());
    sequence_progress();
    printf("L'affichage du N-gramme est : ");
    sequence_print(); 
    printf("\n");
    
    //printf("L'affichage du N-gramme est %s\n", sequence_print());
    printf("l'affichage du N-gramme sous forme de chaine de caractères : %s\n", sequence_printInTab());
    const char* la_chaine = sequence_printInTab(); 
    // Chaîne attendue
    const char *la_chaine_attendu = "chaperon rouge heureuse";
    // Test automatique
    if (strcmp(la_chaine, la_chaine_attendu) == 0) {
        printf("test réussi \n");
    } else {
        printf("test échoué \n");
    } 



}