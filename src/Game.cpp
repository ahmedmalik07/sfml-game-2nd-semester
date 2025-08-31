#include <SFML/Graphics.hpp>
#include <iostream>

class Entity {
protected:
    sf::CircleShape shape;

public:
    Entity(float width, float height, float x, float y, sf::Color color) {
        shape.setSize({ width, height });
        shape.setPosition(x, y);
        shape.setFillColor(color);
    }

    virtual void move(float dx, float dy) {
        shape.move(dx, dy);
    }

    virtual void draw(sf::RenderWindow& window) {
        window.draw(shape);
    }
};

class Player : public Entity {
private:
    sf::CircleShape head;

public:
    Player(float x, float y) : Entity(60.0f, 120.0f, x, y + 30, sf::Color::Green) {
        head.setSize({ 35.0f, 35.0f });
        head.setPosition(x + 12, y);
        head.setFillColor(sf::Color::Red);
    }

    void move(float dx, float dy) override {
        Entity::move(dx, dy);
        head.move(dx, dy);
    }

    void draw(sf::RenderWindow& window) override {
        window.draw(head);
        Entity::draw(window);
    }
};

class Game {
private:
    sf::RenderWindow window;
    Player player;

public:
    Game() : window({ 800, 600 }, "OOP Game"), player(370, 250) {
        window.setFramerateLimit(60);
    }

    void run() {
        while (window.isOpen()) {
            handleEvents();
            update();
            render();
        }
    }

private:
    void handleEvents() {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
    }

    void update() {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) player.move(-5.0f, 0.0f);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) player.move(5.0f, 0.0f);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) player.move(0.0f, -5.0f);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) player.move(0.0f, 5.0f);
    }

    void render() {
        window.clear();
        player.draw(window);
        window.display();
    }
};

int main() {
    Game game;
    game.run();
    return 0;
}
