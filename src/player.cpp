#include "../include/player.h"

Player::Player() {
  init_texture();
  init_sprite();
  init_animation();
}

void Player::update() {
  update_animation();
  update_position();
}

void Player::render(sf::RenderTarget& target) {
  target.draw(sprite);
}

void Player::init_texture() {
  std::string texture_idle_path = "./craft/1_Pink_Monster/Pink_Monster_Idle_4.png";
  std::string texture_walking_path = "./craft/1_Pink_Monster/Pink_Monster_Walk_6.png";
  std::string texture_running_path = "./craft/1_Pink_Monster/Pink_Monster_Run_6.png";
  texture_idle.loadFromFile(texture_idle_path);
  texture_walking.loadFromFile(texture_walking_path);
  texture_running.loadFromFile(texture_running_path);
}

void Player::init_sprite() {
  sprite.setTexture(texture_idle);
  current_frame = sf::IntRect(0,0,32,32);
  sprite.setTextureRect(current_frame);
  sprite.setScale(scale,scale);
  sprite.setPosition(100.f,700.f);
  sprite.setOrigin({16.f,0.f});
}

void Player::init_animation() {
  animation_timer.restart();
}

void Player::switch_state(State new_state) {
  if(state == new_state) {
    return;
  }
  animation_timer.restart();
  switch(new_state) {
    case State::idle:
      sprite.setTexture(texture_idle);
      current_frame = sf::IntRect(0,0,32,32);
      sprite.setTextureRect(current_frame);
      break;
    case State::walking_r:
      sprite.setTexture(texture_walking);
      current_frame = sf::IntRect(0,0,32,32);
      sprite.setTextureRect(current_frame);
      sprite.setScale({scale,scale});
      break;
    case State::running_r:
      sprite.setTexture(texture_running);
      current_frame = sf::IntRect(0,0,32,32);
      sprite.setTextureRect(current_frame);
      sprite.setScale({scale,scale});
      break;
    case State::walking_l:
      sprite.setTexture(texture_walking);
      current_frame = sf::IntRect(0,0,32,32);
      sprite.setTextureRect(current_frame);
      sprite.setScale({-scale,scale});
      break;
    case State::running_l:
      sprite.setTexture(texture_running);
      current_frame = sf::IntRect(0,0,32,32);
      sprite.setTextureRect(current_frame);
      sprite.setScale({-scale,scale});
      break;
    default:
      break;
  }
  state = new_state;
}

Player::State Player::get_state() const {
  return state;
}

void Player::update_animation() {
  switch(state) {
    case State::idle:
      if(animation_timer.getElapsedTime().asSeconds() > 0.1f) {
        current_frame.left = (current_frame.left + 32) % 128;
        sprite.setTextureRect(current_frame);
        animation_timer.restart();
      }
      break;
    case State::walking_r:
      if(animation_timer.getElapsedTime().asSeconds() > 0.1f) {
        current_frame.left = (current_frame.left + 32) % 192;
        sprite.setTextureRect(current_frame);
        animation_timer.restart();
      }
      break;
    case State::running_r:
      if(animation_timer.getElapsedTime().asSeconds() > 0.1f) {
        current_frame.left = (current_frame.left + 32) % 192;
        sprite.setTextureRect(current_frame);
        animation_timer.restart();
      }
      break;
    case State::walking_l:
      if(animation_timer.getElapsedTime().asSeconds() > 0.1f) {
        current_frame.left = (current_frame.left + 32) % 192;
        sprite.setTextureRect(current_frame);
        animation_timer.restart();
      }
      break;
    case State::running_l:
      if(animation_timer.getElapsedTime().asSeconds() > 0.1f) {
        current_frame.left = (current_frame.left + 32) % 192;
        sprite.setTextureRect(current_frame);
        animation_timer.restart();
      }
      break;
  }
}

void Player::update_position() {
  sprite.move(velocity * speed);
  velocity.x = 0.f;
  velocity.y = 0.f;
}
