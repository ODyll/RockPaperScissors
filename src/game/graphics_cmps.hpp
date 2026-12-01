#pragma once
#include "ecm.hpp"
#include <SFML/Graphics.hpp>

// class Component { 
// public:
//    Component() = delete;
//    bool is_for_deletion() const;
//    virtual void update(const float &dt) = 0;
//    virtual void render() = 0;
//    virtual ~Component();
// protected:
//    Entity *const _parent;
//    bool _for_deletion; // should be removed
//    explicit Component(Entity *const p);
// };

// Component used to create shapes
class ShapeComponent : public Component {
public:
	ShapeComponent() = delete;
	explicit ShapeComponent(Entity* const p);

	void update(const float& dt) override;
	void render() override;

	sf::Shape& get_shape() const;

	template <typename T, typename... Targs>
	void set_shape(Targs... params) {
		_shape = std::make_shared<T>(params...);
	}
protected:
	std::shared_ptr<sf::Shape> _shape;
};

// Component used to create sprites
class SpriteComponent : public Component {
protected:
	std::shared_ptr<sf::Sprite> _sprite;
	std::shared_ptr<sf::Texture> _texture;
public:
	SpriteComponent() = delete;

	explicit SpriteComponent(Entity* p);
	void update(const float& dt) override;
	void render() override;

	sf::Sprite& get_sprite() const;

	void set_texure(std::shared_ptr<sf::Texture> tex);

	void flipSprite(int dir);
};

// Component used to create text on the screen
class TextComponent : public Component {
public:
	std::shared_ptr<sf::Text> text;
	bool UI = false;

	TextComponent(Entity* parent,
							 const sf::Font& font,
							 const std::string& content = "Placeholder",
							 int fontSize = 32,
							 sf::Color color = sf::Color::White,
							 float x = 0.f,
							 float y = 0.f,
							 bool centered = false, bool isUI = false)
		: Component(parent), text(std::make_shared<sf::Text>()){
		text->setFont(font);
		text->setString(content);
		text->setCharacterSize(fontSize);
		text->setFillColor(color);

		UI = isUI;

		setPos(x, y, centered);
	}

	void update(const float& dt) override {};

	void render() override;


	void updateText(const std::string& textContent) {
		text->setString(textContent);
	}

private:
	// Could make this public if we need to change the text on the fly.
	void setPos(float x, float y, bool isCentered) {
		if (isCentered) {
			sf::FloatRect bounds = text->getLocalBounds();
			text->setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
		} else {
			// Reset origin
			text->setOrigin(0.f, 0.f);
		}

		text->setPosition(sf::Vector2f(x, y));
	}

};
