#include "entity.hpp"

Projectile::Projectile(const Texture2D &loadedSprite, raylib::Vector2 pos, projectileType bulletType, spriteSize scale)
    : Entity(loadedSprite, scale)
{
    this->spriteScaler = scale;
    this->entityPos = pos;
    switch (bulletType)
    {
    case BULLET:
        // BUG: only fires up, perhaps can swap it according to isFriendly?
        this->setVelocity({0.0f, -20.0f});
        break;
    default:
        break;
    }
}

void Projectile::update()
{
    // TODO: check collision with every ENTITY on the map (not projectiles otherwise infinite loop);
    // barrier type projectile would have to be entity with infite hp to block enemy projectiles
}

projectileHandler::projectileHandler() = default;

projectileHandler::~projectileHandler() = default;

void projectileHandler::append(Texture2D const &tex, raylib::Vector2 const &pos, projectileType const &bulletType)
{
    if (projectiles.size() < maxSize)
    {
        projectiles.emplace_back(std::make_unique<Projectile>(tex, pos, bulletType));
    }
}

void projectileHandler::update()
{
    if (projectiles.empty())
        return;
    for (std::size_t i = 0; i < projectiles.size();)
    {
        Projectile &p = *projectiles.at(i);
        p.lifetime -= GetFrameTime();
        if (p.lifetime <= 0.0f || p.health <= 0)
        {
            projectiles.erase(projectiles.begin() + i);
        }
        else
        {
            ++i;
        }
        // TODO: screenBoundary hack, make and actual no collision check version
        p.applyVelocity(screenBoundary(1,1), false);
    }
}

void projectileHandler::Draw(){
    if (projectiles.empty())
        return;
    for(auto& p : projectiles){
        p->Draw();
    }
}