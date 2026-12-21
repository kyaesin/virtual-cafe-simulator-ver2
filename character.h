#ifndef CHARACTER_H
#define CHARACTER_H
#include "raylib.h"

//
enum class CharacterDirection {
    IDLE,
    FRONT,
    BACK,
    SIDE
};

class Character {
public:
    Character();
    explicit Character(int characterIndex);

    void Load();
    void Unload();
    bool IsLoaded() const;

    void Init(Rectangle bounds);
    void Update(float groundY);
    void Update(float groundY, Image barrierMask, int screenWidth, int screenHeight);
    void SetGroundLimit(float groundY);

    int GetIndex() const;
    const char* GetName() const;
    Texture2D GetTexture(CharacterDirection direction) const;
    Texture2D GetCurrentTexture() const;
    Rectangle GetSourceFrame() const;
    Rectangle GetBounds() const;
    float GetPlayerX() const;
    float GetPlayerY() const;
    int GetFrameWidth() const;
    int GetFrameHeight() const;
    int GetFramesPerRow() const;
    static int RandomIndex();

private:
    int index;
    Texture2D idleTexture;
    Texture2D frontTexture;
    Texture2D backTexture;
    Texture2D sideTexture;
    Rectangle bounds;
    Vector2 velocity;
    CharacterDirection direction;
    float facing;
    int animationFrame;
    float animationDuration;

    void UpdateAnimation();
};

#endif
