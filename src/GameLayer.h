#pragma once
#include "sald.h"

#include "GameLevel.h"
#include "BallObject.h"

#include <memory>
#include <tuple>
#include <vector>

enum GameState
{
    GAME_ACTIVE,
    GAME_MENU,
    GAME_WIN
};

enum Direction {
	UP,
	RIGHT,
	DOWN,
	LEFT
};

using Collision = std::tuple<bool, enum Direction, glm::vec2>;

const glm::vec2 PLAYER_SIZE(100.0f, 20.0f);
const float PLAYER_VELOCITY(500.0f); // pixels per second

class GameLayer : public Sald::Layer
{
public:
    GameLayer(unsigned int width, unsigned int height);
    ~GameLayer();

    GameState m_State;
    unsigned int m_Width, m_Height;
    std::vector<GameLevel> m_Levels;
    unsigned int m_CurrentLevel;

    void ProcessInput(float dt);

    void OnUpdate(Sald::Timestep timestep) override;
    void OnRender() override;

    void ResetLevel();
    void ResetPlayer();

    void DoCollisions();
    bool CheckCollision(GameObject &one, GameObject &two);
    Collision CheckCollisionCircle(BallObject &one, GameObject &two);
    Direction VectorDirection(glm::vec2 target);

    // The playfield in pixels of the 1280 x 720 layout, y down; stretched over the framebuffer
    Sald::OrthographicCamera m_Camera;
    // Owned here; the bricks, player and ball keep raw pointers to them
    Sald::AssetHandle<Sald::Texture> m_Background, m_Face, m_Block, m_BlockSolid, m_Paddle;
    GameObject *m_Player;
    BallObject *m_Ball;
};
