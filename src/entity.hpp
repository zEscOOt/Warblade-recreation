#pragma once
#include "raylib-cpp.hpp"
#include "tools.hpp"
#include "menu.hpp"
#include "time.hpp"

struct screenBoundary{
    // The original game only allows side to side movement therefore the player will be locked to the x-axis until
    // further discussion

    // raylib::Rectangle windowTop;
    // raylib::Rectangle windowDown;
    raylib::Rectangle windowLeft;
    raylib::Rectangle windowRight;
    const int playableArea = 960;

    // Creates a 5 px wide border all around the play area of the window
    screenBoundary(int width, int height)
    {
        float sideMargin = static_cast<float>(width - playableArea) / 2;
        float sideMarginRightOffset = sideMargin + playableArea;
        if (width > playableArea)
        {
            windowLeft = raylib::Rectangle{0, -5, sideMargin, (float)height + 10};
            windowRight = raylib::Rectangle{sideMarginRightOffset, -5, sideMargin, (float)height + 10};
        }
        else
        {
            windowLeft = raylib::Rectangle{-5, -5, 5, (float)height + 10};
            windowRight = raylib::Rectangle{(float)width, -5, 5, (float)height + 10};
        }
    }

    // TODO: if you go outside teleport to just before the boundry
    bool isOutsideBoundry(raylib::Rectangle hitBox)
    {
        return windowLeft.CheckCollision(hitBox) || windowRight.CheckCollision(hitBox);
    }

    // For debug purpouses
    void Draw()
    {
        this->windowLeft.Draw(raylib::Color(0, 0, 255, 120));
        this->windowRight.Draw(raylib::Color(0, 0, 255, 120));
    }
};

// Base object for further structs such as Player, Enemy etc.
struct Entity
{
    raylib::Texture2D sprite;
    raylib::Rectangle hitBox;
    raylib::Rectangle hurtBox;             // By making the hurtbox slightly smaller than the texture of the enemy we can improve the player experience in intense bullet hell moments
    raylib::Vector2 entityPos{0.0f, 0.0f}; // This is the top left pixel of the entity
    raylib::Vector2 velocity{0.0f, 0.0f};
    const raylib::Vector2 maxVelocity = {10.0f, 10.0f}; // NOTE/BUG: both max V and min V are applied only when updateVelocity is called meaning
    const raylib::Vector2 minVelocity = -maxVelocity;   // an entity with a high velocity on initialization will never get it's velocity clamped (will keep it this way for projectiles)
    projectileType currentWeapon = BULLET;
    spriteSize spriteScaler = R320x320;
    float lastFired = 0.0f;
    float fireRate = 0.75f; // fire once every n s
    const float dragScaler = 0.2f;
    float rotation = 0.0f; // In radians
    int health = 100;
    bool isFriendly; // To make sure player can't hit himself with his own projectiles

    Entity(const Texture2D &loadedSprite, spriteSize scale = R320x320)
    {
        this->sprite = loadedSprite;
        this->spriteScaler = scale;
        float sw = sprite.width * (float)spriteScaler / 5;
        float sh = sprite.height * (float)spriteScaler / 5;
        // TODO: doesn't use virtual resolution
        this->hitBox = raylib::Rectangle{this->entityPos.x, this->entityPos.y, sw, sh};
    }

    void updateHitbox()
    {
        this->hitBox.SetPosition(raylib::Vector2{entityPos.x, entityPos.y});
    }

    void setPos(float a, float b)
    {
        this->entityPos = raylib::Vector2{a, b};
        updateHitbox();
    }

    void setPos(raylib::Vector2 vec2)
    {
        this->entityPos = vec2;
        updateHitbox();
    }

    void setVelocity(float a, float b)
    {
        this->velocity = raylib::Vector2{a, b};
    }

    void setVelocity(raylib::Vector2 vec2)
    {
        this->velocity = vec2;
    }

    void updateVelocity(float a, float b)
    {
        this->velocity += raylib::Vector2{a, b};
        this->velocity = this->velocity.Clamp(minVelocity, maxVelocity);
    }

    void updateVelocity(raylib::Vector2 vec2)
    {
        this->velocity += vec2;
        this->velocity = this->velocity.Clamp(minVelocity, maxVelocity);
    }

    bool fire(spriteHandler &tex, projectileHandler &proj)
    {
        if(GetTime() - lastFired > fireRate){
            // NOTE: doesn't do sprite size yet
            proj.append(tex.loadSprite("01.png", PROJECTILE), this->entityPos, this->currentWeapon);
        }
        return true;
    }

    raylib::Vector2 operator+=(raylib::Vector2 &vec2)
    {
        this->updateVelocity(vec2);
        return this->velocity;
    }

    // without a constant source of velocity the entity will eventually reach 0 velocity
    raylib::Vector2 applyDrag()
    {
        const float speed = this->velocity.Length();

        if (speed <= dragScaler)
        {
            this->velocity = raylib::Vector2{0.0f, 0.0f};
        }
        else
        {
            const float remainingSpeed = speed - dragScaler;
            this->velocity *= remainingSpeed / speed;
        }

        return this->velocity;
    }

    // This needs to be called if you want the entity to move
    // (Doesn't implement delta time...)
    raylib::Vector2 applyVelocity(screenBoundary boundary, bool applyDrag = true)
    {
        if (applyDrag) { this->applyDrag(); }
        raylib::Rectangle futureHitBox = this->hitBox;
        futureHitBox.SetPosition(entityPos.x + velocity.x, entityPos.y + velocity.y);

        // Bounds check
        if (!boundary.isOutsideBoundry(futureHitBox))
        {
            this->setPos(raylib::Vector2{futureHitBox.x, futureHitBox.y});
            return this->entityPos;
        }

        this->velocity = raylib::Vector2{0.0f, 0.0f};
        return this->entityPos;
    }

    // Call this to display said entity
    void Draw()
    {
        if (IsTextureValid(sprite))
        {
            DrawTextureEx(sprite, entityPos, 0.0f, (float)this->spriteScaler / 5, WHITE);
        };

        // For hitbox debugging
        // this->hitBox.Draw(GREEN);
    }
};

struct Player : Entity
{
    
    Player(const Texture2D &loadedSprite, spriteSize scale = R320x320)
        : Entity(loadedSprite, scale)
    {
        this->setPos((virtualResolutions::VIRTUAL_WIDTH - this->hitBox.width) / 2.0f,
                     virtualResolutions::VIRTUAL_HEIGHT * 0.8f);
		this->isFriendly = true;
    }

    void setWeapon(projectileType weapon){
        this->currentWeapon = weapon;
    }

    void fire(projectileHandler &proj){
        
    }
};

struct Enemy : Entity
{
};

struct Projectile : Entity
{
    // health will be damage
	float lifetime = 30; // in seconds

    Projectile(const Texture2D &loadedSprite, raylib::Vector2 pos, projectileType bulletType = BULLET, spriteSize scale = R64x64) : Entity(loadedSprite, scale)
    {
        this->spriteScaler = scale;
        this->entityPos = pos;
        switch (bulletType){
        case BULLET:
            this->setVelocity({0.0f, 40.0f});
            break;
        // case TWIN_BULLET:
        //     break;
        // case SHOTGUN:
        //     break;
        // case BARRIER:
        //     break;
        // case MISSLE:
        //     break;
        default:
            break;
        }
    }

    void update(){
        // TODO: check collision with every ENTITY on the map (not projectiles otherwise infinite loop);
        // barrier type projectile would have to be entity with infite hp to block enemy projectiles 
    }
};