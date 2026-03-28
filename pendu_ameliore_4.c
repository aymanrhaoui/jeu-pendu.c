#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <unistd.h>

// DÃ©️finition des constantes du jeu
#define LONGUEUR_MAX 50     // Longueur maximale d'un mot
#define TENTATIVES_MAX 8   // Nombre maximum de tentatives permises

// DÃ©️finition des mots pour chaque niveau
const char* mot_facile = "ecole";              // niveau 1: mot court en minuscules
const char* mot_intermediaire = "Voiture";     // niveau 2: mot avec majuscules/minuscules
const char* mot_difficile = "programmation";   // niveau 3: mot long

void afficher_niveau(int niveau);
void afficher_message_avec_animation(const char* message);
void afficher_pendu(int erreurs);
void mot_masquer(const char* mot);
void afficher_mot_secret(const char* mot, const char lettres_decouvertes[]);
void montrer_essais(char essais[], int nombre_essais);
int verifier_lettre_essayee(char lettre, char essais[], int nombre_essais);
void welcomeAnimation()
{
    printf("\n\n\n\n");
    printf("\033[1;33m"); // Set text color to yellow
    printf("  \t\t                             _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _  \n");
    printf("  \t \t                            |     |     |     |     |     |     |     |     |     |\n");
    printf("  \t \t                            |  B  |  I  |  E  |  N  |  V  |  E  |  N  |  U  |  E  |\n");
    printf("  \t \t                            |_ _ _| _ _ |_ _ _| _ _ |_ _ _| _ _ |_ _ _| _ _ |_ _ _|");
    printf("\033[0m"); // Reset text color
    printf("\n\n\n\n\t\t\t\t        \t        Bienvenue Dans Le Jeu De Pendu!\n\n\n");
}

void afficher_niveau(int niveau) {
    printf("\n\n\n");
    printf("\t\t\t\t ---------------------------\n");
    printf("\t\t\t\t\t  niveau %d        \n\n", niveau);
    switch(niveau) {
        case 1: printf("     \t\t\t\t      niveau debutant        \n\n");
        break;
        case 2: printf("    \t\t\t\t    niveau  Intermediaire    \n\n");
        break;
        case 3: printf("       \t\t\t\t     niveau expert       \n");
        break;
    }
    printf("\t\t\t\t ---------------------------\n");

}

int main() {
    char mot_secret[100];
    char lettres_decouvertes[100] = {0};
    char essais_precedents[26] = {0};
    int nombre_essais = 0;
    int niveau, erreurs = 0;
    const char* mot_choisi;
    int trouve; // or any other appropriate type

    welcomeAnimation();

    char message[256]; // Assurez-vous que le tableau est assez grand pour contenir le message

printf("\033[1;36m");
afficher_message_avec_animation("\t\t\t\tLe principe de ce jeu est simple : Trouver le mot secret en proposant des lettres.\n\n");
printf("\033[1;32m");
afficher_message_avec_animation("\t\t\t\tVous avez le droit de 8 erreurs. Si vous dépassez ce nombre d'erreurs, vous avez perdu.\n\n");
printf("\033[1;35m");
afficher_message_avec_animation("\t\t\t\tLes accents et les caracteres speciaux ne sont pas prit en compte.\n\n");
printf("\033[1;34m");
afficher_message_avec_animation("\t\t\t\tVous etes pret ? Alors allons y !\n\n\n\n\n\n");
printf("\033[0m");

    printf("\t\t\t\t\t\t Choisissez le niveau :\n\n");
    printf("\t\t\t\t\t\t 1. débutant   : \n");
    mot_masquer(mot_facile);
    printf("\t\t\t\t\t\t 2. Intermédiaire :\n ");
    mot_masquer(mot_intermediaire);
    printf("\t\t\t\t\t\t 3. expert  : \n");
    mot_masquer(mot_difficile);

    printf("\n\n\t\t\t\t\t\tVeuillez choisir votre niveau de 1 vers 3 :\n ");
    scanf("%d", &niveau);
    getchar();

    switch(niveau) {
        case 1: mot_choisi = mot_facile;
        break;
        case 2: mot_choisi = mot_intermediaire;
        break;
        case 3: mot_choisi = mot_difficile;
        break;
        default: mot_choisi = mot_facile;
         niveau = 1;
    }

    strcpy(mot_secret, mot_choisi);
    afficher_niveau(niveau);

    while(erreurs < TENTATIVES_MAX) {
        char proposition;
        int lettre_trouvee = 0;

        afficher_pendu(erreurs);
        afficher_mot_secret(mot_secret, lettres_decouvertes);
        montrer_essais(essais_precedents, nombre_essais);

        int victoire = 1;
        for(int i = 0; mot_secret[i] != '\0'; i++) {
            int trouve = 0;
            for(int j = 0; lettres_decouvertes[j] != '\0'; j++) {
                if(mot_secret[i] == lettres_decouvertes[j] ||
                   tolower(mot_secret[i]) == tolower(lettres_decouvertes[j])) {
                    trouve = 1;
                    break;
                }
            }
            if(!trouve) {
                victoire = 0;
                break;
            }
        }

        if(victoire) {

    printf("\033[1;32m"); // Set text color to green
    printf("\n\n  \t                 _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ ");
    printf("\n  \t                  |     |     |     |     |     |     |     |     |     |     |     |     |     |");
    printf("\n  \t                  |  F  |  E  |  L  |  I  |  C  |  I  |  T  |  A  |  T  |  I  |  O  |  N  |  S  |                          ");
    printf("\n  \t                  |_ _ _| _ _ |_ _ _| _ _ |_ _ _| _ _ |_ _ _| _ _ |_ _ _|_ _ _|_ _ _|_ _ _|_ _ _| ");
    printf("\033[0m"); // Reset text color

    return 0;
            printf("Le mot était: %s\n", mot_secret);
            return 0;
        }

        printf("\nProposez une lettre: ");
        scanf(" %c", &proposition);

        if(verifier_lettre_essayee(proposition, essais_precedents, nombre_essais)) {
            printf("\n ^  Cette lettre a deja ete proposee ! Prenez plus de temps a reflechir  ^ \n");
            continue;
        }

        essais_precedents[nombre_essais++] = proposition;

        for(int i = 0; mot_secret[i] != '\0'; i++) {
            if(mot_secret[i] == proposition || tolower(mot_secret[i]) == tolower(proposition)) {
                lettres_decouvertes[strlen(lettres_decouvertes)] = mot_secret[i];
                lettre_trouvee = 1;
            }
        }

        if(!lettre_trouvee) {
            erreurs++;
            printf("\n  ^^^  Incorrect ! Cette lettre n'est pas dans le mot ! ^^^ \n\n");
            printf("  ^^^ Attention!! Il vous reste %d essais ^^^  \n", TENTATIVES_MAX - erreurs);
        }
    }

    afficher_pendu(erreurs);
    printf("\n\t\t*******************************************\n\n");
    printf("\033[1;31m"); // Set text color to red
    printf("   \t          *          VOUS AVEZ  PERDU           *\n\n");
    printf("\033[0m"); // Reset text color
    printf("\t\t*******************************************\n\n");
    printf("Le mot était: %s\n\n", mot_secret);

    return 0;
}

void mot_masquer(const char* mot) {
    printf("\n\t\t\t\t\t\t \033[1;35m Mot a deviner: \033[0m");
    for(int i = 0; mot[i] != '\0'; i++) {
        printf("*");
    }
    printf("(%d lettres)\n\n", (int)strlen(mot));
}

void afficher_pendu(int erreurs) {
    printf("  +---+\n");
    printf("  |   |\n");
    if (erreurs > 0) printf("  O   |\n"); // Tête
    if (erreurs > 1) printf("  |   |\n"); // Corps
    if (erreurs > 2) printf(" /"); // Bras gauche
    if (erreurs > 3) printf("|"); // Corps avec bras gauche
    if (erreurs > 4) printf("\\  |\n"); // Corps avec bras gauche et droit
    else if (erreurs > 2) printf("    |\n"); // Corps avec bras gauche sans bras droit
    if (erreurs > 5) printf(" /"); // Jambe gauche
    if (erreurs > 6) printf(" \\  |\n"); // Jambes gauche et droite
    else if (erreurs > 5) printf("    |\n"); // Jambe gauche sans jambe droite
    if (erreurs < 6) printf("      |\n"); // Pas de jambes
    printf("      |\n");
    printf("=========\n");
}

void afficher_mot_secret(const char* mot, const char lettres_decouvertes[]) {
    int longueur = strlen(mot);
    int largeur_cadre = longueur * 2 + 3;

    // Bordure supérieure
    printf("\n\t+");
    for (int i = 0; i < largeur_cadre; i++) {
        printf("-");
    }
    printf("+\n");

    // Ligne contenant le mot
    printf("\t| ");
    for (int i = 0; i < longueur; i++) {
        int trouve = 0;
        for (int j = 0; lettres_decouvertes[j] != '\0'; j++) {
            if (tolower(mot[i]) == tolower(lettres_decouvertes[j])) {
                trouve = 1;
                break;
            }
        }
        if (trouve) {
            printf("%c ", mot[i]); // Affiche la lettre trouvée
        } else {
            printf("* ");         // Masque la lettre non trouvée
        }
    }
    printf("|\n");

    // Bordure inférieure
    printf("\t+");
    for (int i = 0; i < largeur_cadre; i++) {
        printf("-");
    }
    printf("+\n");

    // Progression en bas du cadre
    printf("\033[1;35m\t Mot à deviner: \033[0m");
    for (int i = 0; i < longueur; i++) {
        int trouve = 0;
        for (int j = 0; lettres_decouvertes[j] != '\0'; j++) {
            if (tolower(mot[i]) == tolower(lettres_decouvertes[j])) {
                trouve = 1;
                break;
            }
        }
        if (trouve) {
            printf("%c ", mot[i]); // Affiche la lettre trouvée
        } else {
            printf("* ");         // Masque la lettre non trouvée
        }
    }
    printf("\n");
}


void montrer_essais(char essais[], int nombre_essais) {
    printf("\nLettres essayees: ");
    for(int i = 0; i < nombre_essais; i++) {
        printf("%c ", essais[i]);
    }
    printf("\n");
}

int verifier_lettre_essayee(char lettre, char essais[], int nombre_essais) {
    for(int i = 0; i < nombre_essais; i++) {
        if (tolower(essais[i]) == tolower(lettre)) {
    printf("\033[1;33m>>> Lettre '%c' déjà essayée !\033[0m\n", lettre);
    return 1;
}

    }
    return 0;
}

void afficher_message_avec_animation(const char* message) {
    for(int i = 0; message[i] != '\0'; i++) {
        printf("%c", message[i]);
        usleep(50000); // DÃ©️lai de 50 ms entre les caractères
    }
    printf("\n");
}

