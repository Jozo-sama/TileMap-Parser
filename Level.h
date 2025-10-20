#ifndef LEVEL_H
#define LEVEL_H
#include "TileLayer.h"
#include "ObjectLayer.h"

class Level{

    public:
        Level(std::vector<TileLayer> layers, std::vector<ObjectLayer> objects);//le constructeur
        ~Level();//le deconstructeur
        void render(SDL_Renderer *renderer);// pour afficher le niveau
        void update();//pour la mise à jour
        bool loadTexture(SDL_Renderer *renderer);
        void scrolling(int x, int y);
        std::vector<ObjectLayer> getObjects();//retourne le vecteur d'objects pour faciliter la gestion des collisons plus tard

    private:
        std::vector<TileLayer> layers;//vecteur de calques
        std::vector<ObjectLayer> objects;//vecteur d'objets
};
#endif