#ifndef GAME_H
#define GAME_H
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>
#include "tinyxml.h"
#include <string.h>
class Game{

    public:
        void init();
        void render();
        void update();
        void handleEvents();
        void clean();
    private:
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        int WIDTH = 1000 , HEIGHT= 600;
        int  actuelTimer = 0, afterGraphicTimer = 0, fps = 33;
        bool running = true;
        SDL_Surface *icon = nullptr;
        SDL_Event event;
        TTF_Font *font;
        
        TiXmlDocument xmlDocument; //on crée un objet de type TiXmlDocument
        TiXmlElement* root = nullptr;//Il s'agit de l'element racine
        TiXmlElement* firstChild = nullptr;//le premier element de l'element racine
        TiXmlElement* textures = nullptr;//on veut l'élément texture
};
#endif


#include "Game.h"

void Game:: init(){

    SDL_Init(SDL_INIT_VIDEO);
    
    window = SDL_CreateWindow("Tilemap", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    icon = IMG_Load("Graphics/icon.jpg");
    SDL_SetWindowIcon(window,icon);

    //on va maintenant charger le fichier xml
    if(!xmlDocument.LoadFile("test.xml")){
        std::cout<<"on a pas réussi à charger le fichier xml\n";
    }
    root = xmlDocument.RootElement();//on recupère le tout premier élément, l'élément parent
    for(TiXmlElement* element = root->FirstChildElement(); element != NULL; element = element->NextSiblingElement()){
        //on initialise avec le premier élément de root puis apres l'element prend la place du suivant
        if(element->Value() == std::string("MENU")){
            std::cout<<"on a trouve l'element menu\n";
            firstChild = element;
        }
    }
    for(TiXmlElement* element = firstChild->FirstChildElement(); element != NULL; element = element->NextSiblingElement()){
        //on initialise avec le premier élément de root puis apres l'element prend la place du suivant
        if(element->Value() == std::string("TEXTURES")){
            std::cout<<"on a trouve l'element Textures\n";
            textures = element;
        }
    }
    for(TiXmlElement* element = textures->FirstChildElement(); element != NULL; element = element->NextSiblingElement()){
        //on initialise avec le premier élément de root puis apres l'element prend la place du suivant
        std::string filename = element->Attribute("filename");
        std::string id = element->Attribute("ID");
        std::cout<<filename<<id<<"\n";//ici on veut juste afficher les informations relatifs aux enfantx de l'éléments texture qu'on a recupéré
    }
}

void Game:: render(){

    //SDL_RenderCopy(renderer, backgroundTexture, NULL, &bacgroundRect);
    //SDL_RenderPresent(renderer);

}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_KEYDOWN:
                switch(event.key.keysym.sym){
                    case SDLK_SPACE:
                        //
                        break;
                }
            break;
            case SDL_QUIT:
                running = false;
                break;
        }
    }
}

void Game:: update(){
    while(running){
        actuelTimer = SDL_GetTicks();
        if(actuelTimer-afterGraphicTimer >= fps){
            render();
            afterGraphicTimer = actuelTimer;
        } 
        handleEvents();  
    }
}

void Game:: clean(){
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_FreeSurface(icon);
    SDL_Quit();
}
