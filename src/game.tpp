#include "game.hpp"

template <SceneType T> void Game::loadScene() { auto scene = T(this); }