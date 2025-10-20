#include "Level.h"

Level::Level(std::vector<TileLayer> layers,std::vector<ObjectLayer> objects){
    this->layers = layers;
    this->objects = objects;
}

void Level::render(SDL_Renderer *renderer){
    for(TileLayer layer:layers){
        layer.render(renderer);
    }   
}

void Level::update(){
   for(TileLayer& layer : layers){
    layer.update();
   }
}

bool Level::loadTexture(SDL_Renderer *renderer){
    return TileLayer::loadTexture(renderer);//on retourne le retour de cette fonction
}

Level::~Level(){
    
}

void Level::scrolling(int x, int y){
    for(TileLayer& layer : layers){
        layer.scrolling(x,y);
    }
}

std::vector<ObjectLayer> Level::getObjects(){
    return objects;
}