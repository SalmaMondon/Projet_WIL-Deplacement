#include <stdio.h>
#include <math.h>

void ajusteAngle( float angle_cible){
    // Fixe l'angle du drone à angle_cible

    float angle_actuelle = trouverAngle(); //Fonction qui permet de connaitre l'angle du drone
    if (angle_actuelle != angle_cible) {
        tournerDrone(angle_cible - angle_actuelle) //Fonction qui permet de faire tourner le drone en fonction de l'erreur relative ( à définir)
    } 
}

//Structure pour renvoyer distance_x et distance_y
typedef struct {
    float x;
    float y;
} DeuxFloats;

DeuxFloats calculDistanceLigneColonne(int surface, float ratio, int nb_x, int nb_y ){
    //Fonction calculant les distances.
    // nb_x/y : nb de lignes et de colones
    // distance_x/y : écart entre les photos par ligne et par colone
    // Si surface carré, mettre ratio à 1
    DeuxFloats res;
    float largeur = sqrtf(surface/ratio);
    float longueur = surface/largeur;
    float distance_x = largeur/(nb_x-1);
    float distance_y = largeur/(nb_y-1);
    res.x = distance_x;
    res.y = distance_y;
    return res;
}

void deplacementAuto(int nb_images, float angle_cible, int surface, float ratio, int nb_x, int nb_y) {
    //Fonction gérant le déplacement automatique
    DeuxFloats distance = calculDistanceLigneColonne(surface, ratio, nb_x, nb_y);
    for (int l = 0; l < nb_x; l++) {
        for (int c = 0; c < nb_y; c++) {
            
            // 1. Positionnement précis (X, Y)
            allerA(c * distance.x, l * distance.y)//Fonction de déplacement (à définir);

            // 2. On s'assure que l'angle est TOUJOURS le bon avant la photo
            ajusterAngle(float angle_cible);
            
            // 3. Prise de vue (toutes orientées pareil)
            prendrePhoto(); //Fonction pour prendre la photo (à définir) 
            
            // On peut ajouter un petit délai pour la stabilisation
            vTaskDelay(pdMS_TO_TICKS(500)); 
        }
        // Fin de ligne : Le drone se déplace vers la ligne suivante 
        // sans faire demi-tour sur lui-même.
    }
}

void allerA(float x, float y){
    //Fonction permettant au drone de se déplacer à des coordonnées données
    //TODO
}

void prendrePhoto() {
    //Fonction permettant de prendre la photo
    //TODO
}

void tournerDrone(float angle) {
    //Fonction permettant de tourner le drone (à droite ou à gauche en fonction
    //du signe) de [angle]°
    //TODO
}