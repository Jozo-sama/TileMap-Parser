#ifndef TILELAYER_H
#define TILELAYER_H
#include <vector>
#include <string>
#include <iostream>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>


    struct Tileset{//notre structure de type tileset
        std::string name;//le nom du tileset
        std::string tilesetImageName;//le nom de l'image et le chemin pour y accéder
        int firstGid;//le premier id du tileset
        int tilewidth;//la largeur d'une tileset
        int tileheight;//la hauteur d'un tileset
        int tilecount;//le nombre d'ID cet tileset
        int columns;//le nombre de colonnes
        int width;//la largeur de l'image
        int height;//la hauteur de l'image
        SDL_Texture* texture = nullptr;
    };
    typedef struct Tileset Tileset;

    class TileLayer{//cette classe est un type dérivé de class Layer

        public:
            TileLayer(std::string layerName, int ID, int width, int height, std::vector<std::vector<int>> data);
            void update();
            void render(SDL_Renderer *renderer);
            static std::vector<Tileset> tilesets;//un vecteur de tilesets partagés par tous les calques
            static int tilewidth, tileheight;//on va stocker les dimensions d'une tuile
            static SDL_Rect screenSize;//un rect qui permettra de delimiter la taille de la fenetre
            static void loadScreenSize(SDL_Rect rect);
            static void loadTilesets(std::vector<Tileset> tiles);//une fonction a appeléé une seule fois
            static bool loadTexture(SDL_Renderer *renderer);//charger les textures
            static void destroyTexture();
            static void loadTileDimension(int x, int y);//charger les dimensions d'une tuile
            static std::vector <SDL_Texture*> textures;
            void scrolling(int x, int y);
            ~TileLayer();

        private:
            std::string layerName;//le nom du layer
            int ID;//l'identifiant du layer
            int height;//le nombre de colonnes
            int width;//le nombres de lignes
            std::vector<std::vector<int>> data;//notre vecteur de nombres entiers
            SDL_Rect srcRect, dstRect;

            int xOffset = 0, yOffset = 0;
            
    };
#endif