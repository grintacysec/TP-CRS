#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char ip[17];
    int port;
    float sec;
    int etat;
}Connexion;

typedef struct {
    Connexion serveur;
    struct Noeud * next;
}Noeud;

void ajouterConnexion(Noeud **tete){
     Noeud *nouveau = malloc(sizeof(Noeud));

    if(nouveau == NULL){
        printf("Erreur d'allocation memoire.\n");
        return;
    }

            printf("Entrez l'identifiant : ");
    if (scanf("%d", &nouveau->serveur.id) != 1) {
        free(nouveau);
        return;
    }

    printf("Entrez l'adresse IP : ");
    if (scanf("%16s", nouveau->serveur.ip) != 1) {
        free(nouveau);
        return;
    }

    do {
        printf("Entrez le port (1 a 65535) : ");
        if (scanf("%d", &nouveau->serveur.port) != 1) {
            free(nouveau);
            return;
        }
    } while (nouveau->serveur.port < 1 ||
             nouveau->serveur.port > 65535);

    do {
        printf("Entrez la duree de connexion (s) : ");
        if (scanf("%f", &nouveau->serveur.sec) != 1) {
            free(nouveau);
            return;
        }
    } while (nouveau->serveur.sec < 0);

    do {
        printf("Entrez l'etat (1 = ACTIVE, 0 = FERMEE) : ");
        if (scanf("%d", &nouveau->serveur.etat) != 1) {
            free(nouveau);
            return;
        }
    } while (nouveau->serveur.etat != 0 &&
             nouveau->serveur.etat != 1);

        nouveau->next=*tete;
        *tete=nouveau;

        

}

void ajouterFin(Noeud **tete){
    Noeud *nouveau = malloc(sizeof(Noeud));

    if(nouveau == NULL){
        printf("Erreur d'allocation memoire.\n");
        return;
    }

            printf("Entrez l'identifiant : ");
    if (scanf("%d", &nouveau->serveur.id) != 1) {
        free(nouveau);
        return;
    }

    printf("Entrez l'adresse IP : ");
    if (scanf("%16s", nouveau->serveur.ip) != 1) {
        free(nouveau);
        return;
    }

    do {
        printf("Entrez le port (1 a 65535) : ");
        if (scanf("%d", &nouveau->serveur.port) != 1) {
            free(nouveau);
            return;
        }
    } while (nouveau->serveur.port < 1 ||
             nouveau->serveur.port > 65535);

    do {
        printf("Entrez la duree de connexion (s) : ");
        if (scanf("%f", &nouveau->serveur.sec) != 1) {
            free(nouveau);
            return;
        }
    } while (nouveau->serveur.sec < 0);

    do {
        printf("Entrez l'etat (1 = ACTIVE, 0 = FERMEE) : ");
        if (scanf("%d", &nouveau->serveur.etat) != 1) {
            free(nouveau);
            return;
        }
    } while (nouveau->serveur.etat != 0 &&
             nouveau->serveur.etat != 1);

    
    nouveau->next = NULL;
    if (*tete==NULL) {
        *tete=nouveau;
      return;
    }

    Noeud *temp = *tete;

    while(temp->next != NULL){
        temp=temp->next;
    }
    temp->next=nouveau;
    

}

void afficherConnexions(Noeud *tete){

    if(tete == NULL){
        printf("Liste vide.\n");
        return;
    }

    Noeud *temp = tete;

    while(temp != NULL){

        printf("ID : %d\n", temp->serveur.id);
        printf("Adresse IP : %s\n", temp->serveur.ip);
        printf("Port : %d\n", temp->serveur.port);
        printf("Duree : %.2f s\n", temp->serveur.sec);
        printf("Etat : %s\n", temp->serveur.etat == 1 ? "ACTIVE" : "FERMEE");
        printf("--------------------------\n");

        temp = temp->next;
    }
}

Noeud *rechercherConnexion(Noeud *tete, int id){
    Noeud *temp=tete;

    while(temp!=NULL){
        if(temp->serveur.id == id){
            return temp;
        }
        temp=temp->next;
    }
    return NULL;
}

int fermerConnexion(Noeud *tete, int id){
    Noeud* resultat=rechercherConnexion(tete,id);
    if(resultat==NULL ){
        return -1;
    } 
    if(resultat->serveur.etat==0){
        return 0;
    }
    resultat->serveur.etat=0;
    return  1;
}


int main(void){

    Noeud *tete = NULL;

    ajouterFin(&tete);
    ajouterFin(&tete);
    ajouterConnexion(&tete);

    afficherConnexions(tete);

    Noeud *temp = tete;
    Noeud *suivant;

    while(temp != NULL){

        suivant = temp->next;
        free(temp);
        temp = suivant;
    }

    tete = NULL;

    int idRecherche;

    printf("Entrez l'identifiant recherche : ");

    if(scanf("%d", &idRecherche) == 1){

    Noeud *resultat = rechercherConnexion(tete, idRecherche);

    if(resultat != NULL){
        printf("Connexion trouvee.\n");
        printf("ID : %d\n", resultat->serveur.id);
        printf("IP : %s\n", resultat->serveur.ip);
        printf("Port : %d\n", resultat->serveur.port);
        printf("Duree : %.2f s\n", resultat->serveur.sec);
        printf("Etat : %s\n",
               resultat->serveur.etat == 1 ? "ACTIVE" : "FERMEE");
    }else{
        printf("Connexion introuvable.\n");
    }
}

    return 0;
}
