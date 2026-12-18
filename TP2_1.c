#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int octet1,octet2,octet3,octet4;
    char nom[31];
    char equipement[11];
}AdresseIP;

void afficherParc(AdresseIP parc[], int taille){
    for (int i=0;i<taille;i++){
    printf("%d.%d.%d.%d\n",parc[i].octet1,parc[i].octet2,parc[i].octet3,parc[i].octet4);
    }
}

int verifierIP(AdresseIP ip) {
    if ( ip.octet1>=0 && ip.octet1<=255 &&
        ip.octet2 >= 0 && ip.octet2 <= 255 &&
        ip.octet3 >= 0 && ip.octet3 <= 255 &&
        ip.octet4 >= 0 && ip.octet4 <= 255) {
        return 1;
    }

    return 0;
}

int rechercherIP(AdresseIP parc[], int taille, AdresseIP cible){
    for (int i=0;i<taille;i++){
        if(parc[i].octet1==cible.octet1 &&
            parc[i].octet2==cible.octet2 &&
            parc[i].octet3==cible.octet3 &&
            parc[i].octet4==cible.octet4){
                //printf("trouvé, son nom est %s",parc[i].nom);
                return i;
            }
    }
    return -1;

}

int compterType(AdresseIP parc[], int taille, const char type[]) {
    int compteur = 0;

    for (int i = 0; i < taille; i++) {

        if (strcmp(parc[i].equipement,type)==0){
            compteur++;
        }
    }

    return compteur;
}

void detecterDoublons(AdresseIP parc[], int taille) {
    int compteur=0;
    for (int i = 0; i < taille; i++) {

        for (int j = i+1; j < taille; j++) {
            if(parc[i].octet1==parc[j].octet1 &&
                parc[i].octet2 == parc[j].octet2 &&
                parc[i].octet3 == parc[j].octet3 &&
                parc[i].octet4 == parc[j].octet4) {

                printf("Doublon entre %s et %s\n",parc[i].nom, parc[j].nom);
                compteur++;
        }
    }
}
if (compteur == 0) {
        printf("Aucun doublon detecte\n");
    }
}

void afficherReseau(AdresseIP parc[], int taille) {

    for (int i = 0; i < taille; i++) {

        if (verifierIP(parc[i]) && parc[i].octet1==192 && 
           parc[i].octet2==168 && 
            parc[i].octet3==1) {

            printf("%s : %d.%d.%d.%d\n",
                   parc[i].nom,
                   parc[i].octet1,
                   parc[i].octet2,
                   parc[i].octet3,
                   parc[i].octet4);
        }
    }
}

int main(void){

AdresseIP parc[6]={
    {192,168,1,10,"PC-01","PC"},
    {192,168,1,11,"PC-02","PC"},
    {192,168,1,20,"SRV-WEB","SERVEUR"},
    {192,168,1,21,"SRV-DNS","SERVEUR"},
    {192,168,1,1,"ROUTEUR-01","ROUTEUR"},
    {192,168,1,30,"IMP-01","IMPRIMANTE"}
};

//printf("%d.%d.%d.%d\n",parc[0].octet1,parc[0].octet2,parc[0].octet3,parc[0].octet4);

/*for (int i=0;i<6;i++){
    printf("%d.%d.%d.%d\n",parc[i].octet1,parc[i].octet2,parc[i].octet3,parc[i].octet4);

}*/

/*printf("\nVerification des adresses IP :\n");

for (int i = 0; i < 6; i++) {
    if (verifierIP(parc[i])) {
        printf("%s : Adresse IP valide\n", parc[i].nom);
    } else {
        printf("%s : Adresse IP invalide\n", parc[i].nom);
    }
}
afficherParc(parc,6);*/

/*AdresseIP cible = {192, 168, 1, 20, "", ""};
int resultat = rechercherIP(parc, 6, cible);
if(resultat!=-1){
    printf("trouvé, son nom est %s\n",parc[resultat].nom);
}else{
    printf("pas trouvé\n");
}
*/

/*printf("\nNombre d'equipements par type :\n");
printf("PC : %d\n", compterType(parc, 6, "PC"));
printf("SERVEUR : %d\n", compterType(parc, 6, "SERVEUR"));
printf("ROUTEUR : %d\n", compterType(parc, 6, "ROUTEUR"));
printf("IMPRIMANTE : %d\n", compterType(parc, 6, "IMPRIMANTE"));
printf("PC : %d\n", compterType(parc, 6, "PC"));*/

/*printf("\nDetection des doublons :\n");
detecterDoublons(parc, 6);*/

/*printf("\nEquipements du reseau 192.168.1.0/24 :\n");
afficherReseau(parc, 6);*/


return 0;

}