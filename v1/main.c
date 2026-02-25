// bibliothèques
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#define TAILLE 12

typedef char t_plateau[TAILLE][TAILLE];

void chargerPartie(t_plateau plateau, char fichier[]);
void afficherPlateau(t_plateau plateau);
void enregistrerPartie(t_plateau plateau, char fichier[]);
void menu();
void deplacer(t_plateau plateau, char touche);
void verifCaisseHaut(t_plateau plateau, int ligCaisse, int colCaisse);
void verifCaisseBas(t_plateau plateau, int ligCaisse, int colCaisse);
void verifCaisseGauche(t_plateau plateau, int ligCaisse, int colCaisse);
void verifCaisseDroite(t_plateau plateau, int ligCaisse, int colCaisse);
void coordsSoko(t_plateau plateau, int *ligneSoko, int *colonneSoko);
void recupTab(t_plateau plateau, int *compteur);
void ajoutTab(t_plateau plateau);
bool gagne(t_plateau plateau);

// chaque procédure doit être déclarée avant son utilisation

// constantes
// tableau
const char MUR = '#';     // 35
const char CAISSE = '$';  // 36
const char CIBLE = '.';   // 46
const char SOKOBAN = '@'; // 64
const char AUTRES_CASES = ' ';

// touches
const char HAUT = 'z';
const char BAS = 's';
const char GAUCHE = 'q';
const char DROITE = 'd';

// fonction lecture clavier
int kbhit()
{
    // la fonction retourne :
    // 1 si un caractere est present
    // 0 si pas de caractere présent
    int unCaractere = 0;
    struct termios oldt, newt;
    int ch;
    int oldf;

    // mettre le terminal en mode non bloquant
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    // restaurer le mode du terminal
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF)
    {
        ungetc(ch, stdin);
        unCaractere = 1;
    }
    return unCaractere;
}

// fonction principale
int main()
{
    // definiton des variables
    char nom_fichier[100];
    t_plateau plateau;

    // programme
    // menu principal
    // printf dans une fonction et afficher les touches dans cette fonction
    menu();

    // chargement du fichier
    printf("charger un fichier :\n");
    scanf("%s", nom_fichier);
    // peocedures
    chargerPartie(plateau, nom_fichier);
    afficherPlateau(plateau);
    afficherPlateau(plateau); // Affichage initial après chargement

    while (!gagne(plateau))
    {
        char touche;
        if (kbhit())
        {

            touche = getchar();
            deplacer(plateau, touche);
            menu();
            afficherPlateau(plateau);
        }
    }
}
//
//
//
//
// fonction pour recuperer les elt du tab
void compteurTab(t_plateau plateau, int *compteur)
{
    int compteur = 0;

    for (int ligne = 0; ligne < TAILLE; ligne++)
    {
        for (int colonne = 0; colonne < TAILLE; colonne++)
        {
            if (plateau[ligne][colonne] == CIBLE || plateau[ligne][colonne] == SOKOBAN)
            {
                *compteur++;
            }
        }
    }
}

void ajoutTab(t_plateau plateau)
{
}

// procedure pour charger la partie depuis un fichier

void chargerPartie(t_plateau plateau, char fichier[])
{
    FILE *f;
    char finDeLigne;

    f = fopen(fichier, "r");
    if (f == NULL)
    {
        printf("ERREUR SUR FICHIER \n");
        exit(EXIT_FAILURE);
    }
    else
    {
        for (int ligne = 0; ligne < TAILLE; ligne++)
        {
            for (int colonne = 0; colonne < TAILLE; colonne++)
            {
                fread(&plateau[ligne][colonne], sizeof(char), 1, f);
            }
            fread(&finDeLigne, sizeof(char), 1, f);
        }
        fclose(f);
    }
}

// procedure pour enregistrer la partie dans un fichier

void enregistrerPartie(t_plateau plateau, char fichier[])
{
    FILE *f;
    char finDeLigne = '\n';

    f = fopen(fichier, "w");
    for (int ligne = 0; ligne < TAILLE; ligne++)
    {
        for (int colonne = 0; colonne < TAILLE; colonne++)
        {
            fwrite(&plateau[ligne][colonne], sizeof(char), 1, f);
        }
        fwrite(&finDeLigne, sizeof(char), 1, f);
    }
    fclose(f);
}

// procedure pour afficher le plateau

void afficherPlateau(t_plateau plateau)
{
    for (int ligne = 0; ligne < TAILLE; ligne++)
    {
        for (int colonne = 0; colonne < TAILLE; colonne++)
        {
            printf("%c", plateau[ligne][colonne]);
        }
        printf("\n");
    }
    // conversion en table ascii dans la foction haute
}

// recupération des coordonées du sokoban

void coordsSoko(t_plateau plateau, int *ligneSoko, int *colonneSoko)
{
    for (int ligne = 0; ligne < TAILLE; ligne++)
    {
        for (int colonne = 0; colonne < TAILLE; colonne++)
        {
            if (plateau[ligne][colonne] == SOKOBAN)
            {
                *ligneSoko = ligne;
                *colonneSoko = colonne;
            }
        }
    }
}

// verifications des caisses
///
///
///
////BAS

void verifCaisseBas(t_plateau plateau, int ligCaisse, int colCaisse)
{
    if (plateau[ligCaisse][colCaisse + 1] != MUR && plateau[ligCaisse][colCaisse + 1] != CAISSE)
    {
        plateau[ligCaisse][colCaisse] = plateau[ligCaisse][colCaisse + 1];
        plateau[ligCaisse][colCaisse - 2] = plateau[ligCaisse][colCaisse - 1];
    }
}

////////////remplacer les déplacment de cette procedure par d'autres procedures
////HAUT
void verifCaisseHaut(t_plateau plateau, int ligCaisse, int colCaisse)
{
    if (plateau[ligCaisse][colCaisse - 1] != MUR && plateau[ligCaisse][colCaisse - 1] != CAISSE)
    {
        plateau[ligCaisse][colCaisse] = plateau[ligCaisse][colCaisse - 1];
        plateau[ligCaisse][colCaisse + 2] = plateau[ligCaisse][colCaisse + 1];
    }
}

////GAUCHE
void verifCaisseGauche(t_plateau plateau, int ligCaisse, int colCaisse)
{
    if (plateau[ligCaisse - 1][colCaisse] != MUR && plateau[ligCaisse - 1][colCaisse] != CAISSE)
    {
        plateau[ligCaisse][colCaisse] = plateau[ligCaisse - 1][colCaisse];
        plateau[ligCaisse + 2][colCaisse] = plateau[ligCaisse + 1][colCaisse];
    }
}

////DROITE
void verifCaisseDroite(t_plateau plateau, int ligCaisse, int colCaisse)
{
    if (plateau[ligCaisse + 1][colCaisse] != MUR && plateau[ligCaisse + 1][colCaisse] != CAISSE)
    {
        plateau[ligCaisse][colCaisse] = plateau[ligCaisse + 1][colCaisse];
        plateau[ligCaisse - 2][colCaisse] = plateau[ligCaisse - 1][colCaisse];
    }
}

// fonction deplacement

void deplacer(t_plateau plateau, char touche)
{
    int ligneSoko, colonneSoko;
    coordsSoko(plateau, &ligneSoko, &colonneSoko);

    if (touche == HAUT)
    {
        if (plateau[ligneSoko][colonneSoko - 1] != MUR)
        {
            if (plateau[ligneSoko][colonneSoko - 1] == CAISSE)
            {
                verifCaisseHaut(plateau, ligneSoko, colonneSoko - 1);
            }
            else
            {
                plateau[ligneSoko][colonneSoko] = plateau[ligneSoko][colonneSoko - 1];
            }
        }
    }

    if (touche == BAS)
    {
        if (plateau[ligneSoko][colonneSoko + 1] != MUR)
        {
            if (plateau[ligneSoko][colonneSoko + 1] == CAISSE)
            {
                verifCaisseBas(plateau, ligneSoko, colonneSoko + 1);
            }
            else
            {
                plateau[ligneSoko][colonneSoko] = plateau[ligneSoko][colonneSoko + 1];
            }
        }
    }
    if (touche == GAUCHE)
    {
        if (plateau[ligneSoko - 1][colonneSoko] != MUR)
        {
            if (plateau[ligneSoko - 1][colonneSoko] == CAISSE)
            {
                verifCaisseBas(plateau, ligneSoko - 1, colonneSoko);
            }
            else
            {
                plateau[ligneSoko][colonneSoko] = plateau[ligneSoko - 1][colonneSoko];
            }
        }
    }
    if (touche == DROITE)
    {
        if (plateau[ligneSoko + 1][colonneSoko] != MUR)
        {
            if (plateau[ligneSoko + 1][colonneSoko] == CAISSE)
            {
                verifCaisseBas(plateau, ligneSoko + 1, colonneSoko);
            }
            else
            {
                plateau[ligneSoko][colonneSoko] = plateau[ligneSoko + 1][colonneSoko];
            }
        }
    }
}

// procédure affichage menu

void menu()
{
    char txt[100] = "MENU PRINCIPAL";
    char barre[30] = "------------------------------";
    char gauche[50] = "Touche gauche : 'q'";
    char droite[50] = "Touche droite : 'd'";
    char haut[50] = "Touche haut : 'z'";
    char bas[50] = "Touche bas : 's'";
    char recommencer[50] = "Recommencer la partie : 'r'";
    char quitter[50] = "Quitter le jeu : 'x'";

    // menu principal
    // printf dans une fonction et afficher les touches dans cette fonction
    printf("%s", barre);
    printf("\n");

    printf("%20s", txt);
    printf("\n");

    printf("%s", barre);
    printf("\n");

    // affichage des touches
    printf("%s", gauche);
    printf("\n");

    printf("%s", droite);
    printf("\n");

    printf("%s", haut);
    printf("\n");

    printf("%s", bas);
    printf("\n");

    printf("%s", recommencer);
    printf("\n");

    printf("%s", quitter);
    printf("\n");

    printf("%s", barre);
    printf("\n");
}

bool gagne(t_plateau plateau)
{
    bool gagnee;
    for (int ligne = 0; ligne < TAILLE; ligne++)
    {
        for (int colonne = 0; colonne < TAILLE; colonne++)
        {
            if (plateau[ligne][colonne] == CAISSE)
            {
                gagnee = false;
            }
        }
    }
    return gagnee;
}