#ifndef _TAB_DYNAMIQUE_H_
#define _TAB_DYNAMIQUE_H_
#include "hash.h"

// Définition de la structure du tableau dynamique
typedef struct ma_table_dynam{
    void **elt_tab;      // Pointeur vers les données
    unsigned int taille;      // Taille significative (nombre d'éléments)
    unsigned int taillemax;   // Taille maximale (capacité actuelle)
    unsigned int facteur_agrandiss; //le facteur d'agrandissement de la taille du tableau 
} ma_table_dynam;

// Fonction pour créer un tableau dynamique
ma_table_dynam* creation_table(unsigned int taille_debut, unsigned facteur_agrandiss);

// Fonction pour détruire un tableau dynamique
void destruction_de_ma_table( struct ma_table_dynam *ma_table);

// Fonction pour agrandir le tableau dynamique
void ajout_de_taille(struct ma_table_dynam *ma_table);

// Fonction pour ajouter un élément à la fin du tableau
void insert_element_fin(struct ma_table_dynam *ma_table, void *element);

//Fonction pour ajouter un élément dans une case déjà prise avant avec décalage de tous les éléments
void insert_element_decalage(struct ma_table_dynam *ma_table, unsigned int indice, void *element);

//Fonction pour ajouter un élement dans une case déjà prise avant sans décalage en écrasant directement ce qu'il y'avait avant 
void insert_element_ecrase(struct ma_table_dynam *ma_table, unsigned int indice, void *element);

// Fonction pour insérer un élément à un indice donné
void insert_element(struct ma_table_dynam *ma_table, unsigned int indice, void *element);

// Fonction pour récupérer un élément à un indice donné
void* get_element( struct ma_table_dynam *ma_table, unsigned int indice);

// Déclaration de la fonction get_sizes
void get_sizes(ma_table_dynam *ma_table, unsigned int *taille, unsigned int *taillemax);

//Recherche de la position d’un élément dans le tableau.
int rechercher(ma_table_dynam *ma_table, void *element, int (*comparer)(void *, void *));

// Fonction pour afficher les éléments du tableau (spécifique pour les entiers)
void print_table(struct ma_table_dynam *ma_table, void (*print_element)(void *));

#endif /*_TAB_DYNAMIQUE_H_*/