#pragma once
#include "raylib-cpp.hpp"
#include "tools.hpp"

struct screenBoundary{
    // The original game only allows side to side movement therefore the player will be locked to the x-axis until
    // further discussion

    // raylib::Rectangle windowTop;
    // raylib::Rectangle windowDown;
    raylib::Rectangle windowLeft;
    raylib::Rectangle windowRight;
    raylib::Rectangle playArea;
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
        this->playArea = raylib::Rectangle{sideMargin, 0, sideMarginRightOffset, height}; // I could've used used this for out of bounds checks 🤦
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
    raylib::Texture2DUnmanaged sprite;
    raylib::Rectangle hitBox;
    raylib::Rectangle hurtBox;             // By making the hurtbox slightly smaller than the texture of the enemy we can improve the player experience in intense bullet hell moments
    raylib::Vector2 entityPos{0.0f, 0.0f}; // This is the top left pixel of the entity
    raylib::Vector2 velocity{0.0f, 0.0f};
    const raylib::Vector2 maxVelocity = {10.0f, 10.0f}; // NOTE/BUG: both max V and min V are applied only when updateVelocity is called meaning
    const raylib::Vector2 minVelocity = -maxVelocity;   // an entity with a high velocity on initialization will never get it's velocity clamped (will keep it this way for projectiles)
    projectileType currentWeapon = BULLET;
    spriteSize spriteScaler = R320x320;
    float lastFired = 0.0f;
    float fireRate = 0.1f; // fire once every n s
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

    bool fire(Handlers &h)
    {
        float currentTime = GetTime();
        if(currentTime - lastFired >= fireRate){
            raylib::Vector2 bPos = this->entityPos;
            bPos.x += this->hitBox.GetWidth() / 4; // FIX: this is a hack and would not work with different sprite sizes
            h.projectiles.append(h.sprites.loadSprite("11.png", PROJECTILE), bPos, this->currentWeapon);
            this->lastFired = currentTime;
            return true;
        }
        return false;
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

    }
};

struct Projectile : Entity
{
    // health will be damage
    float lifetime = 15; // in seconds

    Projectile(const Texture2D &loadedSprite, raylib::Vector2 pos, projectileType bulletType = BULLET, spriteSize scale = R64x64);
    void update();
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

};

struct Enemy : Entity
{
    int damage = 10;
    float speed = 2.0f;
    std::string moveType = "DOWN";
    float timer = 0.0f;
    float dirX = 1.0f;
    int waveIndex = 0;
    raylib::Vector2 gridTarget{ 0.0f, 0.0f };
    bool hasGridTarget = false;
    bool isDying = false;
    float deathTimer = 0.0f;
    float deathDuration = 0.5f;
    int scoreValue = 100;

    Enemy(const Texture2D& loadedSprite, raylib::Vector2 pos, float spd, int dmg, int hp, std::string const& mType, int scoreVal = 100, spriteSize scale = R128x128)
        : Entity(loadedSprite, scale), damage(dmg), speed(spd), scoreValue(scoreVal), moveType(mType)


    {
        size_t first = moveType.find_first_not_of(" \t");
        size_t last = moveType.find_last_not_of(" \t");
        if (first != std::string::npos) moveType = moveType.substr(first, last - first + 1);

        this->setPos(pos);
        this->health = hp;
        this->isFriendly = false;
        this->setVelocity(0.0f, speed);

        int col = GetRandomValue(0, 7);
        int row = GetRandomValue(0, 2);
        gridTarget = raylib::Vector2{ 300.0f + (float)col * 160.0f, 120.0f + (float)row * 120.0f };
    }

    void update()
    {
        float dt = GetFrameTime();

        if (health <= 0 && !isDying)
        {
            isDying = true;
            hitBox = raylib::Rectangle { 0, 0, 0, 0 };
        }

        if (isDying)
        {
            deathTimer += dt;
            return;
        }

        timer += GetFrameTime();

        if (moveType == "SIN_WAVE")
        {
            this->setVelocity(sinf(timer * 4.0f) * speed * 2.0f, speed);
        }
        else if (moveType == "DOWN_WAVE")
        {
            // Fan left and right based on waveIndex (0 -> left, 1 -> right, etc.)
            float dir = (waveIndex % 2 == 0) ? -1.0f : 1.0f;
            float spread = dir * (0.5f + (waveIndex / 2) * 0.5f);
            this->setVelocity(spread * speed, speed);
        }
        else if (moveType == "HOVER_TOP")
        {
            if (entityPos.x > virtualResolutions::VIRTUAL_WIDTH - hitBox.width - 50.0f) dirX = -1.0f;
            this->setVelocity(speed * 2.5f * dirX, 0.0f);
        }
        else if (moveType == "ORGANIZE_LEFT" || moveType == "ORGANIZE_RIGHT")
        {
            float turnY = virtualResolutions::VIRTUAL_HEIGHT * 0.55f;

            if (!hasGridTarget && entityPos.y < turnY)
            {
                // Dive down while drifting slightly inward from the side
                float inwardX = (moveType == "ORGANIZE_LEFT") ? speed * 0.6f : -speed * 0.6f;
                this->setVelocity(inwardX, speed * 1.8f);
            }
            else
            {
                // Swoop up into assigned formation grid slot
                hasGridTarget = true;
                raylib::Vector2 toTarget = { gridTarget.x - entityPos.x, gridTarget.y - entityPos.y };
                float dist = toTarget.Length();
                if (dist > 5.0f)
                {
                    this->setVelocity((toTarget.x / dist) * speed * 2.5f, (toTarget.y / dist) * speed * 2.5f);
                }
                else
                {
                    this->setVelocity(0.0f, 0.0f);
                }
            }
        }
        else
        {
            this->setVelocity(0.0f, speed);
        }

        this->setPos(entityPos.x + velocity.x, entityPos.y + velocity.y);
    }

    void Draw()
    {
        if (!IsTextureValid(sprite)) return;

        if (isDying)
        {
            float progress = deathTimer / deathDuration;
            float baseScale = (float)this->spriteScaler / 5.0f;
            float animScale = baseScale * (1.0f + progress * 0.8f);
            float spinAngle = progress * 360.0f;
            Color fadeColor = Fade(ORANGE, 1.0f - progress);

            Rectangle src = { 0.0f, 0.0f, (float)sprite.width, (float)sprite.height };
            Rectangle dest = { entityPos.x + (sprite.width * baseScale) * 0.5f, entityPos.y + (sprite.height * baseScale) * 0.5f, sprite.width * animScale, sprite.height * animScale };
            Vector2 origin = { dest.width * 0.5f, dest.height * 0.5f };

            DrawTexturePro(sprite, src, dest, origin, spinAngle, fadeColor);
            return;
        }

        Entity::Draw();
    }

};

inline void entityHandler::checkCollisions(projectileHandler& pHandler, Player& player)
{
    for (auto& e : enemies) {
        if (e->health <= 0) continue;

        for (auto& p : pHandler.projectiles) {
            if (p->isFriendly && p->health > 0 && CheckCollisionRecs(p->hitBox, e->hitBox)) {
                e->health -= p->health;
                p->health = 0;
                if (e->health <= 0) {
                    score += e->scoreValue;
                }
            }
        }

        if (e->health > 0 && CheckCollisionRecs(e->hitBox, player.hitBox)) {
            player.health -= e->damage;
            e->health = 0;
        }
    }
}


inline void entityHandler::append(Texture2D const& tex, raylib::Vector2 const& pos, float speed, int damage, int health, std::string const& moveType, int scoreVal, spriteSize size)
{
    if (enemies.size() < maxSize) {
        enemies.push_back(std::make_unique<Enemy>(tex, pos, speed, damage, health, moveType, scoreVal, size));
    }
}


inline void entityHandler::update()
{
    for (auto& e : enemies) {
        e->update();
    }
    std::erase_if(enemies, [](const std::unique_ptr<Enemy>& e) {
        return (e->isDying && e->deathTimer >= e->deathDuration) || e->entityPos.y > virtualResolutions::VIRTUAL_HEIGHT + 100.0f;
        });
}



inline void entityHandler::Draw()
{
    for (auto& e : enemies) {
        e->Draw();
        DrawText(e->moveType.c_str(), (int)e->entityPos.x, (int)e->entityPos.y - 25, 20, YELLOW); // Debug
    }
}
