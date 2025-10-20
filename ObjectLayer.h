#ifndef OBJECTLAYER_H
#define OBJECTLAYER_H
#include <iostream>
#include <string>

    class ObjectLayer{
        public:
            ObjectLayer(int ObjectGroupID, std::string ObjectGroupName, int ID, std::string name, std::string type, float x, float y, float width, float height);//le constructeur de la classe
            ~ObjectLayer();//le deconstrcuteur
            //les getters 
            std::string getName();
            std::string getObjectGroupName();
            std::string getType();
            int getID();
            int getObjectGroupID();
            float getX();
            float getY();
            float getWidth();
            float getHeight();
        private:
            int ObjectGroupID;//Id du groupe parent d'objet
            std::string ObjectGroupName;//nom du groupe parent d'object
            int ID;//son id
            std::string name;//son nom
            std::string type;//la classe ou encore le type auquel appartient ce object
            float x;//l'abscisse
            float y;//l'ordonnée
            float width;//la largeur
            float height;//la hauteur 

    };
#endif