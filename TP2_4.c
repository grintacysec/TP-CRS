/*
    J'ai essayé de faire tout le TP, mais je l'ai trouvé vraiment long.
    J'ai aussi eu quelques empêchements familiaux et je n'ai pas pu tout finir.
    Pour les questions 39 et 42, j'ai laissé en commentaire ce que je peux
    reprendre des exercices précédents et ce qu'il me reste à travailler.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Q32
typedef struct{
    int id;
    char ip[17];
    char heure[11];
    int port;
    char etat[8];
}LogConnexion;

void afficherJournal(LogConnexion journal){
    printf("ID : %d\n", journal.id);
    printf("Adresse IP : %s\n", journal.ip);
    printf("Heure : %s\n", journal.heure);
    printf("Port : %d\n", journal.port);
    printf("Etat : %s\n", journal.etat);
    printf("--------------------------\n");
}

// Q36
void afficherJournaux(LogConnexion *journaux, int n){
    for(int i = 0; i < n; i++){
        afficherJournal(journaux[i]);
    }
}

// Q37
void compterConnexions(LogConnexion *journaux, int n){
    int reussies = 0;
    int echecs = 0;

    for(int i = 0; i < n; i++){
        if(strcmp(journaux[i].etat, "SUCCESS") == 0){
            reussies++;
        }else{
            echecs++;
        }
    }

    printf("Connexions reussies : %d\n", reussies);
    printf("Connexions echouees : %d\n", echecs);
}

// Q38
void rechercherIP(LogConnexion *journaux, int n, const char ip[]){
    int trouve = 0;

    for(int i = 0; i < n; i++){
        if(strcmp(journaux[i].ip, ip) == 0){
            afficherJournal(journaux[i]);
            trouve = 1;
        }
    }

    if(trouve == 0){
        printf("Aucun evenement pour cette adresse IP.\n");
    }
}

/*
    Q39
    Je peux reprendre strcmp de la question 38 pour comparer deux IP
    et le compteur de la question 37 pour compter les échecs.
    Dans l'exercice 2, je cherchais le plus grand temps de réponse.
    Ici, une même IP peut revenir sur plusieurs lignes.
    Il me reste à voir comment regrouper les échecs par IP et afficher
    toutes les IP à égalité sans afficher deux fois la même.
*/

// Q40
void afficherSSH(LogConnexion *journaux, int n){
    int compteur = 0;

    for(int i = 0; i < n; i++){
        if(journaux[i].port == 22){
            afficherJournal(journaux[i]);
            compteur++;
        }
    }

    printf("Nombre d'evenements sur le port 22 : %d\n", compteur);
}

// Q41
float pourcentageEchecs(LogConnexion *journaux, int n){
    int echecs = 0;

    if(n == 0){
        return 0;
    }

    for(int i = 0; i < n; i++){
        if(strcmp(journaux[i].etat, "FAILED") == 0){
            echecs++;
        }
    }

    return 100.0f * echecs / n;
}

/*
    Q42
    Je peux reprendre les deux boucles de l'exercice 1 pour comparer
    les identifiants. Il me reste à travailler le tri par ordre croissant.
    Si je déplace un identifiant, il faut aussi déplacer l'IP, l'heure,
    le port et l'état pour garder les informations du même journal ensemble.
*/

int main(void){
    int n;

    // Q33 et Q34 : il faut connaître la taille avant le malloc.
    do{
        printf("Combien de journaux souhaitez-vous enregistrer ? ");
        if(scanf("%d", &n) != 1){
            printf("Saisie invalide.\n");
            return 1;
        }
    }while(n <= 0);

    LogConnexion *journaux = malloc(n * sizeof(LogConnexion));
    if(journaux == NULL){
        printf("Erreur d'allocation memoire.\n");
        return 1;
    }

    // Q35
    for(int i = 0; i < n; i++){
        printf("\nJournal %d\n", i + 1);

        printf("Identifiant : ");
        if(scanf("%d", &journaux[i].id) != 1){
            printf("Identifiant invalide.\n");
            free(journaux);
            return 1;
        }

        printf("Adresse IP : ");
        if(scanf("%16s", journaux[i].ip) != 1){
            free(journaux);
            return 1;
        }

        printf("Heure de connexion (exemple 08:15) : ");
        if(scanf("%10s", journaux[i].heure) != 1){
            free(journaux);
            return 1;
        }

        do{
            printf("Port (1 a 65535) : ");
            if(scanf("%d", &journaux[i].port) != 1){
                printf("Port invalide.\n");
                free(journaux);
                return 1;
            }
        }while(journaux[i].port < 1 || journaux[i].port > 65535);

        do{
            printf("Etat (SUCCESS ou FAILED) : ");
            if(scanf("%7s", journaux[i].etat) != 1){
                free(journaux);
                return 1;
            }
        }while(strcmp(journaux[i].etat, "SUCCESS") != 0 &&
               strcmp(journaux[i].etat, "FAILED") != 0);
    }

    printf("\nListe des journaux\n");
    afficherJournaux(journaux, n);
    compterConnexions(journaux, n);

    char ipRecherche[17];
    printf("\nEntrez l'adresse IP recherchee : ");
    if(scanf("%16s", ipRecherche) == 1){
        rechercherIP(journaux, n, ipRecherche);
    }

    printf("\nEvenements sur le port 22 (SSH)\n");
    afficherSSH(journaux, n);

    float pourcentage = pourcentageEchecs(journaux, n);
    printf("Pourcentage d'echecs : %.2f %%\n", pourcentage);

    // Q43
    free(journaux);
    return 0;
}
