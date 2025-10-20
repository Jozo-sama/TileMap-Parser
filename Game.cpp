#include "Game.h"

Game:: Game(){

    if(SDL_Init(SDL_INIT_VIDEO) >= 0){//on va initialiser les éléments dont la SDL a besoin
        //initialisation bien passée
        window = SDL_CreateWindow("Tilemap", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
        if(window == NULL){
            //on a pas pu créer la fenêtre du jeu donc on ne lance pas le jeu
            running =  false;
            std::cout<<"Echec creation de la fenetre\n";
        }
        else{//on a reussi à créer la fenetre du jeu on passe donc à la suite
            renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
            if(renderer == NULL){
                //on a pas reussi à creer le rendu de la fenetre pour l'affichage des différentes images du jeu
                running = false;//on ne lance donc pas le jeu
                std::cout<<"Echec creation du rendu de la fenetre\n";
            }
            else{//en fin de compte on a reussi à creer le rendu donc on peut continuer les autres initialisations
                icon = IMG_Load("Graphics/icon.jpg");
                if(icon != NULL){//chargement de l'icone du jeu parfaitement faite on continue les initialisations
                    SDL_SetWindowIcon(window,icon);
                    level1 = parser.createMap("Graphics", "sokoban.tmx");//recuperation du niveau
                    if(level1 == NULL){
                        std::cout<<"Echec lors de la creation de la map\n";
                        running = false;
                    }
                    else{
                        if(level1->loadTexture(renderer)){
                            //les textutes ont bien été chargées donc on peut continuer les autres initialisations
                            TileLayer::loadScreenSize({0,0,WIDTH,HEIGHT});//on a besoin de connaitre la taille de la fenetre pour pouvoir facilement faire les calculs relatifs aux scrolling et à l'affichage des tuiles
                            /************************Les autres initialisations continuent à partir d'ici **************************/
                        }
                        else{
                            std::cout<<"Echec lors du chargement des textures des tilesets\n";
                            running = false;//on arrête le jeu
                        }
                    }
                } 
                else{//on a pas réussi à charger l'image de l'icone du jeu donc on arrête le jeu
                    running = false;
                    std::cout<<"Echec chargement de l'icone du jeu\n";
                }
            }
        }
    }
    else{
        running = false;//si l'initialisation c'est mal passée pas de lancement du jeu
        std::cout<<"Echec lors de l'initialisation\n";
    }
}

void Game:: render(){
    SDL_RenderClear(renderer);
    level1->render(renderer); 
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 0);
    SDL_RenderFillRect(renderer,&playerRect);
    SDL_RenderPresent(renderer);
}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_KEYDOWN://cette technique rend les déplacements du joueur effectivement plus fluide
                pressed[event.key.keysym.sym] = true;//on enregistre dans notre dictionnaire la touche qui a été appuyée et sa valeur
                break;
            case SDL_KEYUP:
                pressed[event.key.keysym.sym] = false;//on enregistre la touche qui a été touche et sa valeur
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
            level1->update();//scrolling
            ManageCollisionsWithTileObejects(playerRect,level1->getObjects());

            if(pressed[SDLK_RIGHT] == true){
                level1->scrolling(-5,0);//on slide la map vers la droite si la touche directionnele de droite est enfoncée
            }
            else if(pressed[SDLK_LEFT] == true){
                level1->scrolling(5,0);//on slide vers la gauche si la touche directionnelle de gauche est enfoncée
            }
            else if(pressed[SDLK_UP] == true){
                level1->scrolling(0,5);//on slide vers le bas si la touche directionnelle du bas est enfoncée
            }
            else if(pressed[SDLK_DOWN] == true){
                level1->scrolling(0,-5);//on slide vers le haut si la touche directionnelle du haut est enfoncée
            }
            afterGraphicTimer = actuelTimer;
        } 
        handleEvents();  
    }
}

void Game :: ManageCollisionsWithTileObejects(SDL_Rect rect, std::vector<ObjectLayer> objects){
    for(ObjectLayer object : objects){
            if(playerRect.x >= object.getX() && playerRect.x <= object.getX() + object.getWidth() && playerRect.y >= object.getY() && playerRect.y <= object.getY() + object.getHeight()){
                //std::cout<<"player est rentre en collision avec : "<<object.getName()<<" d'id: "<<object.getID()<<std::endl;
                if(object.getType() == "gameover"){
                    std::cout<<"on va arreter le jeu\n";
                }
            }
            else if(playerRect.x + playerRect.w >= object.getX() && playerRect.x + playerRect.w <= object.getX() + object.getWidth() && playerRect.y >= object.getY() && playerRect.y <= object.getY() + object.getHeight()){
                //std::cout<<"player est rentre en collision avec : "<<object.getName()<<" d'id: "<<object.getID()<<std::endl;
                if(object.getType() == "gameover"){
                    std::cout<<"on va arreter le jeu\n";
                }
            }
            else if(playerRect.x >= object.getX() && playerRect.x <= object.getX() + object.getWidth() && playerRect.y + playerRect.h >= object.getY() && playerRect.y + playerRect.h <= object.getY() + object.getHeight()){
                //std::cout<<"player est rentre en collision avec : "<<object.getName()<<" d'id: "<<object.getID()<<std::endl;
                if(object.getType() == "gameover"){
                    std::cout<<"on va arreter le jeu\n";
                }
            }
            else if(playerRect.x + playerRect.w >= object.getX() && playerRect.x + playerRect.w <= object.getX() + object.getWidth() && playerRect.y + playerRect.h >= object.getY() && playerRect.y + playerRect.h <= object.getY() + object.getHeight()){
                //std::cout<<"player est rentre en collision avec : "<<object.getName()<<" d'id: "<<object.getID()<<std::endl;
                if(object.getType() == "gameover"){
                    std::cout<<"on va arreter le jeu\n";
                }
            }
        }
}

Game:: ~Game(){
    TileLayer::destroyTexture();
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_FreeSurface(icon);
    SDL_Quit();
}
