#ifndef LEVELPARSER_H
#define LEVELPARSER_H
#include "tinyxml.h"
#include <sstream>
#include "Level.h"

    class LevelParser{//cette classe a pour rôle d'ouvrir le fichier tmx de recuperer les informations et de créer un niveau

        public:
            LevelParser();//le constructeur
            Level* createMap(std::string assetsDirectory, std::string tmxFileName);//cette fonction va créer les map du jeu on specifie le nom du fichier tmx ainsi que le repertoire dans lequel il se trouve
            ~LevelParser();//le deconstructeur
        
        private:
            TiXmlDocument tmxFile;
            TiXmlElement* map;//il s'agit de l'élément racine du fichier tmx, c'est le tout premier element
    
    };
#endif