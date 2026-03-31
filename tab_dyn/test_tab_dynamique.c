#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"
#include "list.h"
#include "tab_dynamique.h"

// Fonction de comparaison pour les entiers
int comparer_int(void *a, void *b) {
    return (*(int *)a) - (*(int *)b);
}

// Fonction de comparaison pour des chaînes de caractères
int comparer_char(void *a, void *b) {
    return strcmp((char *)a, (char *)b);
}



void print_string(void *element) {
    printf("%s\n", (char *)element);
}
void print_int(void *element) {
    printf("%d\n", *(int *)element);
}


int main() {
    // Création d'un tableau dynamique
    ma_table_dynam *ma_table = creation_table(3,2);
    unsigned int taille, taillemax;
    
    
    // Ajout d'éléments
    int *elt1 = (int*)malloc(sizeof(int)); 
    *elt1 = 1;
    int *elt2 = (int*)malloc(sizeof(int)); 
    *elt2 = 2;
    int *elt3 = (int*)malloc(sizeof(int)); 
    *elt3 = 3;
    int *elt4 = (int*)malloc(sizeof(int)); 
    *elt4 = 4;
    int *elt5 = (int*)malloc(sizeof(int)); 
    *elt5 = 5;
    int *elt6 = (int*)malloc(sizeof(int)); 
    *elt6 = 6;
    int *elt7 = (int*)malloc(sizeof(int)); 
    *elt7 = 7;
    int *elt8 = (int*)malloc(sizeof(int)); 
    *elt8 = 8;
    int *elt9 = (int*)malloc(sizeof(int)); 
    *elt9 = 9;

    

    insert_element_fin(ma_table, elt1); // Ajouter 10
    insert_element_fin(ma_table, elt2); // Ajouter 20
    insert_element_fin(ma_table, elt3);//ajouter 30

    printf("Test ^pour avoir l'élement grâce à un indice : \n");

    // Récupération d'un élément
    int *elt = (int*)get_element(ma_table,0);
    if (elt) {
        printf("Élément à l'indice 1 : %d\n", *elt);
    }

    printf("Test pour chercher l'indice d'un élément  : \n");
    // Recherche d'un élément
    int pos = rechercher(ma_table, elt, comparer_int);
    if (pos != -1) {
        printf("Élément trouvé à la position : %d\n", pos);
    } else {
        printf("Élément inexistant.\n");
    } 

    // Insertion d'un élément à l'indice 4
    printf("Test d'insertion d'un element grâce à un indice loin : \n");
    insert_element(ma_table, 4, elt3); // Insérer 30
    // Affichage du tableau
    print_table(ma_table, print_int);
    // Affichage des tailles
    get_sizes(ma_table, &taille, &taillemax);
    printf("Taille significative: %u\n", taille);
    printf("Taille maximale: %u\n", taillemax);



    printf("Test pour insérer un élément grâce à la fonction d'insertion avec décalage  : \n");
    //Insertion d'un elt à l'indice 2
    insert_element_decalage(ma_table, 2, elt7);
    print_table(ma_table, print_int); 
    get_sizes(ma_table, &taille, &taillemax);
    printf("Taille significative 2 : %u\n", taille);
    printf("Taille maximale 2 : %u\n", taillemax);


    printf("Test pour insérer un élément grâce à la fonction d'insertion avec écrasement avec erreur d'indice: \n");
    //erreur d'ecrasement (indice qui dépasse la taille)
    insert_element_ecrase(ma_table, 25, elt9);
    print_table(ma_table, print_int); 
    get_sizes(ma_table, &taille, &taillemax);
    printf("Taille significative erreur d'écrasement : %u\n", taille);
    printf("Taille maximale erreur d'écrasement : %u\n", taillemax);

    printf("Test pour insérer un élément grâce à la fonction d'insertion avec écrasement  : \n");
    //Insertion d'un elt à l'indice 12
    insert_element_ecrase(ma_table, 1, elt9);
    print_table(ma_table, print_int); 
    get_sizes(ma_table, &taille, &taillemax);
    printf("Taille significative 3 : %u\n", taille);
    printf("Taille maximale 3 : %u\n", taillemax);

    printf("Test pour insérer un élément grâce à à un indice très loin : \n");
    //Insertion d'un elt à l'indice 23
    insert_element(ma_table, 15, elt5);
    print_table(ma_table, print_int); 
    get_sizes(ma_table, &taille, &taillemax);
    printf("Taille significative 5 : %u\n", taille);
    printf("Taille maximale 5 : %u\n", taillemax);


    
    //Test automatique
    int *test_1 = (int*)get_element(ma_table, 0);
    //valeur prédite
    int *element_de_test_1 = (int*)malloc(sizeof(int));
     *element_de_test_1 = 1;
    if(*element_de_test_1 == *test_1){
        printf("Test réussi\n");
    }
    else{
        printf("Test échoué\n");
    }


    

    // Libération de la mémoire
    destruction_de_ma_table(ma_table);
    free(elt1);
    free(elt2);
    free(elt3);
    free(elt4);
    free(elt5);
    free(elt6);
    free(elt7);
    free(elt8);
    free(elt9);

    return 0;
}