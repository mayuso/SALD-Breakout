#include "GameLevel.h"
#include <fstream>
#include <sstream>

GameLevel::GameLevel()
{
}

GameLevel::~GameLevel()
{
}

void GameLevel::Load(const std::filesystem::path &file, unsigned int levelWidth, unsigned int levelHeight,
                     const Sald::AssetHandle<Sald::Texture> &block, const Sald::AssetHandle<Sald::Texture> &blockSolid)
{
    // clear old data
    m_Bricks.clear();
    m_Block = block;
    m_BlockSolid = blockSolid;
    // load from file
    unsigned int tileCode;
    std::string line;
    std::ifstream fstream(file);
    std::vector<std::vector<unsigned int>> tileData;
    if (!fstream)
    {
        SALD_ERROR("Failed to load level: {0}", file.string());
        return;
    }
    while (std::getline(fstream, line)) // read each line from level file
    {
        std::istringstream sstream(line);
        std::vector<unsigned int> row;
        while (sstream >> tileCode) // read each word separated by spaces
            row.push_back(tileCode);
        if (!row.empty()) // skip blank lines
            tileData.push_back(row);
    }
    if (tileData.size() > 0)
        Initialize(tileData, levelWidth, levelHeight);
}

void GameLevel::Draw()
{
    for (GameObject &tile : m_Bricks)
        if (!tile.Destroyed)
            tile.Draw();
}

bool GameLevel::IsCompleted()
{
    for (GameObject &tile : m_Bricks)
        if (!tile.IsSolid && !tile.Destroyed)
            return false;
    return true;
}

void GameLevel::Reset()
{
    for (GameObject &tile : m_Bricks)
        tile.Destroyed = false;
}

void GameLevel::Initialize(const std::vector<std::vector<unsigned int>> &tileData, unsigned int levelWidth, unsigned int levelHeight)
{
    // calculate dimensions
    unsigned int height = tileData.size();
    unsigned int width = tileData[0].size(); // note we can index vector at [0] since this function is only called if height > 0
    float unit_width = levelWidth / static_cast<float>(width), unit_height = levelHeight / static_cast<float>(height);
    // initialize level tiles based on tileData
    for (unsigned int y = 0; y < height; ++y)
    {
        for (unsigned int x = 0; x < width && x < tileData[y].size(); ++x) // rows may be shorter than the first one
        {
            // check block type from level data (2D level array)
            if (tileData[y][x] == 1) // solid
            {
                glm::vec2 pos(unit_width * x, unit_height * y);
                glm::vec2 size(unit_width, unit_height);
                GameObject obj(pos, size, m_BlockSolid, glm::vec3(0.8f, 0.8f, 0.7f));
                obj.IsSolid = true;
                m_Bricks.push_back(obj);
            }
            else if (tileData[y][x] > 1) // non-solid; now determine its color based on level data
            {
                glm::vec3 color = glm::vec3(1.0f); // original: white
                if (tileData[y][x] == 2)
                    color = glm::vec3(0.2f, 0.6f, 1.0f);
                else if (tileData[y][x] == 3)
                    color = glm::vec3(0.0f, 0.7f, 0.0f);
                else if (tileData[y][x] == 4)
                    color = glm::vec3(0.8f, 0.8f, 0.4f);
                else if (tileData[y][x] == 5)
                    color = glm::vec3(1.0f, 0.5f, 0.0f);

                glm::vec2 pos(unit_width * x, unit_height * y);
                glm::vec2 size(unit_width, unit_height);
                m_Bricks.push_back(GameObject(pos, size, m_Block, color));
            }
        }
    }
}