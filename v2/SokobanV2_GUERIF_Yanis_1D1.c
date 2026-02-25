/**
* @file Sokobanv2_GUERIF_Yanis_1D1.c
* @brief 2ème version du jeu "Sokoban"
* @author Yanis GUERIF
* @version 2.0
* @date 30/11/2025
*
* version 2 du jeu du Sokoban avec kes nouveles fonctionnalités
*undo et zoom (annuler le dernier coup et zoomer le plateau)
*/

// bibliothèques
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

// defition de taille de tableaux
#define TAILLE 12// taile du plateau
#define TAILLE_MAX 1000 //taille du tableau de déplacement

// constantes
const char MUR = '#';
const char CAISSE = '$';
const char CIBLE = '.';
const char SOKOBAN = '@';
const char VIDE = ' ';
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


// definition tableaux
typedef char t_plateau[TAILLE][TAILLE];//plateau de jeu
typedef char t_tabDeplacement[TAILLE_MAX];// tableau de déplacements

// procédures
void charger_partie(t_plateau plateau, char fichier[]);
void afficher_plateau(t_plateau plateau, int compteur, int indiceZoom,
     char nomfichier[50]);


void enregistrer_partie(t_plateau plateau, char fichier[]);
void recup_coords_soko(t_plateau plateau, int *ligneSoko, int *colonneSoko);

void deplacer(t_plateau plateau, t_tabDeplacement tableauDep, char touche,
     int *lSoko, int *cSoko,int *compteur);

void deplacer_soko(t_plateau plateau, int *lSoko, int *cSoko,
     int ligSuiv, int colSuiv);
void deplacer_caisse_soko(t_plateau plateau, int *lSoko, int *cSoko,
     int ligSuiv, int colSuiv, int ligSuiv2, int colSuiv2);


void menu(int compteur, char nomFichier[50]);
void recommencer(t_plateau plateauJeu, char nomfichier[50], 
    int compteur, int indiceZoom);
void abandon(t_plateau plateauJeu, t_tabDeplacement tabDep, int compteur);


void enregistrer_deplacements(t_tabDeplacement t, int nb, char fic[]);
void demande_enregistrer(t_tabDeplacement tabDep,int compteur);
void undo(t_plateau plateau, t_tabDeplacement tabDep, int *compteur,
     int *ligsoko, int *colsoko);



// fonctions
int kbhit();//lectrure de touches
bool gagne(t_plateau plateau);//gagné ou non

// definitions fonctions

// fonction principale
int main(){
    char fichier[50]; //le fichier à charger
    t_plateau plateauJeu;//le plateau de jeu
    t_tabDeplacement tabDep;//le tableau de déplacement
    char touche = '\0';//la touche pressée
    int ligneSoko=0, colonneSoko=0, compteur=0, indiceZoom=1; //coordsSoko/compteur/zoom

    // programme
    printf("charger un fichier (sans extension): ");
    scanf("%s", fichier);

    strcat(fichier, ".sok"); //ajout de l'extension .sok

    charger_partie(plateauJeu, fichier); //chargement du fichier

    afficher_plateau(plateauJeu, compteur, indiceZoom, fichier); //affichage du plateau
    
    // reécupérations des coordonnées du sokoban
    recup_coords_soko(plateauJeu, &ligneSoko, &colonneSoko);

    

    //tant que x pas pressé et que le tableau est non gagant
    while (touche != QUITTER && !gagne(plateauJeu)) {
        

        if (kbhit()){
            touche = getchar();

            // si la touche est z,q,s ou d
            if (touche == 'z' || touche == 'q' || touche == 's' || touche == 'd'){
               // déplacement a effectuer ou non
                deplacer(plateauJeu, tabDep, touche, &ligneSoko, &colonneSoko, &compteur);

                //raffraichissement du plateau
                afficher_plateau(plateauJeu, compteur, indiceZoom, fichier);

                //verification du plateau gagnant ou non
                gagne(plateauJeu);
            }
            else if (touche == 'r'){ //si r est pressé
                compteur = 0; //réinitialisation du compteur
                indiceZoom = 1; //réinitialisation du zoom
                //recommencer la partie
                recommencer(plateauJeu, fichier, compteur, indiceZoom);
                //recuperation des coords
                recup_coords_soko(plateauJeu, &ligneSoko, &colonneSoko);
                
                
            }
            else if (touche == 'x'){ //si x est pressé
                abandon(plateauJeu, tabDep, compteur ); //abandon de partie
            }
            else if (touche== '+'){//si + est pressé
                if (indiceZoom<3){// si l'indice de zoom est inférieur à 3
                    indiceZoom++;// on augmente l'indice de zoom
                    //raffraichissement du plateau en conséquence du zoom
                    afficher_plateau(plateauJeu, compteur, indiceZoom, fichier);
                }
            }
            else if (touche== '-'){//si - est pressé
                if (indiceZoom>1){//si l'indice de zoom est supérieur à 1
                    indiceZoom--;// on baisse l'indice de zoom
                    //raffraichissement du plateau en conséquence
                    afficher_plateau(plateauJeu, compteur, indiceZoom, fichier);
                }
            }
            else if (touche== 'u'){// si la touche u est pressée
                if (compteur>0){// si le compteur est supérieur à 0
                    compteur--;// on enlève 1 au compteur
                    undo(plateauJeu, tabDep, &compteur, &ligneSoko, &colonneSoko);//ancienne position
                    afficher_plateau(plateauJeu, compteur, indiceZoom, fichier);//raffraichissment
                }
            }
        }
    }
    if (gagne(plateauJeu)){//si le plateau est gagnant
        printf("vous avez gagné !"); 
        printf("\n");
        
        //demande d'enregistrement du tableau de coordonnées
        demande_enregistrer(tabDep, compteur);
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

void enregistrer_deplacements(t_tabDeplacement t, int nb, char fic[]){
    FILE * f;

    f = fopen(fic, "w");
    fwrite(t,sizeof(char), nb, f);
    fclose(f);
}

//demande d'enregistrement plateau

void demande_enregistrer(t_tabDeplacement tabDep, int compteur){
    char rep;//la réponse
    char nomFichier[50];// le nom du fichier de tableau de déplacement
    printf("souhaitez-vous enregistrer vos déplacements (oui:o/non:n)? : ");
    scanf(" %c", &rep);
    //si l'utilisateur accepte
    if (rep == 'o'){
        printf("quel est le nom du fichier(sans extension) ? : ");
        scanf("%s", nomFichier);
        strcat(nomFichier, ".dep");//ajout de l'extension .dep
        enregistrer_deplacements(tabDep,compteur, nomFichier);//enregistrement
    }

}

//undo
void undo(t_plateau plateau, t_tabDeplacement tabDep, 
    int *compteur, int *lSoko, int *cSoko){

    char rep= tabDep[*compteur];//recupération de l'ancien déplacement
    int depLig=0, depCol=0;//les valeurs qui mofient le déplacement
    int ligPrec, colPrec;//les coordonées précedent le sokoban
    int lCaisse=0, cCaisse=0;//les coordonnées de la caisse
    bool caisseDep=false;//vérification d'un déplacement de caisse
    
//incrématation des indices de déplacement et validation d'un mouvement de caisse
    switch(rep){
        case 'g'://si le déplacement était à gauche
            depCol++;
            break;
        case 'h'://si le déplacement était en haut
            depLig++;
            break;
        case 'b'://si le déplacement était en bas
            depLig--;
            break;
        case 'd'://si le déplacement était à droite
            depCol--;
            break;
        case 'G'://si le déplacement était à gauche et avec une caisse
            depCol++; caisseDep=true;
            break;
        case 'H'://si le déplacement était en haut et avec une caisse
            depLig++; caisseDep=true;
            break;
        case 'B'://si le déplacement était en bas et avec une caisse
            depLig--; caisseDep=true;
            break;
        case 'D'://si le déplacement était à droite et avec une caisse
            depCol--; caisseDep=true;
            break;
    }
    ligPrec = *lSoko + depLig;//calcul de l'indice de ligne précédent
    colPrec = *cSoko + depCol;//calcul de l'indice de colonne précédent

    if(caisseDep){//s'il y a un déplacement de caisse
        lCaisse= *lSoko - depLig;//calcul de l'indice de ligne de la caisse
        cCaisse= *cSoko - depCol;//calcul de l'indice de colonne de la caisse   

        if(plateau[lCaisse][cCaisse] == CAISSE_CIBLE){// si la caisse était sur cible
            plateau[lCaisse][cCaisse] = CIBLE;//on remet une cible
        }

        else{//sinon(une caisse simple)
            plateau[lCaisse][cCaisse] = VIDE;//on remet du vide
        }
        if(plateau[*lSoko][*cSoko]==SOKO_CIBLE){//si le sokoban était sur cible
            plateau[*lSoko][*cSoko] = CAISSE_CIBLE;//la caisse devient caisse sur cible
        }
        else{//sinon (sokoban simple)
            plateau[*lSoko][*cSoko] = CAISSE;// une simple caisse
        }
    }
    else{//sinon(pas de deplacement de caisse)
        if (plateau[*lSoko][*cSoko] == SOKO_CIBLE){// si le sokoban était sur cible
            plateau[*lSoko][*cSoko] = CIBLE;//on remet une cible
        }
        else{//sinon(sokoban simple)
            plateau[*lSoko][*cSoko] = VIDE;//on remet du vide
        }
    }
    //si la position précedant le sokoban était une caisse sur cible ou une cible
    if (plateau[ligPrec][colPrec] == CAISSE_CIBLE||
         plateau[ligPrec][colPrec] == CIBLE){
            
        plateau[ligPrec][colPrec] = SOKO_CIBLE;// la position pécédente devient sokocible
    }
    else{//sinon (tout hors cible)
        plateau[ligPrec][colPrec] = SOKOBAN;//la position précédente deviens un sokoban
    }
    *lSoko = ligPrec;//changement de l'indice de ligne du sokoban
    *cSoko = colPrec;//changement de l'indice de colonne du sokoban
}

/////charger la partie
void charger_partie(t_plateau plateau, char fichier[]){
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
void enregistrer_partie(t_plateau plateau, char fichier[])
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
void afficher_plateau(t_plateau plateau, int compteur,
     int indiceZoom, char nomFichier[50]){
    int repLig, repCol;//nbr de repétition du charactère
    system("clear"); //effacement du terminal
    menu(compteur, nomFichier);//affichage du menu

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
                        printf("@");//afficher un sokoban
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
void recup_coords_soko(t_plateau plateau, int *ligneSoko, int *colonneSoko){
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

    int depLig = 0; //la valeur à ajouter à la ligne
    int depCol = 0;// la valeur à ajoutter à la colonne
    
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

    //mise à jour des coordonnées suivant le sokoban
    ligSuiv = *lSoko + depLig;
    colSuiv = *cSoko + depCol;
    ligSuiv2 = *lSoko + (depLig * 2);
    colSuiv2 = *cSoko + (depCol * 2);

    //on récupère la position suivant le sokoban apres la touche pressé
    posSuiv = plateau[ligSuiv][colSuiv];

    //si la position suivant le sokoban n'est pas un mur
    if (posSuiv!=MUR){
        //si la position suivant le sokoban est une caise(sur cible)
        if (posSuiv == CAISSE || posSuiv == CAISSE_CIBLE){
         //on récupère la position deux fois après le sokoban après la touche pressé
            posSuiv2 = plateau[ligSuiv2][colSuiv2];
        }

        //si la position suivant le sokoban est un espace ou une cible
        if (posSuiv == VIDE || posSuiv == CIBLE){
            deplacer_soko(plateau, lSoko, cSoko, ligSuiv, colSuiv);//deplacement
            tableauDep[(*compteur)] = deplacement;//enregistrement du deplacement dans le tableau
            (*compteur)++; // incrémentation du compteur de déplacement 
        }

        //sinon si la position suivant le sokoban est une caisse(sur cible)
        else if (posSuiv == CAISSE || posSuiv == CAISSE_CIBLE){

            //si la postion apres la caisse n'est pas un mur ou une caisse(sur cible)
            if (posSuiv2 != MUR && posSuiv2 != CAISSE && posSuiv2 != CAISSE_CIBLE){

                deplacer_caisse_soko(plateau, lSoko, cSoko, ligSuiv, 
                colSuiv, ligSuiv2, colSuiv2);//deplacement
                tableauDep[(*compteur)] = deplacement-32;//enregistrement du deplacement dans le tableau
                                                         // -32 a une lettre donne sa majuscule en ASCII
                (*compteur)++; // incrémentation du compteur de déplacement 
            }
        }
    }
}


//déplacement sans caisse
void deplacer_soko(t_plateau plateau, int *lSoko, int *cSoko,
     int ligSuiv, int colSuiv){
    //si la position suivant le sokoban est une cible
    if(plateau[ligSuiv][colSuiv] == CIBLE){
        plateau[ligSuiv][colSuiv] = SOKO_CIBLE;// sokoban sur cible
    }
    else{// sinon (du vide)
        plateau[ligSuiv][colSuiv] = SOKOBAN;//sokoban
    }

    //si le sokoban était sur une cible
    if (plateau[*lSoko][*cSoko] == SOKO_CIBLE){
        plateau[*lSoko][*cSoko] = CIBLE;//cible
    }
    //sinon (sokoban simple)
    else{
        plateau[*lSoko][*cSoko] = VIDE;//du vide
    }
    //modification des coordonnées
    *lSoko = ligSuiv;// incrémentation de l'indice de ligne du sokoban
    *cSoko = colSuiv;// incrémentation de l'indice de colonne du sokoban
}

//deplacement avec caisse

void deplacer_caisse_soko(t_plateau plateau, int *lSoko, int *cSoko, 
int ligSuiv, int colSuiv, int ligSuiv2, int colSuiv2){
    //si la postion suivant la caisse est une cible
    if (plateau[ligSuiv2][colSuiv2] == CIBLE){
        plateau[ligSuiv2][colSuiv2] = CAISSE_CIBLE;//caisse sur cible
    }
    //sinon (du vide)
    else{
        plateau[ligSuiv2][colSuiv2] = CAISSE;//caisse
    }
    // si la caisse était sur cible
    if(plateau[ligSuiv][colSuiv] == CAISSE_CIBLE){
        plateau[ligSuiv][colSuiv] = SOKO_CIBLE;//sokoban sur cible
    }
    //sinon (une caisse simple)
    else{
        plateau[ligSuiv][colSuiv] = SOKOBAN;//sokoban
    }
    //si le sokoban était sur cible
    if (plateau[*lSoko][*cSoko] == SOKO_CIBLE){
        plateau[*lSoko][*cSoko] = CIBLE;//cible
    }
    //sinon(sokoban simple)
    else{
        plateau[*lSoko][*cSoko] = VIDE;//du vide
    }
    //modification des coordonnées
    *lSoko = ligSuiv;// incrémentation de l'indice de ligne du sokoban
    *cSoko = colSuiv;// incrémentation de l'indice de colonne du sokoban
}


//
////recommencer partie
void recommencer(t_plateau plateauJeu, char nomFichier[50],
     int compteur, int indiceZoom){

    char rep=' '; //caractère de réponse
    printf("Souhaitez-vous recommencer ? (oui:o/non:n puis entrer)");
    scanf("%c", &rep); //lecture de la réponse
    if (rep=='o'){ //si l'utilisateur recommence
        charger_partie(plateauJeu, nomFichier); //rechargement du plateau
        afficher_plateau(plateauJeu, compteur, indiceZoom, nomFichier); //affichage du plateau
    }
}
//
//abandon de partie
void abandon(t_plateau plateauJeu, t_tabDeplacement tabDep, int compteur){
    char rep;// réponse
    char fichierSauvegarde[50]; //nouveau fichier à enregistrer

    if (compteur!=0){// si le compteur est diffférent de 0
        demande_enregistrer(tabDep, compteur);//enregistrement des déplacements
    }

    printf("souhaitez-vous sauvegarder ? (oui:o/non:n puis entrer) :");
    scanf(" %c",&rep); //lecture de la reponse
    printf("\n");
    
    if (rep == 'o'){ // si l'utilisateur veut sauvegarder
   
    printf("quel est le nom du fichier ? : ");
    scanf("%s", fichierSauvegarde);
    strcat(fichierSauvegarde, ".sok");//lecture du nom du fichier
    enregistrer_partie(plateauJeu, fichierSauvegarde);
    }  

}
