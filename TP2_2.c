#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int id;
    char nom[31];
    char ip[16];
    float ms;
    int etat;
}Equipement;

void afficherEquipement(Equipement *parc, int nbEquipement){
    for (int i=0;i<nbEquipement;i++){
        printf(" id : %d\n nom : %s\n adresseIP : %s\n ms : %.2f\n etat : %s\n",parc[i].id,parc[i].nom,parc[i].ip,parc[i].ms,parc[i].etat==1 ? "Disponible" : "Pas dispo");
    }
}

float tempsMoyen(Equipement *parc, int nbEquipement){
    float somme=0;
    int compteur=0;

    for (int i=0;i<nbEquipement;i++){
        if(parc[i].etat==1){
            somme+=parc[i].ms;
            compteur++;
        }
    }
    if(compteur){
        return somme/compteur;
    }else{
        return -1;
    }
}

void compterEtat(Equipement *parc, int nbEquipement){
    int compteur=0;

    for (int i=0;i<nbEquipement;i++){
        if(parc[i].etat){
            compteur++;
        }
    }
    printf("nbEquipement dispo : %d\n nbEquipement indispo %d\n",compteur,nbEquipement-compteur);
}

int rechercherMax(Equipement *parc, int nbEquipement){
    float max = -1;
    int indiceMax = -1;

    for (int i=0;i<nbEquipement;i++){
        if(parc[i].ms>max && parc[i].etat==1){
            max=parc[i].ms;
            indiceMax=i;
        }
    }
    return indiceMax;
}

void afficherLents(Equipement *parc, int nbEquipement){
    int compteur = 0;

    printf("\nEquipements ayant un temps de reponse superieur a 100 ms :\n");

    for (int i = 0; i < nbEquipement; i++){
        if(parc[i].ms > 100 && parc[i].etat == 1){
            printf("Nom : %s\nAdresse IP : %s\nTemps : %.2f ms\n\n",
                   parc[i].nom, parc[i].ip, parc[i].ms);

            compteur++;
        }
    }

    if(compteur == 0){
        printf("Aucun equipement disponible ne depasse 100 ms.\n");
    }
}

int modifierEtat(Equipement *parc, int nbEquipement,
                 int idRecherche, int nouvelEtat){
                    for (int i=0; i<nbEquipement;i++){
                        if(parc[i].id==idRecherche){
                            parc[i].etat=nouvelEtat;
                            return 1;
                        }
                    }
                    return 0;
                
    }

int main(void){
    int n;

    printf("Combien d'equipements souhaitez-vous superviser ?\n"); 
    scanf("%d",&n);

    Equipement *parc = malloc( n*sizeof(Equipement) );
    if(parc==NULL){
        printf("Erreur d'alloc mem\n");
        return 1;
    }
    
    for (int i=0;i<n;i++){
        printf("Equipement %d\n",i+1);
        printf("Identifiant : ");
        scanf("%d",&parc[i].id);

         printf("Nom : ");
         scanf("%30s",parc[i].nom);

         printf("Adresse IP :");
         scanf("%15s",parc[i].ip);

       /* printf("tps de reponse (ms) :");
        scanf("%f",&parc[i].ms);
        if(parc[i].ms<0){
            printf("temps de reponse invalide.\n");
        }*/

        //printf("Etat (1 = disponible, 0 = indisponible) : ");
       
        do{
            printf("tps de reponse (ms) :");
            scanf("%f",&parc[i].ms);

            if(parc[i].ms<0){
                printf("temps de reponse invalide.\n");
            }

       }while(parc[i].ms<0);
            
        do{
            printf("Etat (1 = disponible, 0 = indisponible) : ");
            scanf("%d",&parc[i].etat);

            if(parc[i].etat!=0 && parc[i].etat!=1){
                printf("etat invalide.\n");
            }

        }while(parc[i].etat!=0 && parc[i].etat!=1);

    }

    afficherEquipement(parc,n);

    float moyenne=tempsMoyen(parc,n);
    if(moyenne==-1){
        printf("Aucun equipement disponible \n");
    }else{
        printf("temps moyens en ms :%.2f\n",moyenne);
    }

    int max=rechercherMax(parc,n);
    if(max>=0){
        printf("Equipement ayant le temps de reponse maximal : \n");
        printf("nom : %s \n Adresse Ip : %s\n Tps reponse : %.2f\n",parc[max].nom,parc[max].ip,parc[max].ms);
    }else{
        printf("aucun max");
    }

    afficherLents(parc, n);

    int idRecherche;
    int nouvelEtat;
    printf("Entrez l'identifiant de l'equipement :\n");
        scanf("%d",&idRecherche);
    do{
        printf("Entrez le nouvel etat (0 ou 1) : \n");
        scanf("%d",&nouvelEtat);
    }while(nouvelEtat!=0 && nouvelEtat!=1);

    int resultat = modifierEtat(parc,n,idRecherche,nouvelEtat);
    if(resultat==1){
    printf("Modification reussie.\n");
}else{
    printf("Equipement introuvable.\n");
}
afficherEquipement(parc,n);
free(parc);

    return 0;
}