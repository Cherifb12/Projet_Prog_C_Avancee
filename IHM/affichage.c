#include "affichage.h"
#include <stdio.h>
#include <stdlib.h>

// Déclarations des widgets de l'IHM
GtkWidget *window;
GtkWidget *text_view;
GtkTextBuffer *text_buffer;
GtkTreeView *tree_view;

// Fonction pour initialiser l'interface
void initialiser(GtkApplication *app) {
    GtkBuilder *builder;

    // Charger le fichier Glade
    builder = gtk_builder_new_from_file("interface.glade");

    // Récupérer les objets de l'interface
    window = GTK_WIDGET(gtk_builder_get_object(builder, "MainWindow"));
    text_view = GTK_WIDGET(gtk_builder_get_object(builder, "TextView"));
    text_buffer = GTK_TEXT_BUFFER(gtk_builder_get_object(builder, "TextBuffer"));
    tree_view = GTK_TREE_VIEW(gtk_builder_get_object(builder, "TreeView"));

    // Connecter les signaux
    gtk_builder_connect_signals(builder, NULL);

    // Afficher la fenêtre principale
    gtk_widget_show_all(window);

    g_object_unref(builder);
}

// Fonction pour quitter l'application
static void quitter(GtkWidget *widget, gpointer data) {
    gtk_window_close(GTK_WINDOW(window));
}

// Fonction pour charger un fichier
static void ouvrir_fichier(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog;
    GtkFileChooserAction action = GTK_FILE_CHOOSER_ACTION_OPEN;
    dialog = gtk_file_chooser_dialog_new("Ouvrir un fichier", GTK_WINDOW(window), action,"_Annuler", GTK_RESPONSE_CANCEL,"_Ouvrir", GTK_RESPONSE_ACCEPT, NULL);
    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
        char *filename;
        filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dialog));
        printf("Fichier choisi: %s\n", filename);
        // Ajoutez ici le code pour charger le fichier
        g_free(filename);
    }
    
    gtk_widget_destroy(dialog);
}

// Fonction pour sauvegarder un fichier
static void sauvegarde(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog;
    GtkFileChooserAction action = GTK_FILE_CHOOSER_ACTION_SAVE;
    dialog = gtk_file_chooser_dialog_new("Sauvegarder un fichier", GTK_WINDOW(window), action,"_Annuler", GTK_RESPONSE_CANCEL,"_Sauvegarder", GTK_RESPONSE_ACCEPT, NULL);
    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
        char *filename;
        filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dialog));
        printf("Fichier choisi pour sauvegarder: %s\n", filename);
        // Ajoutez ici le code pour sauvegarder le fichier
        g_free(filename);
    }
    
    gtk_widget_destroy(dialog);
}

// Fonction pour afficher la fenêtre "A propos"
static void fichier_det(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog = gtk_about_dialog_new();
    gtk_about_dialog_set_program_name(GTK_ABOUT_DIALOG(dialog), "Logiciel de prédiction");
    gtk_about_dialog_set_comments(GTK_ABOUT_DIALOG(dialog), "Un logiciel pour prédire des mots.");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}
