#pragma once 

#include <SFML/Graphics.hpp>
#include <iostream>

class Player {
public:
  enum struct State {
    idle,
    walking_r,
    running_r,
    walking_l,
    running_l
  };

  Player();

  void update();
  void render(sf::RenderTarget& target);
  sf::Vector2f velocity = sf::Vector2f(0.0f,0.0f);
  void switch_state(State new_state);
  State get_state() const;
private:
  sf::Texture texture_idle;
  sf::Texture texture_running;
  sf::Texture texture_walking;
  sf::Sprite sprite;
  sf::IntRect current_frame;

  void init_texture();
  void init_sprite();
  void init_animation();

  void update_animation();
  void update_position();

  sf::Clock animation_timer;
  float scale = 2.f;
  float speed = 2.f;
  State state = State::idle;
};
