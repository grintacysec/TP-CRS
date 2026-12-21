#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char ip[17];
    int port;
    float sec;
    int etat;  // 1 pour active, 0 pour fermée
}Connexion;

typedef struct Noeud {
    Connexion serveur;
    struct Noeud *next;
}Noeud;

void ajouterConnexion(Noeud **tete){
    Noeud *nouveau = malloc(sizeof(Noeud));

    if(nouveau == NULL){
        printf("Erreur d'allocation memoire.\n");
        return;
    }

    printf("Entrez l'identifiant : ");
    if(scanf("%d", &nouveau->serveur.id) != 1){
        free(nouveau);
        return;
    }

    printf("Entrez l'adresse IP : ");
    if(scanf("%16s", nouveau->serveur.ip) != 1){
        free(nouveau);
        return;
    }

    do{
        printf("Entrez le port (1 a 65535) : ");
        if(scanf("%d", &nouveau->serveur.port) != 1){
            free(nouveau);
            return;
        }
    }while(nouveau->serveur.port < 1 || nouveau->serveur.port > 65535);

    do{
        printf("Entrez la duree de connexion (s) : ");
        if(scanf("%f", &nouveau->serveur.sec) != 1){
            free(nouveau);
            return;
        }
    }while(nouveau->serveur.sec < 0);

    do{
        printf("Entrez l'etat (1 = ACTIVE, 0 = FERMEE) : ");
        if(scanf("%d", &nouveau->serveur.etat) != 1){
            free(nouveau);
            return;
        }
    }while(nouveau->serveur.etat != 0 && nouveau->serveur.etat != 1);

    nouveau->next = *tete;
    *tete = nouveau;
}

void ajouterFin(Noeud **tete){
    Noeud *nouveau = malloc(sizeof(Noeud));

    if(nouveau == NULL){
        printf("Erreur d'allocation memoire.\n");
        return;
    }

    printf("Entrez l'identifiant : ");
    if(scanf("%d", &nouveau->serveur.id) != 1){
        free(nouveau);
        return;
    }

    printf("Entrez l'adresse IP : ");
    if(scanf("%16s", nouveau->serveur.ip) != 1){
        free(nouveau);
        return;
    }

    do{
        printf("Entrez le port (1 a 65535) : ");
        if(scanf("%d", &nouveau->serveur.port) != 1){
            free(nouveau);
            return;
        }
    }while(nouveau->serveur.port < 1 || nouveau->serveur.port > 65535);

    do{
        printf("Entrez la duree de connexion (s) : ");
        if(scanf("%f", &nouveau->serveur.sec) != 1){
            free(nouveau);
            return;
        }
    }while(nouveau->serveur.sec < 0);

    do{
        printf("Entrez l'etat (1 = ACTIVE, 0 = FERMEE) : ");
        if(scanf("%d", &nouveau->serveur.etat) != 1){
            free(nouveau);
            return;
        }
    }while(nouveau->serveur.etat != 0 && nouveau->serveur.etat != 1);

    nouveau->next = NULL;

    if(*tete == NULL){
        *tete = nouveau;
        return;
    }

    Noeud *temp = *tete;
    while(temp->next != NULL){
        temp = temp->next;
    }
    temp->next = nouveau;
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
    Noeud *temp = tete;

    while(temp != NULL){
        if(temp->serveur.id == id){
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

int fermerConnexion(Noeud *tete, int id){
    Noeud *resultat = rechercherConnexion(tete, id);

    if(resultat == NULL){
        return -1;
    }
    if(resultat->serveur.etat == 0){
        return 0;
    }
    resultat->serveur.etat = 0;
    return 1;
}

// Q28
void supprimerConnexion(Noeud **tete, int id){
    Noeud *courant = *tete;
    Noeud *precedent = NULL;

    if(courant == NULL){
        printf("Liste vide.\n");
        return;
    }

    while(courant != NULL && courant->serveur.id != id){
        precedent = courant;
        courant = courant->next;
    }

    if(courant == NULL){
        printf("Connexion introuvable.\n");
        return;
    }

    if(precedent == NULL){
        // Le premier maillon change.
        *tete = courant->next;
    }else{
        precedent->next = courant->next;
    }

    free(courant);
    printf("Connexion %d supprimee.\n", id);
}

// Q29
void compterConnexions(Noeud *tete){
    Noeud *temp = tete;
    int total = 0;
    int actives = 0;
    int fermees = 0;

    while(temp != NULL){
        total++;
        if(temp->serveur.etat == 1){
            actives++;
        }else{
            fermees++;
        }
        temp = temp->next;
    }

    printf("Nombre total de connexions : %d\n", total);
    printf("Connexions actives : %d\n", actives);
    printf("Connexions fermees : %d\n", fermees);
}

// Q30
void afficherParIP(Noeud *tete, const char ip[]){
    Noeud *temp = tete;
    int trouve = 0;

    while(temp != NULL){
        if(strcmp(temp->serveur.ip, ip) == 0){
            printf("ID : %d\n", temp->serveur.id);
            printf("Adresse IP : %s\n", temp->serveur.ip);
            printf("Port : %d\n", temp->serveur.port);
            printf("Duree : %.2f s\n", temp->serveur.sec);
            printf("Etat : %s\n", temp->serveur.etat == 1 ? "ACTIVE" : "FERMEE");
            printf("--------------------------\n");
            trouve = 1;
        }
        temp = temp->next;
    }

    if(trouve == 0){
        printf("Aucune connexion pour cette adresse IP.\n");
    }
}

int main(void){
    Noeud *tete = NULL;

    printf("Premiere connexion\n");
    ajouterFin(&tete);
    printf("\nDeuxieme connexion\n");
    ajouterFin(&tete);
    printf("\nTroisieme connexion (ajout en tete)\n");
    ajouterConnexion(&tete);

    printf("\nListe des connexions\n");
    afficherConnexions(tete);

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
            printf("Etat : %s\n", resultat->serveur.etat == 1 ? "ACTIVE" : "FERMEE");
        }else{
            printf("Connexion introuvable.\n");
        }
    }

    int idFermer;
    printf("\nEntrez l'identifiant de la connexion a fermer : ");
    if(scanf("%d", &idFermer) == 1){
        int fermeture = fermerConnexion(tete, idFermer);

        if(fermeture == 1){
            printf("Connexion fermee.\n");
        }else if(fermeture == 0){
            printf("Connexion deja fermee.\n");
        }else{
            printf("Connexion introuvable.\n");
        }
    }

    compterConnexions(tete);

    char ipRecherche[17];
    printf("\nEntrez l'adresse IP recherchee : ");
    if(scanf("%16s", ipRecherche) == 1){
        afficherParIP(tete, ipRecherche);
    }

    int idSupprimer;
    printf("\nEntrez l'identifiant de la connexion a supprimer : ");
    if(scanf("%d", &idSupprimer) == 1){
        supprimerConnexion(&tete, idSupprimer);
    }

    printf("\nListe apres suppression\n");
    afficherConnexions(tete);
    compterConnexions(tete);

    // Q31 : on a fini les tests, on peut libérer la liste.
    Noeud *temp = tete;
    Noeud *suivant;

    while(temp != NULL){
        suivant = temp->next;
        free(temp);
        temp = suivant;
    }
    tete = NULL;

    return 0;
}
