// bibliothèques
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

// defition de taille de tableaux
#define TAILLE 12
#define TAILLE_MAX 1000


// constantes
const char MUR = '#';
const char CAISSE = '$';
const char CIBLE = '.';
const char SOKOBAN = '@';
const char AUTRES_CASES = ' ';
const char CAISSE_CIBLE = '*';
const char SOKO_CIBLE = '+';


// actions possibles
const char QUITTER = 'x';
const char REJOUER = 'r';
const char ZOOM = '+';
const char DEZOOM = '-';

//déplacements tab_deplacement

const char GAUCHE='g';
const char HAUT='h';
const char BAS='b';
const char DROITE='d';
const char CAISSE_GAUCHE='G';
const char CAISSE_HAUT='H';
const char CAISSE_BAS='B';
const char CAISSE_DROITE='D';


// definition tableau
typedef char t_plateau[TAILLE][TAILLE];
typedef char t_tabDeplacement[1000];

// procédures
void chargerPartie(t_plateau plateau, char fichier[]);
void afficherPlateau(t_plateau plateau, int compteur, int indiceZoom,
     char nom_fichier[50]);


void enregistrerPartie(t_plateau plateau, char fichier[]);
void recupCoordsSoko(t_plateau plateau, int *ligneSoko, int *colonneSoko);

void deplacer(t_plateau plateau, t_tabDeplacement tableauDep, char touche,
     int *lSoko, int *cSoko,int *compteur);

void deplacerSoko(t_plateau plateau, int *lSoko, int *cSoko, int ligSuiv, int colSuiv);
void deplacerCaisseSoko(t_plateau plateau, int *lSoko, int *cSoko,
     int ligSuiv, int colSuiv, int ligSuiv2, int colSuiv2);


void menu(int compteur, char nomFichier[50]);
void recommencer(t_plateau plateauJeu, char nom_fichier[30], int compteur, int indiceZoom);
void abandon(t_plateau plateauJeu, t_tabDeplacement tabDep, int compteur);


void enregistrerDeplacements(t_tabDeplacement t, int nb, char fic[]);
void undo(t_plateau plateau, t_tabDeplacement tabDep, int *compteur, int *ligsoko, int *colsoko);



// fonctions
int kbhit(); //lectrure de touches
bool gagne(t_plateau plateau); // gagné ou non

// definitions fonctions

// fonction principale
int main(){
    char nom_fichier[30]; //le fichier à charger
    t_plateau plateauJeu;//le plateau de jeu
    t_tabDeplacement tabDep;
    char touche = '\0';//la touche pressée
    int ligneSoko=0, colonneSoko=0, compteur=0, indiceZoom=1; //coordsSoko/compteur/zoom

    // programme
    printf("charger un fichier (sans extension): ");
    scanf("%s", nom_fichier);

    strcat(nom_fichier, ".sok"); //ajout de l'extension .sok

    chargerPartie(plateauJeu, nom_fichier); //chargement du fichier

    afficherPlateau(plateauJeu, compteur, indiceZoom, nom_fichier); //affichage du plateau
    
    // reécupérations des coordonnées du sokoban
    recupCoordsSoko(plateauJeu, &ligneSoko, &colonneSoko);

    

    //tant que x pas pressé et que le tableau est non gagant
    while (touche != QUITTER && !gagne(plateauJeu)) {
        

        if (kbhit()){
            touche = getchar();

            // si la touche est z,q,s ou d
            if (touche == 'z' || touche == 'q' || touche == 's' || touche == 'd'){
               // déplacement a effectuer ou non
                deplacer(plateauJeu, tabDep, touche, &ligneSoko, &colonneSoko, &compteur);

                //raffraichissement du plateau
                afficherPlateau(plateauJeu, compteur, indiceZoom, nom_fichier);

                //verification du plateau gagnant ou non
                gagne(plateauJeu);
            }
            else if (touche == 'r'){ //si r est pressé
                compteur = 0; //réinitialisation du compteur
                indiceZoom = 1; //réinitialisation du zoom
                //recommencer la partie
                recommencer(plateauJeu, nom_fichier, compteur, indiceZoom);
                //recuperation des coords
                recupCoordsSoko(plateauJeu, &ligneSoko, &colonneSoko);
                
                
            }
            else if (touche == 'x'){ //si x est pressé
                abandon(plateauJeu, tabDep, compteur ); //abandon de partie
            }

            else if (touche== '+'){
                if (indiceZoom<3){
                    indiceZoom++;
                    afficherPlateau(plateauJeu, compteur, indiceZoom, nom_fichier);
                }
            }

            else if (touche== '-'){
                if (indiceZoom>1){
                    indiceZoom--;
                    afficherPlateau(plateauJeu, compteur, indiceZoom, nom_fichier);
                }
            }
            else if (touche== 'u'){
                if (compteur>0){
                    compteur--;
                    undo(plateauJeu, tabDep, &compteur, &ligneSoko, &colonneSoko);
                    afficherPlateau(plateauJeu, compteur, indiceZoom, nom_fichier);
                }
            }
        }
    }
    if (gagne(plateauJeu)){//si le plateau est gagnant
    printf("vous avez gagné !"); 
    printf("\n");

    printf("veuillez enregistrer vos déplacements dans. un fichier;\n");
    printf("quel est le nom du fichier ? (sans extension) : ");

    scanf("%s", nom_fichier);//lecture du nom
    strcat(nom_fichier, ".dep"); //ajout de l'extension .dep

    enregistrerDeplacements(tabDep, compteur, nom_fichier); //enregistrement des déplacements
    }
    return 0;//fin du main
    
}
//  fonction lecture clavier
int kbhit(){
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

    if (ch != EOF){
        ungetc(ch, stdin);
        unCaractere = 1;
    }
    return unCaractere;
}

//
/// verificaion plateau gagnant
bool gagne(t_plateau plateau){
    //parcours de lignes
    bool gagne = true;
    for (int ligne = 0; ligne < TAILLE; ligne++){      
        //parcours de colonnes
        for (int colonne = 0; colonne < TAILLE; colonne++){ 
            
            //verification s'il reste des caisses non plaçées
            if (plateau[ligne][colonne] ==CAISSE){
                gagne=false; // plateau non gagnant
            }
            
        }
    }
    return gagne; // renvoie si le plateau est gagnant ou non
}



//définitions des procedures


//enregistrement des deplacements

void enregistrerDeplacements(t_tabDeplacement t, int nb, char fic[]){
    FILE * f;

    f = fopen(fic, "w");
    fwrite(t,sizeof(char), nb, f);
    fclose(f);
}

//undo

void undo(t_plateau plateau, t_tabDeplacement tabDep, 
    int *compteur, int *lSoko, int *cSoko){

    char rep= tabDep[*compteur];
    int depLig=0, depCol=0; 
    int ligPrec, colPrec;
    int lCaisse=0, cCaisse=0;
    bool caisseDep=false;
    

    switch(rep){
        case GAUCHE:
            depCol++;
            break;
        case HAUT:
            depLig++;
            break;
        case BAS:
            depLig--;
            break;
        case DROITE:
            depCol--;
            break;
        case CAISSE_GAUCHE:
            depCol++; caisseDep=true;
            break;
        case CAISSE_HAUT:
            depLig++; caisseDep=true;
            break;
        case CAISSE_BAS:
            depLig--; caisseDep=true;
            break;
        case CAISSE_DROITE:
            depCol--; caisseDep=true;
            break;
    }
    ligPrec = *lSoko + depLig;
    colPrec = *cSoko + depCol;

      if(plateau[*lSoko][*cSoko] == SOKO_CIBLE){
        plateau[*lSoko][*cSoko] = CIBLE;//
    }
    else{
        plateau[*lSoko][*cSoko] = AUTRES_CASES;//
    }

    if (caisseDep){
        lCaisse= *lSoko - depLig;
        cCaisse= *cSoko - depCol;

        if (plateau[lCaisse][cCaisse] == CAISSE_CIBLE){
            plateau[lCaisse][cCaisse] = CIBLE;//
        }
        else{
            plateau[lCaisse][cCaisse] = AUTRES_CASES;//
        }

        if (plateau[*lSoko][*cSoko]==CIBLE){
            plateau[*lSoko][*cSoko] = CAISSE_CIBLE;
        }
        else{
            plateau[*lSoko][*cSoko] = CAISSE;
        }

        if (plateau[ligPrec][colPrec] == CAISSE_CIBLE|| plateau[ligPrec][colPrec] == CIBLE){
            plateau[ligPrec][colPrec] = SOKO_CIBLE;//
        }
        else{
            plateau[ligPrec][colPrec] = SOKOBAN;//
        }
        *lSoko = ligPrec;
        *cSoko = colPrec;

    }

    ////si la positon de base est un sokoban sur cible
    //if (plateau[*lSoko][*cSoko] == CIBLE){
    //    plateau[*lSoko][*cSoko] = SOKO_CIBLE;
    //}
    ////sinon (la position de base est un sokoban)
    //else{
    //    plateau[*lSoko][*cSoko] = SOKOBAN;//du vide
    //}


}

/////charger la partie
void chargerPartie(t_plateau plateau, char fichier[]){
    FILE *f;
    char finDeLigne;

    f = fopen(fichier, "r");
    if (f == NULL){
        printf("ERREUR SUR FICHIER \n");
        exit(EXIT_FAILURE);
    }
    else {
        for (int ligne = 0; ligne < TAILLE; ligne++){
            for (int colonne = 0; colonne < TAILLE; colonne++)
            {
                fread(&plateau[ligne][colonne], sizeof(char), 1, f);
            }
            fread(&finDeLigne, sizeof(char), 1, f);
        }
        fclose(f);
    }
}

//
/////enregistrer la partie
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

//
/////menu
void menu(int compteur, char nomFichier[50]){
    printf("-----------------------------\n");
    printf("%22s", "MENU PRINCIPAL\n");//centrage de "MENU PRINCIPAL"
    printf("-----------------------------\n");
    printf("Nom du fichier : %s\n", nomFichier);
    printf("-----------------------------\n");
    printf("Touche gauche : 'q'\n");
    printf("Touche droite : 'd'\n");
    printf("Touche haut : 'z'\n");
    printf("Touche bas : 's'\n");
    printf("Recommencer la partie : 'r'\n");
    printf("Quitter le jeu : 'x'\n");
    printf("Zoom : '+'\n");
    printf("Dézoom : '-'\n");
    printf("Retour en arrière : 'u'\n");
    printf("-----------------------------\n");
    printf("compteur : %d\n", compteur);// zone du compteur de deplacement
    printf("-----------------------------\n");

}

//
/////afficher le plateau
void afficherPlateau(t_plateau plateau, int compteur, int indiceZoom, char nom_fichier[50]){
    int repLig, repCol;//nbr de rep du charactère
    system("clear"); //effacement du terminal
    menu(compteur, nom_fichier);

    //parcours de lignes
    for (int ligne = 0; ligne < TAILLE; ligne++){
        //repetition de lignes
        for (repLig = 0; repLig < indiceZoom; repLig++){
            //parcours de colonnes
            for (int colonne = 0; colonne < TAILLE; colonne++){
                //repetition de colonnes
                 for (repCol = 0; repCol < indiceZoom; repCol++){
            //si le caractère est un Soko sur cible

                    if (plateau[ligne][colonne] == SOKO_CIBLE){ 
                        printf("@");//afficher le sokoban
                    }
            //sinon si le caractère est une caisse sur cible
                    else if (plateau[ligne][colonne] == CAISSE_CIBLE){
                        printf("$");//afficher une caisse
                    }
                    //sinon
                    else{
                        printf("%c", plateau[ligne][colonne]); //affichage du caractère
                    }
                }
            }
            printf("\n");//retour a la ligne
        }
    }
}

//
/////récuperer les coords du sokoban
void recupCoordsSoko(t_plateau plateau, int *ligneSoko, int *colonneSoko){
    //parcours de lignes
    for (int ligne = 0; ligne < TAILLE; ligne++){
        //parcours de colonnes
        for (int colonne = 0; colonne < TAILLE; colonne++){
            //si les coordonnées sont celles du sokoban (aussi sur cible)
            if (plateau[ligne][colonne] == SOKOBAN || plateau[ligne][colonne] == SOKO_CIBLE){
                *ligneSoko = ligne; //enregistrement de la ligne du sokoban
                *colonneSoko = colonne;// enregistrement de la colonne du soko
            }
        }
    }
}

//
/////deplacement
void deplacer(t_plateau plateau, t_tabDeplacement tableauDep,char touche, 
    int *lSoko, int *cSoko, int *compteur){

    int depLig = 0; 
    int depCol = 0;
    
    // chiffra à ajouter aux coordonées du sokoban
    int ligSuiv, colSuiv;// coords position devant le joueur
    int ligSuiv2, colSuiv2;// coords  2eme position devant le joueur
    
    char posSuiv; // position suivant le sokoban
    char posSuiv2;// position deux fois après le sokoban

    char deplacement;// deplacement à enregistrer


    switch (touche){
        case 'z': 
            depLig--; //on monte de 1 dans le tableau 
            deplacement = HAUT;//deplacement vers le haut a enregistrer
            break;
        case 'q': 
            depCol--;//on descend de 1 dans le tableau
            deplacement = GAUCHE;//deplacement vers la gauche a enregistrer
            break;
        case 's': 
            depLig++;//on va a gauche de 1 dans le tableau
            deplacement = BAS;//deplacement vers le bas a enregistrer
            break;
        case 'd': 
            depCol++; // on va droite de 1 dans le tableau
            deplacement = DROITE;//deplacement vers la droite a enregistrer
            break;
    }

    //mise a jour des coordonnées suivant le sokoban
    ligSuiv = *lSoko + depLig;
    colSuiv = *cSoko + depCol;
    ligSuiv2 = *lSoko + (depLig * 2);
    colSuiv2 = *cSoko + (depCol * 2);

    //on récupère las position suivant le sokoban apres la touche pressé
    posSuiv = plateau[ligSuiv][colSuiv];

    //si la position suivant le sokoban n'est pas un mur
    if (posSuiv!=MUR){
        //si la position suivant le sokoban est une caise(sur cible)
        if (posSuiv == CAISSE || posSuiv == CAISSE_CIBLE){
         //on récupère la position deux fois après le sokoban après la touche pressé
            posSuiv2 = plateau[ligSuiv2][colSuiv2];
        }

        //si la position suivant le sokoban est un espace ou une cible
        if (posSuiv == AUTRES_CASES || posSuiv == CIBLE){
            deplacerSoko(plateau, lSoko, cSoko, ligSuiv, colSuiv);//deplacement
            tableauDep[(*compteur)] = deplacement;//enregistrement du deplacement dans le tableau
            (*compteur)++; // incrémentation du compteur de déplacement 
        }

        //sinon si la position suivant le sokoban est une caisse(sur cible)
        else if (posSuiv == CAISSE || posSuiv == CAISSE_CIBLE){

            //si la postion apres la caisse n'est pas un mur ou une caisse(sur cible)
            if (posSuiv2 != MUR && posSuiv2 != CAISSE && posSuiv2 != CAISSE_CIBLE){

                deplacerCaisseSoko(plateau, lSoko, cSoko, ligSuiv, 
                colSuiv, ligSuiv2, colSuiv2);//deplacement
                tableauDep[(*compteur)] = deplacement-32;//enregistrement du deplacement dans le tableau
                                                         // -32 a une lettre donne sa majuscule en ASCII
                (*compteur)++; // incrémentation du compteur de déplacement 
            }
        }
    }
}


//déplacement sans caisse
void deplacerSoko(t_plateau plateau, int *lSoko, int *cSoko, int ligSuiv, int colSuiv){
    //si la position suivante est une cible
    if(plateau[ligSuiv][colSuiv] == CIBLE){
        plateau[ligSuiv][colSuiv] = SOKO_CIBLE;// sokoban sur cible
    }
    else{// sinon (du vide)
        plateau[ligSuiv][colSuiv] = SOKOBAN;//sokoban
    }

    //si la positon de base est un sokoban sur cible
    if (plateau[*lSoko][*cSoko] == SOKO_CIBLE){
        plateau[*lSoko][*cSoko] = CIBLE;//cible
    }
    //sinon (la position de base est un sokoban)
    else{
        plateau[*lSoko][*cSoko] = AUTRES_CASES;//du vide
    }
    //modification des coordonnées
    *lSoko = ligSuiv;// incrémentation de l'indice de ligne du sokoban
    *cSoko = colSuiv;// incrémentation de l'indice de colonne du sokoban
}

//deplacement avec caisse

void deplacerCaisseSoko(t_plateau plateau, int *lSoko, int *cSoko, 
int ligSuiv, int colSuiv, int ligSuiv2, int colSuiv2){
    //si la postion suivant la caisse est une cible
    if (plateau[ligSuiv2][colSuiv2] == CIBLE){
        plateau[ligSuiv2][colSuiv2] = CAISSE_CIBLE;//caisse sur cible
    }
    //sinon (du vide)
    else{
        plateau[ligSuiv2][colSuiv2] = CAISSE;//caisse
    }
    // si la position suivant le sokoban est une caisse sur cible
    if(plateau[ligSuiv][colSuiv] == CAISSE_CIBLE){
        plateau[ligSuiv][colSuiv] = SOKO_CIBLE;//sokoban sur cible
    }
    //sinon (du vide)
    else{
        plateau[ligSuiv][colSuiv] = SOKOBAN;//sokoban
    }
    //si la postion de base est un sokoban sur cible
    if (plateau[*lSoko][*cSoko] == SOKO_CIBLE){
        plateau[*lSoko][*cSoko] = CIBLE;//cible
    }
    //sinon
    else{
        plateau[*lSoko][*cSoko] = AUTRES_CASES;//du vide
    }
    //modification des coordonnées
    *lSoko = ligSuiv;// incrémentation de l'indice de ligne du sokoban
    *cSoko = colSuiv;// incrémentation de l'indice de colonne du sokoban
}


//
////recommencer partie
void recommencer(t_plateau plateauJeu, char nom_fichier[30], int compteur, int indiceZoom){
    char rep=' '; //caractère de réponse
    printf("Souhaitez-vous recommencer ? (oui:o/non:n puis entrer)");
    scanf("%c", &rep); //lecture de la réponse
    if (rep=='o'){ //si l'utilisateur recommence
        chargerPartie(plateauJeu, nom_fichier); //rechargement du plateau
        afficherPlateau(plateauJeu, compteur, indiceZoom, nom_fichier); //affichage du plateau
    }
    
  
}
//
//abandon de partie
void abandon(t_plateau plateauJeu, t_tabDeplacement tabDep, int compteur){
    char rep;// réponse
    char fichier_sauvegarde[30]; //nouveau fichier à enregistrer
    char fichier_dep[30]; //nouveau fichier des déplacements

    printf("veuillez enregistrer vos déplacements dans. un fichier;\n");
    printf("quel est le nom du fichier ? (sans extension) : ");

    scanf("%s", fichier_dep);//lecture du nom
    strcat(fichier_dep, ".dep"); //ajout de l'extension .dep

    enregistrerDeplacements(tabDep, compteur, fichier_dep); //enregistrement des déplacements

    printf("souhaitez-vous sauvegarder ? (oui:o/non:n puis entrer) :");
    scanf(" %c",&rep); //lecture de la reponse
    printf("\n");

    if (rep == 'o'){ // si l'utilisateur veut sauvegarder
   
    printf("quel est le nom du fichier ? : ");
    scanf("%s", fichier_sauvegarde);
    strcat(fichier_sauvegarde, ".sok");//lecture du nom du fichier
    enregistrerPartie(plateauJeu, fichier_sauvegarde);
    }  

}
