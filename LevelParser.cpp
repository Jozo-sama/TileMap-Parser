#include "LevelParser.h"

LevelParser::LevelParser(){

}

Level* LevelParser::createMap(std::string assetsDirectory, std::string tmxFileName){

    //notre jeu va contenir plusieurs calques que l'on va recupérer
    std::vector<TileLayer> layers;//on crée notre vecteur de tileLayers
    std::vector<Tileset> tilesets;//on crée notre vecteur de tilesets
    std::vector<ObjectLayer> objects;//on crée notre vecteurs d'objects

    //on va ouvrir le fichier tmx en question
    std::string tmxFilePath = assetsDirectory + "/" + tmxFileName;
    if(!tmxFile.LoadFile(tmxFilePath)){//ouverture du fichier tmx
        std::cout<<"Erreur lors de l'ouverture du fichier tmx\n";
        return NULL;//on retourne juste un pointeur null, le reste ne va pas être executé
    }
    
    map = tmxFile.RootElement();//on recupère donc le tout premier element
    int tileWidth, tileHeight;
    map->Attribute("tilewidth", &tileWidth);
    map->Attribute("tileheight", &tileHeight);
    //on va parcourir ainsi donc notre tout premier element
    for(TiXmlElement* layer = map->FirstChildElement(); layer != NULL; layer = layer->NextSiblingElement()){
        //puisque la balise map contient aussi des balises tilesets on va faire des conditions pour recuperer les informations que sur une balise bien precise
        if(std::string(layer->Value()) == "layer"){//que pour la balise layer
            int ID, width, height;
            std::string layerName;
            
            //on recupère les informations contenues dans chaque layer
            layer->Attribute("id",&ID);//on recupère l'ID du layer
            layer->Attribute("width",&width);//on recupère sa largeur
            layer->Attribute("height",&height);//on recupère sa hauteur
            layerName = layer->Attribute("name");//on recupère son nom

            //on va justre crer notre tableau d'entier
            std::vector<std::vector<int>> tab(height, std::vector<int>(width, 0));//on créer notre vecteur de taille height*width

            std::string data = std::string(layer->FirstChildElement()->GetText());//on recupère le contenu de data: le premier element de layer c'est data et dans data on a nos IDS
            std::stringstream ss(data);//on convertit string data en un stringstream pour faciliter la manipulation
            std::string value;

            int i = 0, j = 0;//mes compteurs de boucles
            while(std::getline(ss,value,',')){
                if(!value.empty()){
                    if(i >= width){
                    i = 0, j++; //on ramène i à 0 et on incremente j
                    }
                    tab[j][i] = std::stoi(value);//on remplie le tableau en convertissant le string en integer
                    i++;
                }
            }

            layers.push_back(TileLayer(layerName,ID,width,height,tab));//on crée un nouveau calque qu'on ajoute à notre vecteurs de calques
        }
        else if(std::string(layer->Value()) == "tileset"){//on s'attaque maintenant à la balise tileset
            int firstGid;
            layer->Attribute("firstgid",&firstGid);
            
            //il nous faut ouvrir maintenant le fichier source.tsx pour pouvoir recuperer les informations relatives au tileset
            TiXmlDocument tilesetDocument;
            TiXmlElement *tileset;
            std::string filepath = assetsDirectory + "/" + std::string(layer->Attribute("source"));
            
            if(!tilesetDocument.LoadFile(filepath)){
                std::cout<<"Echec lors de l'ouverture du fichier tsx\n";
                return NULL; //on retourne ici aussi un pointeur null si on a pas réussi à ouvrir le fichier tsx, le reste apres le return ne sera pas execute
            }
            tileset = tilesetDocument.RootElement();//on recupere notre premier element qui est la balise tileset
            
            //les informations que nous allons recupére dans le tileset
            std::string name;//le nom du tileset
            int tilewidth, tileheight, tilecount, columns;//la largeur la hauteur d'un tileset, le nombre d'elements, la colonnes
            std::string source;//le nom de l'image
            int width, height;//la taille de l'image

            //on recupère les informations
            name = tileset->Attribute("name");
            tileset->Attribute("tilewidth",&tilewidth);
            tileset->Attribute("tileheight",&tileheight);
            tileset->Attribute("tilecount",&tilecount);
            tileset->Attribute("columns",&columns);
            tileset->FirstChildElement()->Attribute("width",&width);//la première balise de tileset qui est image
            tileset->FirstChildElement()->Attribute("height",&height);//la première balise de tileset qui est image
            source = tileset->FirstChildElement()->Attribute("source");//la première balise de tileset qui est image
            
            //maintenant on ajoute à notre vecteur de tileset
            tilesets.push_back({name,assetsDirectory+"/"+source,firstGid,tilewidth,tileheight,tilecount,columns,width,height});
        }
        else if(std::string(layer->Value()) == "objectgroup"){//cette fois ci on s'attaque on calque d'objects

            std::string objectGroupeName, name, type;//nom du groupe parent, nom de l'objet et son type
            int objectGroupID, id;//id du groupe parent et id de l'objet
            float x, y, width, height;//coodonnée et dimensionn de l'object

            objectGroupeName = layer->Attribute("name");//on recupere le nom du groupe parent
            layer->Attribute("id", &objectGroupID);//on recupere l'ID du parent

            for(TiXmlElement* object = layer->FirstChildElement(); object != NULL; object = object->NextSiblingElement()){//on parcourt maintenant les balises object
                //on recupère les informations
                name = object->Attribute("name");//on recupere le nom
                type = object->Attribute("type");//on recupere le type
                object->QueryIntAttribute("id",&id);//on recupère son identifiant
                object->QueryFloatAttribute("x",&x);//on recuperer l'abcisse
                object->QueryFloatAttribute("y",&y);//on recupere l'ordonnée
                object->QueryFloatAttribute("width",&width);//on recupere la largeur
                object->QueryFloatAttribute("height", &height);//on recupere la hauteur
                
                //a chaque fois qu'on recupère un object on l'ajoute à notre vecteur d'objects
                objects.push_back(ObjectLayer(objectGroupID, objectGroupeName, id, name, type, x, y, width, height));
            }
        }
    }

    Level* level = new Level(layers,objects);//on cree la map
    TileLayer::loadTilesets(tilesets);//on charge les tilesets
    TileLayer::loadTileDimension(tileWidth, tileHeight);//on charge les dimensions de la tuile
    return level;//on retourne la map
}

LevelParser::~LevelParser(){
    delete map;//on supprime le pointeur map
}
