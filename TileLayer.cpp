#include "TileLayer.h"

std::vector<Tileset> TileLayer:: tilesets;
std::vector<SDL_Texture*> TileLayer::textures;
int TileLayer:: tilewidth;
int TileLayer::tileheight;
SDL_Rect TileLayer::screenSize;

void TileLayer::loadScreenSize(SDL_Rect rect){//on charge les dimensions de la fenetre
    screenSize = rect;
}

void TileLayer::loadTileDimension(int x, int y){//on charge les diemension d'une tuile
    tilewidth = x;
    tileheight = y;
}

void TileLayer:: loadTilesets(std::vector<Tileset> tiles){//on charge les tileset obtenu grâce au parser
    tilesets = tiles;
}

bool TileLayer:: loadTexture(SDL_Renderer *renderer){
    for(Tileset& tileset : tilesets){//sans lke & les modifications ne prennent pas, elle ne modifie pas l'élément d'origine
        tileset.texture = IMG_LoadTexture(renderer,tileset.tilesetImageName.c_str());
        if(tileset.texture == NULL){//il y a un problème car on a pas pu charger la texture
            return false;//si une seule texture n'a pas été charge on arrête la boucle automatiquement et le jeu aussi
        }
    }
    return true;//on retourne true si toutes les textures des tilsets on bien été chargés
}

TileLayer::TileLayer(std::string layerName, int ID, int width, int height, std::vector<std::vector<int>> data){
    this->layerName = layerName;
    this->ID = ID;
    this->width = width;
    this->height = height;
    this->data = data;
}

void TileLayer::render(SDL_Renderer *renderer){
    for(int j = 0; j < data.size(); j++){
        for(int i = 0; i < data[0].size(); i++){
            if(i * tilewidth + xOffset < -tilewidth || i * tilewidth + xOffset > screenSize.w || j * tileheight + yOffset < -tileheight || j * tileheight + yOffset > screenSize.h|| data[j][i] == 0)//on ne dessine pas et on ne calcule pas pour tous les éléments qui seront hors de la fenetre si on applique le ofset
                continue;
            for(Tileset tileset : tilesets){//on parcourt la liste de tilesets
                if(data[j][i] >= tileset.firstGid && data[j][i] <= tileset.tilecount + tileset.firstGid){//vérifie juste qu'on utilise le bon tileset qui est compris entre le premier element du tileset et le dernier element
                    srcRect.x = ((data[j][i] - tileset.firstGid) % tileset.columns) * tileset.tilewidth;// faut faire -1 pour que cela prenne le bon id car dans l'image le premier gride commence par 0
                    srcRect.y = ((data[j][i] - tileset.firstGid) / tileset.columns) * tileset.tileheight;// faut faire -1 pour que cela prenne le bon id car dans l'image le premier gride commence par 0
                    srcRect.w = tileset.tilewidth;
                    srcRect.h = tileset.tileheight;

                    dstRect.x = i * tileset.tilewidth + xOffset;//on ajoute le offset pour le scrolling de la map
                    dstRect.y = j * tileset.tileheight + yOffset;//on ajoute le offset pour le scrolling de la map
                    dstRect.w = tileset.tilewidth;
                    dstRect.h = tileset.tileheight;
                    SDL_RenderCopy(renderer,tileset.texture,&srcRect,&dstRect); 
                }
            }
        }
    }
}

void TileLayer::update(){
    
}

void TileLayer::scrolling(int x, int y){
    xOffset += x;
    yOffset += y;
    //les conditions sur le offset pour éviter que la map ne quitte la fenetre ou qu'on finisse par afficher le noir.
    //
    if (xOffset > 0) xOffset = 0;
    if (yOffset > 0) yOffset = 0;

    int maxOffsetX = screenSize.w - width * tilewidth;
    int maxOffsetY = screenSize.h - height * tileheight;

    if (xOffset < maxOffsetX) xOffset = maxOffsetX;
    if (yOffset < maxOffsetY) yOffset = maxOffsetY;

}

TileLayer::~TileLayer(){

}

void TileLayer::destroyTexture(){
    for(Tileset& tileset : tilesets){
        SDL_DestroyTexture(tileset.texture);
    }
}