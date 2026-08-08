#include "../include/game.h"

/////////////
// PUBLIC
/////////////

Game::Game() {
  init_objects();
  init_window();
}

Game::~Game() {
  delete player;
  delete render_window;
}

void Game::update() {
  poll_events();
  player->update();
  update_player();
}

void Game::render() {
  render_window->clear();
  player->render(*render_window);
  render_window->display();
}

bool Game::running() const {
  return render_window->isOpen();
}

/////////////
// PRIVATE
/////////////

void Game::init_objects() {
  player = new Player;
}

void Game::init_window() {
  video_mode.width = window_width;
  video_mode.height = window_height;
  render_window = new sf::RenderWindow(
      video_mode,
      "Game 4: Player sprite and animations.",
      sf::Style::Titlebar
      );
  render_window->setVerticalSyncEnabled(true);
  render_window->setFramerateLimit(60);
}

void Game::poll_events() {
  while(render_window->pollEvent(window_event)) {
    switch(window_event.type) {
      case sf::Event::Closed:
        render_window->close();
        break;
      case sf::Event::KeyPressed:
        if(window_event.key.code == sf::Keyboard::Escape)
          render_window->close();
        break;
      default:
        break;
    }
  }
}

void Game::update_player() {
  if(sf::Keyboard::isKeyPressed(sf::Keyboard::J)) {
    player->velocity.x = -3.5f;
    player->switch_state(Player::State::walking_l);
    return;
  }
  else if(sf::Keyboard::isKeyPressed(sf::Keyboard::K)) {
    player->velocity.x = 3.5f;
    player->switch_state(Player::State::walking_r);
    return;
  }
  else if(sf::Keyboard::isKeyPressed(sf::Keyboard::H)) {
    player->velocity.x = -5.f;
    player->switch_state(Player::State::running_l);
    return;
  }
  else if(sf::Keyboard::isKeyPressed(sf::Keyboard::L)) {
    player->velocity.x = 5.f;
    player->switch_state(Player::State::running_r);
    return;
  }
  else if(player->get_state() != Player::State::idle) {
    player->switch_state(Player::State::idle);
    return;
  }
}
