#pragma once

#include <vector>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Network.hpp>
#include <iostream>

#include "player.h"

class Game {
public:
  Game();
  ~Game();
  void update();
  void render();
  bool running() const;

private:

  void init_objects();
  void init_window();
  void poll_events();
  void update_player();
  sf::VideoMode video_mode;
  int window_width = 900;
  int window_height = 900;

  Player* player = nullptr;
  sf::RenderWindow* render_window = nullptr;
  sf::Event window_event;
};
