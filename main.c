#include<stdio.h>
#include<stdlib.h>
#include<string.h>

// structure du Livre
typedef struct {
    char titre[50];
    char auteur[50];
    int code;
    int annee;
    int disponible;
} Livre;

//structure du liste chaineee du livres
typedef struct ElementLivre{
    Livre info;
    struct ElementLivre *suivant;
}ElementLivre;

//structure du Pile( permet du recuperer le dernier element qui a eté supprimé)
typedef struct PilesNoeud{
     Livre info;
     struct PilesNoeud *suivant;
}PilesNoeud;

//structure du Demande
typedef struct{
    char nomlecteur[50];
    char prenomlecteur[50];
    int  livreID;
}Demande;

//structure du File(FIFO permet de server le premier qui arrive )
typedef struct FilesNoeud{
     Demande demande;
     struct FilesNoeud *suivant;
}FilesNoeud;

typedef struct{
     FilesNoeud *debut;
     FilesNoeud *fin;
}File;


// 1- Ajouter un nouveau livre
ElementLivre* ajouterLivre(ElementLivre *L){
     ElementLivre *nouv=(ElementLivre*)malloc(sizeof(ElementLivre));//creation d'un nouveau noeud
     if(nouv==NULL){
        exit(0);//erreur d'allocation  dans la memoire
     }
     else{
        printf("Le titre du livre :\n");
        scanf(" %[^\n]",nouv->info.titre);
        printf("L'auteur du livre :\n");
        scanf(" %[^\n]",nouv->info.auteur);
        printf("Le code du livre :\n");
        scanf("%d",&nouv->info.code);
        printf("L'année du publication :\n");
        scanf("%d",&nouv->info.annee);
        nouv->info.disponible=1;
        nouv->suivant=L; //inserer a la tete
     }
     return nouv; //return la nouvelle pointeur de tete

}
//Afficher livre
void afficherLivre(ElementLivre *liste) {
    if (liste == NULL) {
        printf("\nLa bibliothèque est vide.\n");
        return;
    }
    // Affichage des en-têtes du tableau de données
    printf("\n%-10s %-25s %-20s %-8s %-12s\n", "CODE", "TITRE", "AUTEUR", "ANNEE", "STATUT");
    printf("----------------------------------------------------------------------------\n");

    ElementLivre *tmp = liste;
    while (tmp != NULL) {
        printf("%-10d %-25s %-20s %-8d %-12s\n",tmp->info.code, tmp->info.titre, tmp->info.auteur,
        tmp->info.annee,tmp->info.disponible ? "Disponible" : "Emprunté");
        tmp = tmp->suivant; // On fait glisser le pointeur sur le noeud suivant
    }
}

// 3- Rechercher un livre
ElementLivre* chercherLivre(ElementLivre *liste, int code) {
    ElementLivre *tmp = liste;
    while (tmp != NULL) {
        if (tmp->info.code == code) {
            return tmp; // Succès : renvoie le pointeur sur le livre trouvé
        }
        tmp = tmp->suivant;
    }
    return NULL; // Échec : la boucle s'est finie sans trouver le code
}
// 4- Supprimer un livre
ElementLivre* supprimerlivre(ElementLivre *L ,PilesNoeud **pile){
    int code;
    ElementLivre *tmp=NULL;
    ElementLivre *pt=L;

    printf("Entrer le code du livre :");
    scanf("%d",&code);

    //chercher le livre 2 pointeurs deplace pour trouver le code a supprimer
    while(pt!=NULL && pt->info.code!=code){
        tmp=pt;
        pt=pt->suivant;
    }

    if(pt==NULL){
       printf("Le livre a supprimer n'existe pas !");
       return L;
    }
    //sauvegarder dans pile
    PilesNoeud *nouvPile=(PilesNoeud*)malloc(sizeof(PilesNoeud));
    if(nouvPile == NULL){
        printf("Erreur d'allocation mémoire\n");
        return L;
    }
    nouvPile->info=pt->info;
    nouvPile->suivant=*pile;
    *pile=nouvPile;

    //supprimer
    if(tmp==NULL){
        L=pt->suivant;  //premier noeud
    }
    else{
            tmp->suivant=pt->suivant; //autre
    }
    free(pt);
    printf("Livre supprimé avec succé !");
    return L;
}

// 5- Restaurer  le dernier livre supprimer (---Pile---)
ElementLivre* resauterLivre(ElementLivre *L,PilesNoeud **pile){
    if(*pile==NULL){
        printf("Il n'existe aucun livre a resauter !");
        return L;
    }
    ElementLivre *nouv=(ElementLivre*)malloc(sizeof(ElementLivre));
    if(nouv == NULL){
        printf("Erreur d'allocation mémoire\n");
        return L;
    }
    nouv->info=(*pile)->info;
    nouv->suivant=L;
    L=nouv;
    PilesNoeud *tmp=*pile;
    *pile=(*pile)->suivant;
    free(tmp);
    printf("Livre restaure .");
    return L;
}

// 6- Modifier les informations d'un livre
void modifierLivre(ElementLivre *L){
    int code;
    printf("Entrer le code du livre a modifier : ");
    scanf("%d",&code);

    ElementLivre *tmp=L;
    while(tmp!=NULL){
        if(tmp->info.code==code){
           printf("Nouveau titre : ");
           scanf(" %[^\n]", tmp->info.titre);
           printf("Nouvel auteur : ");
           scanf(" %[^\n]", tmp->info.auteur);
           printf("Nouvelle année : ");
           scanf("%d", &tmp->info.annee);
           printf("Le livre a été modifier avec succès.\n");
           return;
       }
       tmp=tmp->suivant;
    }
    printf("Livre introuvable !\n");
}

// 7- Afficher les livres disponibles
void afficherLivreDisponible(ElementLivre *liste) {
    int trouve = 0;
    ElementLivre *tmp = liste;
    printf("\n--- Livres Disponibles ---\n");
    while (tmp != NULL) {
        if (tmp->info.disponible == 1) { // Filtre d'affichage
            if (!trouve) {
                printf("%-10s %-25s %-20s %-8s\n", "CODE", "TITRE", "AUTEUR", "ANNEE");
                printf("--------------------------------------------------------------------\n");
            }
            printf("%-10d %-25s %-20s %-8d\n", tmp->info.code, tmp->info.titre, tmp->info.auteur, tmp->info.annee);
            trouve = 1;
        }
        tmp = tmp->suivant;
    }
    if (!trouve)
        printf("Aucun livre n'est disponible actuellement.\n");
}

// 8- Trier les livres par annee
ElementLivre* trie(ElementLivre *L){
  int echange;
  ElementLivre *premier;
  ElementLivre *deusieme=NULL;
  do{
    echange=0; // la biblio reste trier jusqu'a elle detecte un echange
    premier=L;
    while(premier->suivant!=deusieme){
        if(premier->info.annee>premier->suivant->info.annee){
            Livre tmp=premier->info;
            premier->info=premier->suivant->info;
            premier->suivant->info=tmp;
            echange=1;
        }
        premier=premier->suivant;
    }
    deusieme=premier;
  }while(echange);
  printf("Voici les livres tries par année : \n");
  return L;

}

// Initialiser une File
File* initialiserFile(){
  File *file=malloc(sizeof(File));
  file->debut=NULL;
  file->fin=NULL;
  return file;
}

// 9- Ajouter une demande d'emprunte
void ajouterDemande(File *file){
   FilesNoeud *nouv=malloc(sizeof(FilesNoeud));

   printf("Nom : ");
   scanf(" %[^\n]", nouv->demande.nomlecteur);
   printf("Prenom : ");
   scanf(" %[^\n]", nouv->demande.prenomlecteur);
   printf("Code livre : ");
   scanf("%d", &nouv->demande.livreID);

   nouv->suivant=NULL;

   if(file->fin==NULL){
    file->debut=nouv;
    file->fin=nouv;
   }
   else{
    file->fin->suivant=nouv;
    file->fin=nouv;
   }
   printf("Votre demande a été ajouter avec succes.");
}

// 10- Afficher les demandes d'emprunte
void afficherEmprunt(File *file){
   if(file->fin==NULL){
    printf("Aucin demande .");
    return;
   }
   int i=1;
   for(FilesNoeud *tmp=file->debut;tmp!=NULL;tmp=tmp->suivant){
        printf("Demande %d :\n", i++);
        printf("  Nom    : %s\n", tmp->demande.nomlecteur);
        printf("  Prenom : %s\n", tmp->demande.prenomlecteur);
        printf("  Code   : %d\n", tmp->demande.livreID);
        printf("-------------------\n");
   }
}

// 11- Traiter une demande d'emprunte
ElementLivre* traiterDemande(ElementLivre *L, File *file) {
    // 1. File vide ?
    if (file->debut == NULL) {
        printf("Aucune demande.\n");
        return L;
    }

    // 2. Prendre la première demande
    FilesNoeud *tmp = file->debut;
    Demande demande = tmp->demande;
    file->debut = file->debut->suivant;
    if (file->debut == NULL)
        file->fin = NULL;
    free(tmp);

    // 3. Chercher le livre
    ElementLivre *pt = L;
    while (pt != NULL) {
        if (pt->info.code == demande.livreID) {
            if (!pt->info.disponible) {
                printf("Livre non disponible.\n");
                return L;
            }
            pt->info.disponible = 0;
            printf("Livre '%s' emprunte par %s %s.\n",pt->info.titre,demande.prenomlecteur,demande.nomlecteur);
            return L;
        }
        pt = pt->suivant;
    }
    printf("Livre introuvable.\n");
    return L;
}

// Afficher le Menu
void afficherMenu() {
    printf("\n    =====MENU PRINCIPAL======       \n");
    printf("1.  Ajouter un nouveau livre\n");
    printf("2.  Afficher tous les livres\n");
    printf("3.  Rechercher un livre par son code\n");
    printf("4.  Supprimer un livre\n");
    printf("5.  Restaurer le dernier livre supprimé\n");
    printf("6.  Modifier les informations d'un livre\n");
    printf("7.  Afficher les livres disponibles\n");
    printf("8.  Trier les livres par annee\n");
    printf("9.  Ajouter une demande d'emprunte\n");
    printf("10. Afficher les demandes d'emprunte\n");
    printf("11. Traiter une demande d'emprunte\n");
    printf("12. Quitter\n");
    printf("Votre choix : ");
}
// MAIN
int main() {
    int code;
    ElementLivre *bibliotheque = NULL;
    PilesNoeud *pile = NULL;
    File *fileEmprunt = initialiserFile();
    int choix;

    while (1) {
        afficherMenu();
        scanf("%d", &choix);

        switch (choix) {
            case 1: bibliotheque = ajouterLivre(bibliotheque); break;
            case 2: afficherLivre(bibliotheque); break;
            case 3: printf("Entrez le code à rechercher : ");
                scanf("%d", &code);
                ElementLivre *trouve = chercherLivre(bibliotheque, code);
                if (trouve != NULL) {
                    printf("Livre Trouvé : %s par %s (%d) - %s\n",
                           trouve->info.titre, trouve->info.auteur, trouve->info.annee,
                           trouve->info.disponible ? "Disponible" : "Emprunté");
                } else {
                    printf("Aucun livre ne possède ce code.\n");
                } break;
            case 4: bibliotheque = supprimerlivre(bibliotheque, &pile); break;
            case 5: bibliotheque = resauterLivre(bibliotheque, &pile); break;
            case 6: modifierLivre(bibliotheque); break;
            case 7: afficherLivreDisponible(bibliotheque); break;
            case 8: bibliotheque = trie(bibliotheque);afficherLivre(bibliotheque); break;
            case 9: ajouterDemande(fileEmprunt); break;
            case 10: afficherEmprunt(fileEmprunt); break;
            case 11: bibliotheque = traiterDemande(bibliotheque, fileEmprunt); break;
            case 12: printf("Programme terminé !\n"); return 0;
            default: printf("Choix invalide Veuillez choisir un autre choix :\n");
    }
    }
    return 0;
}
