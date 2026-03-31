#include "affichage.h"

int main(int argc, char *argv[]) {
    GtkApplication *app;
    int status;

    // Initialisation de GTK
    app = gtk_application_new(G_APPLICATION_FLAGS_NONE);
    
    // Connecter le signal d'activation de l'application
    g_signal_connect(app, "signal activé", G_CALLBACK(initialiser), NULL);

    // Lancer l'application GTK
    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}