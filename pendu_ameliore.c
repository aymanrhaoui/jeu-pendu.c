#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wchar.h>
#include <ctype.h>
#include <unistd.h>

// D�finition des constantes du jeu
#define LONGUEUR_MAX 50     // Longueur maximale d'un mot
#define TENTATIVES_MAX 8   // Nombre maximum de tentatives permises


// D�finition des mots pour chaque niveau
const char* mot_facile = "carte";              // niveau 1: mot court en minuscules
const char* mot_intermediaire = "VoiTure";     // niveau 2: mot avec majuscules/minuscules
const char* mot_difficile = "programmation";   // niveau 3: mot long

 // ----------------------------------- Les fonctions du jeu ---------------------------------

void afficher_niveau(int niveau);
void afficher_message_avec_animation(const char* message);
void afficher_pendu(int erreurs);
void mot_masquer(const char* mot);
void afficher_mot_secret(const char* mot, const char lettres_decouvertes[]);
void montrer_essais(char essais[], int nombre_essais);
void pause_console(const char* message);  // D�claration
int verifier_lettre_essayee(char lettre, char essais[], int nombre_essais);
void Bienvenu_animation();
void afficher_tentatives(int tentatives_restantes);
void afficher_message_correct();


int main() {
    char mot_secret[100];
    char lettres_decouvertes[100] = {0};
    char essais_precedents[26] = {0};
    int nombre_essais = 0;
    int niveau, erreurs = 0;
    const char* mot_choisi;
    int trouve;
    char message[256]; // Assurez-vous que le tableau est assez grand pour contenir le message

    Bienvenu_animation();

 // Affichage des r�gles du jeu

   printf("\033[1;3m");
   afficher_message_avec_animation("\t\t\t\tLe principe de ce jeu est simple : Trouver le mot secret en proposant des lettres.\n\n");
   printf("\033[1;36m");
   afficher_message_avec_animation("\t\t\t\tVous avez le droit de 8 erreurs. Si vous depassez ce nombre d'erreurs, vous avez perdu.\n\n");
   printf("\033[1;34m");
   afficher_message_avec_animation("\t\t\t\tLes accents et les caracteres speciaux ne sont pas prit en compte.\n\n");
   printf("\033[1;35m");
   afficher_message_avec_animation("\t\t\t\tVous etes pret ? Alors allons y !\n\n\n\n\n\n");

    printf("\033[0m");
   pause_console("\t\t\t\t \033[1;38;5;208m Appuyez sur Entrer pour commencer le jeu...\n\n");
   printf("\033[0m");


// choix du niveau

    printf("\t\t\t\t\t\t Choisissez le niveau :\n\n");
    printf("\t\t\t\t\t\t 1. debutant   : mot court en minuscules \n");
    mot_masquer(mot_facile);
    printf("\t\t\t\t\t\t 2. Intermediaire : mot avec majuscules/minuscules \n ");
    mot_masquer(mot_intermediaire);
    printf("\t\t\t\t\t\t 3. expert  :  mot long \n");
    mot_masquer(mot_difficile);

    printf("\n\n\t\t\t\t\t\t Quel votre choix  de 1 vers 3 : ");
    scanf("%d", &niveau);
    printf("\n\n\n");
    getchar();  

    pause_console("\t\t\t\t \033[1;38;5;208m Niveau selectionne. Appuyez sur Entrer pour continuer...\n");

// Sélection du mot selon le niveau choisi
    switch(niveau) {
        case 1: mot_choisi = mot_facile;
        break;
        case 2: mot_choisi = mot_intermediaire;
        break;
        case 3: mot_choisi = mot_difficile;
        break;
        default: mot_choisi = mot_facile; // Valeur par d�fault
         niveau = 1;
    }

    strcpy(mot_secret, mot_choisi);  // Copie du mot choisi dans mot_secret
    afficher_niveau(niveau); // affichage du niveau

// Boucle principale du jeu

    while(erreurs < TENTATIVES_MAX) {
        char proposition;   // Lettre propos�e par l'utilisateur
        int lettre_trouvee = 0;   // Indicateur si une lettre a �t� trouv�

        afficher_pendu(erreurs);  // affichage du pendu
        afficher_mot_secret(mot_secret, lettres_decouvertes);
        montrer_essais(essais_precedents, nombre_essais);

// V�rification de la victoire

        int victoire = 1; // Supposition que le joueur a gagn�e
        for(int i = 0; mot_secret[i] != '\0'; i++) {
            int trouve = 0;
            for(int j = 0; lettres_decouvertes[j] != '\0'; j++) {
                if(mot_secret[i] == lettres_decouvertes[j] ||
                   tolower(mot_secret[i]) == tolower(lettres_decouvertes[j])) {
                    trouve = 1; // Lettre trouv�e
                    break;
                }
            }
            if(!trouve) {   // Si une lettre n'est pas trouv�e, le joueur n'a pas encore gagn�e
                victoire = 0;
                break;
            }
        }
// Si le joueur a gagn� , un message de f�licitations s'affiche

        if(victoire) {

    printf("\033[1;32m"); // couleur vert
    printf("\n\n  \t                  _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _");
    printf("\n  \t                  |     |     |     |     |     |     |     |     |     |     |     |     |     |");
    printf("\n  \t                  |  F  |  E  |  L  |  I  |  C  |  I  |  T  |  A  |  T  |  I  |  O  |  N  |  S  |                          ");
    printf("\n  \t                  |_ _ _| _ _ |_ _ _| _ _ |_ _ _| _ _ |_ _ _| _ _ |_ _ _|_ _ _|_ _ _|_ _ _|_ _ _| \n\n");
    printf("\033[0m"); // Reset text color

         return 0; // Fin du jeu en cas de victoire
        }

        printf("\033[1;35m\nProposez une lettre: \033[0m");
        scanf(" %c", &proposition);

// V�rification Si la lettre a d�ja� �t� essay�e

        int count = verifier_lettre_essayee(proposition, essais_precedents, nombre_essais);

    if (count > 0) {
        // Si la lettre a d�ja� �t� essay�e
        printf("\033[1;33mCette lettre est deja essayee . Prenez plus de temps a reflechir \033[0m\n");

        // Si elle a �t� essay�e pour la premi�re fois, on ne compte pas comme erreur
        if (count == 1) {
            continue; // On demande une nouvelle lettre sans compter comme erreur
        }
        if(count ==2 ){
        // Si elle a �t� essay�e plus d'une fois, cela se compte comme une erreur
        printf("\033[1;33mElle se compte comme une erreur !\033[0m\n");
        erreurs++; // Compte comme une erreur
    }
    }

        essais_precedents[nombre_essais++] = proposition;

        // Vérification des lettres dans le mot secret
        for(int i = 0; mot_secret[i] != '\0'; i++) {
            if(mot_secret[i] == proposition || tolower(mot_secret[i]) == tolower(proposition)) {
                lettres_decouvertes[strlen(lettres_decouvertes)] = mot_secret[i]; // Ajout de la lettre trouv�e
                lettre_trouvee = 1;
            }
        }

        if(lettre_trouvee) {
        afficher_message_correct(); // Appel de la fonction pour afficher le message de succ�s
    } else {
        erreurs++;
        printf("\033[1;31m\n  ^^^  Incorrect ! Cette lettre n'est pas dans le mot ! ^^^ \n\n\033[0m");
        printf("\033[1;31m  ^^^ Attention!! Il vous reste %d essais ^^^  \033[0m\n", TENTATIVES_MAX - erreurs);
    }
        afficher_tentatives(TENTATIVES_MAX - erreurs);
    }
// Si le joueur a �puis� ses tentatives
    afficher_pendu(erreurs);
    printf("\n\t\t*******************************************\n\n");
    printf("\033[1;31m"); // couleur rouge
    printf("   \t          *          VOUS AVEZ  PERDU           *\n\n");
    printf("\033[0m");
    printf("\t\t*******************************************\n\n");
    printf("Le mot etait: %s\n\n", mot_secret);

    return 0;
}

// Fonction pour masquer le mot � deviner
void mot_masquer(const char* mot) {
    printf("\n\t\t\t\t\t\t \033[1;32m Mot a deviner: \033[0m");
    for(int i = 0; mot[i] != '\0'; i++) {
        printf("*");
    }
    printf("(%d lettres)\n\n", (int)strlen(mot)); // Affiche le nombre de lettres
}

void afficher_pendu(int erreurs) {
    printf("  +---+\n");
    printf("  |   |\n");
    if (erreurs > 0) printf("  O   |\n"); // T�te
    if (erreurs > 1) printf("  |   |\n"); // Corps
    if (erreurs > 2) printf(" /"); // Bras gauche
    if (erreurs > 3) printf("|"); // Corps avec bras gauche
    if (erreurs > 4) printf("\\  |\n"); // Corps avec bras gauche et droit
    else if (erreurs > 2) printf("    |\n"); // Corps avec bras gauche sans bras droit
    if (erreurs > 5) printf(" /"); // Jambe gauche
    if (erreurs > 6) printf(" \\  |\n"); // Jambes gauche et droite
    else if (erreurs > 5) printf("   |\n"); // Jambe gauche sans jambe droite
    if (erreurs < 6) printf("      |\n"); // Pas de jambes
    printf("      |\n");
    printf("=========\n");
}
// Fonction pour afficher le mot secret avec les lettres d�couvertes
void afficher_mot_secret(const char* mot, const char lettres_decouvertes[]) {
    int longueur = strlen(mot);
    int largeur_cadre = longueur * 2 + 3;

    // Bordure sup�rieure
    printf("\n\t+");
    for (int i = 0; i < largeur_cadre; i++) {
        printf("-");
    }
    printf("+\n");

    // Ligne contenant le mot
    printf("\t | ");
    for (int i = 0; i < longueur; i++) {
        int trouve = 0;
        for (int j = 0; lettres_decouvertes[j] != '\0'; j++) {
            if (tolower(mot[i]) == tolower(lettres_decouvertes[j])) {
                trouve = 1;
                break;
            }
        }
        if (trouve) {
            printf("\033[1;32m%c \033[0m", mot[i]); // Affiche la lettre trouv�e en vert
        } else {
            printf("* ");         // Masque la lettre non trouv�e
        }
    }
    printf("|\n");

    // Bordure inf�rieure
    printf("\t+");
    for (int i = 0; i < largeur_cadre; i++) {
        printf("-");
    }
    printf("+\n\n");


    printf("\033[1;33m\t Mot a deviner: \033[0m");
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

// Fonction pour afficher les lettres d�ja� essay�es
void montrer_essais(char essais[] , int nombre_essais) {
    printf("\nLettres essayees: ");
    for(int i = 0; i < nombre_essais; i++) {
        printf("%c ", essais[i]);
    }
    printf("\n");
}

void afficher_message_avec_animation(const char* message) {
    for(int i = 0; message[i] != '\0'; i++) {
        printf("%c", message[i]);
        usleep(30000); // D�lai de 30 ms entre les caract�res
    }
    printf("\n");

}
void pause_console(const char* message) {
    printf("%s", message);
    fflush(stdout);  // Pour s'assurer que le message s'affiche
    getchar();  // Attend la touche Entr�e
    system("cls"); // Effacer l'affichage
}// Fonction de conversion pour le jeu du pendu



void Bienvenu_animation()
{
    printf("\n\n\n\n");
    printf("\033[1;33m"); //faire la couleur jaune
    printf("  \t\t                             _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _  \n");
    printf("  \t \t                            |     |     |     |     |     |     |     |     |     |\n");
    printf("  \t \t                            |  B  |  I  |  E  |  N  |  V  |  E  |  N  |  U  |  E  |\n");
    printf("  \t \t                            |_ _ _| _ _ |_ _ _| _ _ |_ _ _| _ _ |_ _ _| _ _ |_ _ _|");
    printf("\033[0m"); // Revenir a la couleur principale du texte
    printf("\n\n\n");
printf("\033[1;38;5;208m"); // couleur orange
printf("\t\t\t\t\t\t\t    * * * * * * * * * * * * *\n");
printf("\t\t\t\t\t\t\t    *    Au Jeu De Pendu    *\n");
printf("\t\t\t\t\t\t\t    * * * * * * * * * * * * *\n");
printf("\033[0m"); // // Revenir a la couleur principale du texte
printf("\n\n");
}

void afficher_niveau(int niveau) {
    printf("\n\n\n");
    printf("\033[1;35m\t\t\t\t\t ---------------------------\n\n");
    printf("\033[1;35m\t\t\t\t\t\t  niveau %d        \n\n", niveau);
    switch(niveau) {
        case 1: printf("\033[1;37m     \t\t\t\t\t      niveau debutant        \n\n");
        break;
        case 2: printf("\033[1;33m    \t\t\t\t\t    niveau  Intermediaire    \n\n");
        break;
        case 3: printf("\033[1;31m       \t\t\t\t\t     niveau expert       \n");
        break;
    }
    printf("\033[1;35m\t\t\t\t\t ---------------------------\n\033[0m");
}

// Mise � jour de l'affichage du mot � deviner
void afficher_mot(const char *mot, const char *decouvertes) {
    printf("\033[1;33mMot a� deviner: \033[0m"); // Affichage en orange
    for (const char *p = mot; *p; p++) {
        if (strchr(decouvertes, *p)) {
            printf("\033[0;32m%c\033[0m ", *p); // Lettres d�couvertes en vert
        } else {
            printf("_ "); // Lettres non d�couvertes
        }
    }
    printf("\n");
}

void afficher_tentatives(int tentatives_restantes) {
    printf("\033[1;36m\n+-----------------------------+\n\033[0m");
    printf("\033[1;36m |\033[0m  Tentatives restantes : \033[1;34m%d |\033[0m", tentatives_restantes);
    printf("\033[1;36m\n+-----------------------------+\n\033[0m");
}

void afficher_message_correct() {
    printf("\n\033[1;32m Bravo ! Vous avez trouve une lettre correcte !\033[0m\n");
}

int verifier_lettre_essayee(char lettre, char essais[], int nombre_essais) {
    int count = 0; // Compteur de la lettre essay�e
    for (int i = 0; i < nombre_essais; i++) {
        if (tolower(essais[i]) == tolower(lettre)) {
            count++; // Incr�mente le compteur si la lettre a �t� trouv�e
        }
    }
    return count; // Retourne le nombre de fois que la lettre a �t� trouv�e
}
