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

// definition tableau
typedef char t_plateau[TAILLE][TAILLE];
typedef char t_tabDeplacement[1000];

// procédures
void chargerPartie(t_plateau plateau, char fichier[]);
void afficherPlateau(t_plateau plateau, int compteur, int indiceZoom);
void enregistrerPartie(t_plateau plateau, char fichier[]);
void recupCoordsSoko(t_plateau plateau, int *ligneSoko, int *colonneSoko);
void deplacer(t_plateau plateau, char touche, int *lSoko, int *cSoko,int *compteur, int *indiceZoom);
void menu(int compteur);
void recommencer(t_plateau plateauJeu, char nom_fichier[30], int compteur, int indiceZoom);
void abandon(t_plateau plateauJeu, char nom_fichier[30]);
void enregistrerDeplacements(t_tabDeplacement t, int nb, char fic[]);
void rentrerCoord(int *ligne, int *colonne, t_tabDeplacement tableauDep);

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

    afficherPlateau(plateauJeu, compteur, indiceZoom); //affichage du plateau
    
    // reécupérations des coordonnées du sokoban
    recupCoordsSoko(plateauJeu, &ligneSoko, &colonneSoko);
    

    //tant que x pas pressé et que le tableau est non gagant
    while (touche != QUITTER && !gagne(plateauJeu)) {

        if (kbhit()){
            touche = getchar();

            // si la touche est z,q,s ou d
            if (touche == 'z' || touche == 'q' || touche == 's' || touche == 'd'){
               // déplacement a effectuer ou non
                deplacer(plateauJeu, touche, &ligneSoko, &colonneSoko, &compteur, &indiceZoom);
                 
                
                //raffraichissement du plateau
                    afficherPlateau(plateauJeu, compteur, indiceZoom);
                

                
                
               

                //verification du plateau gagnant ou non
                gagne(plateauJeu);
            }
            else if (touche == 'r'){ //si r est pressé
                compteur = 0; //réinitialisation du compteur
                //recommencer la partie
                recommencer(plateauJeu, nom_fichier, compteur, indiceZoom);
                
            }
            else if (touche == 'x'){ //si x est pressé
                abandon(plateauJeu, nom_fichier); //abandon de partie
            }
            else if (touche== '+'){
                indiceZoom++;
            }
            else if (touche== '-'){
                indiceZoom--;
            }
            
        }
    }
    if (gagne(plateauJeu)){//si le plateau est gagnant
    printf("vous avez gagné !"); 
    printf("\n");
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
////enregistrer deplacement
void enregistrerDeplacements(t_tabDeplacement t, int nb, char fic[]){
    FILE * f;

    f = fopen(fic, "w");
    fwrite(t,sizeof(char), nb, f);
    fclose(f);
}


//
/////menu
void menu(int compteur){
    printf("-----------------------------\n");
    printf("%22s", "MENU PRINCIPAL\n");//centrage de "MENU PRINCIPAL"
    printf("-----------------------------\n");
    printf("Touche gauche : 'q'\n");
    printf("Touche droite : 'd'\n");
    printf("Touche haut : 'z'\n");
    printf("Touche bas : 's'\n");
    printf("Recommencer la partie : 'r'\n");
    printf("Quitter le jeu : 'x'\n");
    printf("-----------------------------\n");
    printf("compteur : %d\n", compteur);// zone du compteur de deplacement
    printf("-----------------------------\n");
}

//
/////afficher le plateau
void afficherPlateau(t_plateau plateau, int compteur, int indiceZoom){
    int repLig, repCol;//nbr de rep du charactère
    system("clear"); //effacement du terminal
    menu(compteur);//affichage du menu

    //parcours de lignes
    for (int ligne = 0; ligne < TAILLE; ligne++){
        //parcours de colonnes
        for (repLig = 0; repLig < indiceZoom; repLig++){
            for (int colonne = 0; colonne < TAILLE; colonne++){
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
void deplacer(t_plateau plateau, char touche, int *lSoko, int *cSoko, int *compteur, int *indiceZoom){
    int depLig = 0; //valeur a ajouter a la ligne
    int depCol = 0;//valeur a ajouter a la colonne
    char posSuiv; //position suivante selon la touche 
    char posSuiv2;//position suivant PosSuiv selon la touche(Pour les caisses)


    switch (touche){
    case 'z': //si z pressé
        depLig--; //on monte de 1 dans le tableau
        break;
    case 'q'://si q pressé
        depCol--;//on va de 1 vers la gauche dans le tableau
        break;
    case 's'://si s pressé
        depLig++;//on descend de 1 dans le tableau
        break;
    case 'd'://si d pressé
        depCol++;//on va de 1 vers la droite dans le tableau
        break;
    }
   
    posSuiv = plateau[*lSoko+depLig][*cSoko+depCol];
    //definition de la position suivant PosSuiv
    posSuiv2 = plateau[*lSoko + depLig*2][*cSoko + depCol*2];

    if (posSuiv != MUR){ // si la pos suivante est un mur
        //si la pos suivante n'est pas une caisse (sur cible)
        if (posSuiv != CAISSE && posSuiv != CAISSE_CIBLE){
            

            if (posSuiv == CIBLE){//si la pos suivante est une cible; sokosurcible
                plateau[*lSoko + depLig][*cSoko + depCol] = SOKO_CIBLE;
            }
            else{ //sinon le sokoban reste le meme
                plateau[*lSoko + depLig][*cSoko + depCol] = SOKOBAN;
            }
            //si la pos est un soko sur cible, ca devient uune cible
            if (plateau[*lSoko][*cSoko] == SOKO_CIBLE){
                plateau[*lSoko][*cSoko] = CIBLE;
            }
            else{ //sinon ce sera su vide
                plateau[*lSoko][*cSoko] = ' ';
            }
            (*compteur)++;
        }
        //sinon si la pos apres caisse n'est pas une caisse/caisse sur cible
        else if (posSuiv2 != CAISSE && posSuiv2 != MUR && posSuiv2 != CAISSE_CIBLE){
        
            
            if (posSuiv == CIBLE || posSuiv == CAISSE_CIBLE){ //pos suiv = caise(sur sible)
                // sokoban sur cible
                plateau[*lSoko + depLig][*cSoko + depCol] = SOKO_CIBLE; 
            }
            else{//sinon sokoban se déplace
                plateau[*lSoko + depLig][*cSoko + depCol] = SOKOBAN;
            }

            if (plateau[*lSoko][*cSoko] == SOKO_CIBLE){ //si deja sokocible
                plateau[*lSoko][*cSoko] = CIBLE; //deplacement -> cible
            }
            else{//sinon du vide
                plateau[*lSoko][*cSoko] = ' ';
            }
            if (posSuiv2 == CIBLE){ //si la pos apres caisse est une cible
                //caisse sur cible
                plateau[*lSoko + depLig * 2][*cSoko + depCol * 2] = CAISSE_CIBLE;
            }
            else{ //sinon (pas une cible)
                //deplacement de la caisse
                plateau[*lSoko + depLig * 2][*cSoko + depCol * 2] = CAISSE;
            }
            *lSoko+=depLig;
            *cSoko+=depCol;
            (*compteur)++;
        }
         //definition de la position suivant 
    
    }

}

//
////recommencer partie
void recommencer(t_plateau plateauJeu, char nom_fichier[30], int compteur, int indiceZoom){
    char rep=' '; //caractère de réponse
    printf("Souhaitez-vous recommencer ? (oui:o/non:n puis entrer)");
    scanf("%c", &rep); //lecture de la réponse
    if (rep=='o'){ //si l'utilisateur recommence
        chargerPartie(plateauJeu, nom_fichier); //rechargement du plateau
        afficherPlateau(plateauJeu, compteur, indiceZoom); //affichage du plateau
    }
    
  
}
//
//abandon de partie
void abandon(t_plateau plateauJeu, char nom_fichier[30]){
    char rep;// 1ere réponse
    char nouveau_fichier[30]; //nouveau fichier à enregistrer

    printf("souhaitez-vous sauvegarder ? (oui:o/non:n puis entrer) :");
    scanf(" %c",&rep); //lecture de la reponse
    printf("\n");

    if (rep == 'o'){ // si l'utilisateur veut sauvegarder
   
    printf("quel est le nom du fichier ? : ");
    scanf("%s", nouveau_fichier);
    strcat(nouveau_fichier, ".sok");//lecture du nom du fichier
    enregistrerPartie(plateauJeu, nouveau_fichier);
    }  

}
