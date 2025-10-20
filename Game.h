#ifndef GAME_H
#define GAME_H
#define WIDTH 640
#define HEIGHT 640
#include "LevelParser.h"
#include <unordered_map>

class Game{

    public:
        Game();//le constructeur de la classe Game
        void render();//la méthode chargé du rendu
        void update();//la mise à jour des objects et des éléments du jeu
        void handleEvents();//la gestion des évènements
        ~Game();//le deconstructeur de la classe
        void ManageCollisionsWithTileObejects(SDL_Rect rect, std::vector<ObjectLayer> objects);//gère les collisions entre un rect et les objects d'une tilemap
    private:
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        int  actuelTimer = 0, afterGraphicTimer = 0, fps = 33;
        bool running = true;
        SDL_Surface *icon = nullptr;
        SDL_Event event;
        std::unordered_map <int, bool> pressed;//sera utilisé pour la fluidité du mouvement, je peux t'assurer que ça marche

        //partie tilemap
        Level* level1;
        LevelParser parser;
        SDL_Rect playerRect = { 45, 45, 45, 45};
};
#endif
