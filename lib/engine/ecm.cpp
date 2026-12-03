#include "ecm.hpp"
#include "renderer.hpp"


// Can both delete and update entities
void EntityManager::update(const float &dt){
  for (size_t i = 0; i < list.size(); i++) {
    if (list[i]->is_for_deletion()) {
      list.erase(list.begin() + i);
      --i;
      continue;
    }
    if (list[i]->is_alive()) {
      list[i]->update(dt);
    }
  }
}

// Loops over all entities and calls render on each
void EntityManager::render(){
  for(std::shared_ptr<Entity> &e: list)
    if(e->is_visible())
      e->render();
}

// Returns an entity position
const sf::Vector2f &Entity::get_position() const { return _position;}

// Set position of an entity using a Vector2f(x, y)
void Entity::set_position(const sf::Vector2f &pos) { 
  _position = pos;
}

// Updates all entity components
void Entity::update(const float &dt) {
  for(std::shared_ptr<Component> &comp: _components)
    comp->update(dt);
}

// Calls render on all entity components
void Entity::render(){
  for(std::shared_ptr<Component> &comp: _components)
    comp->render();
}

bool Entity::is_for_deletion() const{
  return _for_deletion;
}

// Below both used to read/write rotation
float Entity::get_rotation() const{
  return _rotation;
}

void Entity::set_rotation(float rotation){
  _rotation = rotation;
}

// Returns/updates the _alive flag.
bool Entity::is_alive() const{
  return _alive;
}

void Entity::set_alive(bool alive){
  _alive = alive;
}

// Sets deletion = true -> Manager will delete on next update
void Entity::set_for_delete(){
  _for_deletion = true;
  _alive = false;
  _visible = false;
}


// Both read/write _visible var, render is only called on true variants.
bool Entity::is_visible() const{
  return _visible;
}

void Entity::set_visible(bool visible){
  _visible = visible;
}

void Entity::setHealth(int health) {
  pHealth = health;
  if (pHealth <= 0) {
    pHealth = 0;
    set_alive(false);
  }
}

void Entity::takeDamage(int damage) {
  pHealth = pHealth - damage;
  if (pHealth <= 0) {
    pHealth = 0;
    set_alive(false);
  }
}

int Entity::checkHealth() {
  return pHealth;
}

// Destructor: Ran when shared_ptr references run out, will ensure components are fully destroyed.
Entity::~Entity() {
  int deli = 0;
  while (deli != _components.size()) {
    deli = _components.size();
    _components.erase(
        remove_if(_components.begin(), _components.end(),
                  [](auto& sp) { return (sp.use_count() <= 1); }),
        _components.end());
  }

  if (_components.size() > 0) {
    throw std::runtime_error(
        "Can't delete entity, someone is grabbing a component!");
  }

  _components.clear();
}

// Component is created to a pointer to the entity that owns it, this gets stored in _parent.
Component::Component(Entity *const p) : _parent(p), _for_deletion(false){}

bool Component::is_for_deletion() const{
  return _for_deletion;
}

Component::~Component(){}
