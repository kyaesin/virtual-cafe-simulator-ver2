#include "character.h"
#include <cstdlib>
#include <ctime>

static const char* CHARACTER_NAMES[4] = {
    "Mina",
    "Aki",
    "Sora",
    "Kai"
};

static const char* CHARACTER_FOLDERS[4] = {
    "sprite",
    "sprite2",
    "sprite3",
    "sprite4"
};

static const char* CHARACTER_PREFIXES[4] = {
    "girlpixel",
    "sprite2",
    "sprite3",
    "sprite4"
};

struct CharacterFrameInfo {
    int width;
    int height;
    int framesPerRow;
};

static const CharacterFrameInfo CHARACTER_FRAME_INFO[4] = {
    {184, 189, 4},
    {184, 189, 4},
    {184, 183, 4},
    {216, 290, 4}
};

static bool HitsBarrier(const Rectangle& bounds, const Image& barrierMask,
                        int screenWidth, int screenHeight) {
    if (barrierMask.data == nullptr || screenWidth <= 0 || screenHeight <= 0) {
        return false;
    }

    Rectangle feet = {
        bounds.x + bounds.width * 0.25f,
        bounds.y + bounds.height * 0.72f,
        bounds.width * 0.50f,
        bounds.height * 0.28f
    };

    for (float y = feet.y; y < feet.y + feet.height; y += 8.0f) {
        for (float x = feet.x; x < feet.x + feet.width; x += 8.0f) {
            int imageX = (int)((x / (float)screenWidth) * barrierMask.width);
            int imageY = (int)((y / (float)screenHeight) * barrierMask.height);

            if (imageX >= 0 && imageX < barrierMask.width &&
                imageY >= 0 && imageY < barrierMask.height) {
                Color pixel = GetImageColor(barrierMask, imageX, imageY);
                if (pixel.a > 20) {
                    return true;
                }
            }
        }
    }

    return false;
}

Character::Character()
    : index(-1),
      idleTexture{},
      frontTexture{},
      backTexture{},
      sideTexture{},
      bounds{},
      velocity{},
      direction(CharacterDirection::IDLE),
      facing(-1.0f),
      animationFrame(0),
      animationDuration(0.1f) {}

Character::Character(int characterIndex)
    : Character() {
    index = (characterIndex >= 0 && characterIndex < 4) ? characterIndex : -1;
}

void Character::Load() {
    if (index < 0) return;

    const char* folder = CHARACTER_FOLDERS[index];
    const char* prefix = CHARACTER_PREFIXES[index];

    idleTexture = LoadTexture(TextFormat("%s/%s-idle.png", folder, prefix));
    frontTexture = LoadTexture(TextFormat("%s/%s-front.png", folder, prefix));
    backTexture = LoadTexture(TextFormat("%s/%s-back.png", folder, prefix));
    sideTexture = LoadTexture(TextFormat("%s/%s-side.png", folder, prefix));
}

void Character::Unload() {
    if (idleTexture.id != 0) UnloadTexture(idleTexture);
    if (frontTexture.id != 0) UnloadTexture(frontTexture);
    if (backTexture.id != 0) UnloadTexture(backTexture);
    if (sideTexture.id != 0) UnloadTexture(sideTexture);

    idleTexture = {};
    frontTexture = {};
    backTexture = {};
    sideTexture = {};
}

bool Character::IsLoaded() const {
    return idleTexture.id != 0 &&
           frontTexture.id != 0 &&
           backTexture.id != 0 &&
           sideTexture.id != 0;
}

void Character::Init(Rectangle characterBounds) {
    bounds = characterBounds;
}

void Character::Update(float groundY) {
    velocity = {0.0f, 0.0f};

    if (IsKeyDown(KEY_D)) {
        velocity.x = 100.0f;
        facing = 1.0f;
        direction = CharacterDirection::SIDE;
    }
    if (IsKeyDown(KEY_A)) {
        velocity.x = -100.0f;
        facing = -1.0f;
        direction = CharacterDirection::SIDE;
    }
    if (IsKeyDown(KEY_W)) {
        velocity.y = -100.0f;
        direction = CharacterDirection::BACK;
    }
    if (IsKeyDown(KEY_S)) {
        velocity.y = 100.0f;
        direction = CharacterDirection::FRONT;
    }
    if (!IsKeyDown(KEY_W) && !IsKeyDown(KEY_A) &&
        !IsKeyDown(KEY_S) && !IsKeyDown(KEY_D)) {
        direction = CharacterDirection::IDLE;
    }

    float dt = GetFrameTime();
    bounds.x += velocity.x * dt;
    bounds.y += velocity.y * dt;
    SetGroundLimit(groundY);

    UpdateAnimation();
}

void Character::Update(float groundY, Image barrierMask,
                       int screenWidth, int screenHeight) {
    Rectangle previousBounds = bounds;

    Update(groundY);

    if (HitsBarrier(bounds, barrierMask, screenWidth, screenHeight)) {
        bounds = previousBounds;
    }
}

void Character::SetGroundLimit(float groundY) {
    if (bounds.y > groundY - bounds.height) {
        bounds.y = groundY - bounds.height;
    }
}

void Character::UpdateAnimation() {
    animationDuration -= GetFrameTime();
    if (animationDuration <= 0.0f) {
        animationDuration = 0.1f;
        animationFrame = (animationFrame + 1) % GetFramesPerRow();
    }
}

int Character::GetIndex() const {
    return index;
}

const char* Character::GetName() const {
    return index >= 0 ? CHARACTER_NAMES[index] : "Random";
}

Texture2D Character::GetTexture(CharacterDirection requestedDirection) const {
    switch (requestedDirection) {
        case CharacterDirection::FRONT: return frontTexture;
        case CharacterDirection::BACK: return backTexture;
        case CharacterDirection::SIDE: return sideTexture;
        case CharacterDirection::IDLE:
        default: return idleTexture;
    }
}

Texture2D Character::GetCurrentTexture() const {
    return GetTexture(direction);
}

Rectangle Character::GetSourceFrame() const {
    Rectangle frame = {
        (float)(animationFrame % GetFramesPerRow()) * GetFrameWidth(),
        (float)(animationFrame / GetFramesPerRow()) * GetFrameHeight(),
        (float)GetFrameWidth(),
        (float)GetFrameHeight()
    };

    if (direction == CharacterDirection::SIDE) {
        frame.width *= facing;
    }
    return frame;
}

Rectangle Character::GetBounds() const {
    return bounds;
}

float Character::GetPlayerX() const {
    return bounds.x + bounds.width * 0.5f;
}

float Character::GetPlayerY() const {
    return bounds.y + bounds.height * 0.75f;
}

int Character::GetFrameWidth() const {
    return index >= 0 ? CHARACTER_FRAME_INFO[index].width : 0;
}

int Character::GetFrameHeight() const {
    return index >= 0 ? CHARACTER_FRAME_INFO[index].height : 0;
}

int Character::GetFramesPerRow() const {
    return index >= 0 ? CHARACTER_FRAME_INFO[index].framesPerRow : 1;
}

int Character::RandomIndex() {
    srand(time(0));
    return rand() % 4;
}
