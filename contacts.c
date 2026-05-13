#include <stdio.h>
#include <string.h>

#define MAX 100
#define FICHIER "contacts.txt"

struct Contact {
    char nom[50];
    char prenom[50];
    char telephone[20];
};

struct Contact contacts[MAX];
int nb_contacts = 0;

void sauvegarder() {
    FILE *f = fopen(FICHIER, "w");
    for (int i = 0; i < nb_contacts; i++) {
        fprintf(f, "%s %s %s\n", contacts[i].nom, contacts[i].prenom, contacts[i].telephone);
    }
    fclose(f);
    printf("Contacts sauvegardes !\n");
}

void charger() {
    FILE *f = fopen(FICHIER, "r");
    if (f == NULL) return;
    while (fscanf(f, "%s %s %s", contacts[nb_contacts].nom,
           contacts[nb_contacts].prenom,
           contacts[nb_contacts].telephone) == 3) {
        nb_contacts++;
    }
    fclose(f);
}

void ajouter_contact() {
    printf("Nom : ");
    scanf("%s", contacts[nb_contacts].nom);
    printf("Prenom : ");
    scanf("%s", contacts[nb_contacts].prenom);
    printf("Telephone : ");
    scanf("%s", contacts[nb_contacts].telephone);
    nb_contacts++;
    sauvegarder();
}

void afficher_contacts() {
    if (nb_contacts == 0) {
        printf("Aucun contact !\n");
        return;
    }
    for (int i = 0; i < nb_contacts; i++) {
        printf("--- Contact %d ---\n", i+1);
        printf("Nom : %s\n", contacts[i].nom);
        printf("Prenom : %s\n", contacts[i].prenom);
        printf("Tel : %s\n", contacts[i].telephone);
    }
}

void rechercher_contact() {
    char nom[50];
    printf("Nom a rechercher : ");
    scanf("%s", nom);
    int trouve = 0;
    for (int i = 0; i < nb_contacts; i++) {
        if (strcmp(contacts[i].nom, nom) == 0) {
            printf("--- Trouve ---\n");
            printf("Nom : %s\n", contacts[i].nom);
            printf("Prenom : %s\n", contacts[i].prenom);
            printf("Tel : %s\n", contacts[i].telephone);
            trouve = 1;
        }
    }
    if (!trouve) printf("Contact introuvable !\n");
}

void supprimer_contact() {
    char nom[50];
    printf("Nom a supprimer : ");
    scanf("%s", nom);
    int trouve = 0;
    for (int i = 0; i < nb_contacts; i++) {
        if (strcmp(contacts[i].nom, nom) == 0) {
            for (int j = i; j < nb_contacts - 1; j++) {
                contacts[j] = contacts[j+1];
            }
            nb_contacts--;
            sauvegarder();
            printf("Contact supprime !\n");
            trouve = 1;
            break;
        }
    }
    if (!trouve) printf("Contact introuvable !\n");
}

int main() {
    charger();
    int choix;
    while (1) {
        printf("\n1. Ajouter un contact\n");
        printf("2. Afficher les contacts\n");
        printf("3. Rechercher un contact\n");
        printf("4. Supprimer un contact\n");
        printf("5. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        if (choix == 1) ajouter_contact();
        else if (choix == 2) afficher_contacts();
        else if (choix == 3) rechercher_contact();
        else if (choix == 4) supprimer_contact();
        else break;
    }
    return 0;
}
