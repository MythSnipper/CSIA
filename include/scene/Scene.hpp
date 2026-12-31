/*
    Implements the Scene class
    the Scene class keeps an unordered map of SceneObject's identified by ID
    It contains functions to add particles, fields, remove objects with an ID, 
    and get an object with an ID or all objects(as a ref)
*/
#pragma once

#include <SceneObject.hpp>
#include <PointParticle.hpp>
#include <FieldVolume.hpp>

#include <memory>
#include <unordered_map>

class Scene{
public:
    //returns the ID of the created particle
    ID createParticle(std::string name){
        ID id = nextID++;
        objects.emplace(id, std::make_unique<PointParticle>(id, std::move(name)));
        objects.at(id)->setPosition(glm::vec3((float)id, (float)id, (float)id)); //Default position
        return id;
    }
    //returns the ID of the created field
    ID createField(std::string name){ //TODO: set default position of the field
        ID id = nextID++;
        objects.emplace(id, std::make_unique<FieldVolume>(id, std::move(name)));
        return id;
    }

    void removeObject(ID id){
        objects.erase(id);
    }

    SceneObject* getObject(ID id){
        auto it = objects.find(id);
        if(it == objects.end()){
            return nullptr;
        }
        return it->second.get();
    }
    const SceneObject* getObject(ID id) const{
        auto it = objects.find(id);
        if(it == objects.end()){
            return nullptr;
        }
        return it->second.get();
    }
    const auto& getObjects() const{
        return objects;
    }

private:
    ID nextID = 1;
    std::unordered_map<ID, std::unique_ptr<SceneObject>> objects;
};

