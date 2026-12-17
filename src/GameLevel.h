#pragma once
#include <filesystem>
#include <vector>
#include "sald.h"
#include "GameObject.h"

class GameLevel
{
public:
    GameLevel();
    ~GameLevel();
    // level state
    std::vector<GameObject> m_Bricks;

    // loads level from file; the brick textures must outlive the level
    void Load(const std::filesystem::path &file, unsigned int levelWidth, unsigned int levelHeight,
              const Sald::Texture *block, const Sald::Texture *blockSolid);
    // render level
    void Draw();
    // check if the level is completed (all non-solid tiles are destroyed)
    bool IsCompleted();
    // restores every destroyed brick
    void Reset();
private:
    // initialize level from tile data
    void Initialize(const std::vector<std::vector<unsigned int>> &tileData,
              unsigned int levelWidth, unsigned int levelHeight);

    const Sald::Texture *m_Block = nullptr;
    const Sald::Texture *m_BlockSolid = nullptr;
};