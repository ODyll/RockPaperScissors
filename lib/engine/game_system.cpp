#include <iostream>
#include "game_system.hpp"
#include "physics.hpp"
#include "renderer.hpp"

std::shared_ptr<Scene> GameSystem::_active_scene;
bool GameSystem::_physics_enabled;

// Entry point into game
// Takes resolution, name, time_step and whether physics is enabled
// It then sets a window and passes it to Renderer
void GameSystem::start(unsigned int width, unsigned int height, 
                      const std::string& name, const float &time_step, 
                      bool physics_enabled){
  _physics_enabled = physics_enabled;
  sf::RenderWindow window(sf::VideoMode({width, height}), name);    
  Renderer::initialise(window);   
  _init();
  sf::Event event;
  while(window.isOpen()){
    static sf::Clock clock;
    float dt = clock.restart().asSeconds();
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        window.close();
        clean();
        return;
      }
      else if (event.type == sf::Event::Resized) {
          sf::Vector2u size = window.getSize();
          // check aspect ratio
          float  heightRatio = (float)height / width;
          float  widthRatio = (float)width / height;
          // adapt the resized window to the proper aspect ratio
          if (size.y * widthRatio <= size.x)
          {
              size.x = size.y * widthRatio;
          }
          else if (size.x * heightRatio <= size.y)
          {
              size.y = size.x * heightRatio;
          }
          // set the new size
          window.setSize(size);
      }
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
      window.close();
    }

    window.clear();
    _update(dt);
    _render();
    sf::sleep(sf::seconds(time_step));
    //Wait for Vsync
    window.display(); 
  }
  window.close();
  clean();
}

// Stores the pointer to active scene
void GameSystem::set_active_scene(const std::shared_ptr<Scene> &act_sc){
  _active_scene = act_sc;
}

// Currently empty, can be implemented later
void GameSystem::_init() {
  
}

// Unloads the active scene, clears entities
void GameSystem::clean(){
  _active_scene->unload();
}

// Updates the active scene, steps through physics and then calls renderer::update
void GameSystem::_update(const float &dt){
  _active_scene->update(dt);
  if(_physics_enabled)
    Physics::update(Physics::time_step);
  Renderer::update(dt);
}

// Calls the active scene render() 
void GameSystem::_render(){
  _active_scene->render();
  Renderer::render();
}

// Loops through entities list and updates each
void Scene::update(const float &dt){
  for(std::shared_ptr<Entity> &ent: _entities.list){
    ent->update(dt);
  }
}

// Loops though entities and calls render.
void Scene::render(){
    for(std::shared_ptr<Entity> &ent: _entities.list){
      ent->render();
    }
}

// Unloads a scene - clearing all entities
void Scene::unload(){
  _entities.list.clear();
}

// Creates an entity and pushes to back of entities list.
const std::shared_ptr<Entity> &Scene::make_entity(){
  std::shared_ptr<Entity> entity = std::make_shared<Entity>();
  _entities.list.push_back(entity);
  return _entities.list.back();
}
