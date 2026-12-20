// typedef struct TextureCollection {
//     Texture2D texture;
//     Vector2 position;
// } TextureCollection;

// typedef enum AnimationType {
//   REPEATING = 1,
//   ONESHOT = 2,
// } AnimationType;

// typedef enum Direction {
//   // used to flip the width component of a sprite's source rectangle, hence the
//   // -1
//   LEFT = -1,
//   RIGHT = 1,
// } Direction;

// typedef struct Sprite {
//   Texture2D texture;
//   Rectangle dust_rect;
//   Vector2 vel;
// } Sprite;

// void move_player(Sprite *player) {
//   player->vel.x = 0.0;
//   player->vel.y = 0.0;
//   if (IsKeyDown(KEY_D))
//   {
//     player->vel.x = 100.0;
//   }
//   if (IsKeyDown(KEY_A))
//   {
//     player->vel.x = -100.0;
//   }

//   if (IsKeyDown(KEY_W))
//   {
//     player->vel.y = -100.0;
//   }

//   if (IsKeyDown(KEY_S))
//   {
//     player->vel.y = 100.0;
//   }

// //   if(IsKeyPressed(KEY_SPACE)) {
// //     player->vel.y = -300.0;
// //   }
// }

// // void apply_gravity(Sprite* sprite) {
// //     sprite->vel.y += 5.0;
// //   if(sprite->vel.y > 200.0) {
// //     sprite->vel.y = 200.0;
// //   }
// // }
// ////// animation 
// void apply_velocity(Sprite* sprite) {
//   sprite->dust_rect.x += sprite->vel.x * GetFrameTime();
//   sprite->dust_rect.y += sprite->vel.y * GetFrameTime();
// }
// // the range domain of the animation if [first, last], inclusive on both ends
// typedef struct Animation {
//   // the index of the first frame
//   int first;
//   // the index of the last frame
//   int last;
//   // the current frame index
//   int cur;
//   // how far we jump when going to the next frame. For a normal, sequential
//   // anim, this is 1
//   int step;

//   // how long each frame lasts
//   float speed;
//   // how much time is left on the current frame
//   float duration_left;

//   AnimationType type;
// } Animation;

// constexpr int CHARACTER_FRAME_WIDTH = 184;
// constexpr int CHARACTER_FRAME_HEIGHT = 189;
// constexpr int CHARACTER_FRAMES_PER_ROW = 4;

// void animation_update(Animation *self) {
//   float dt = GetFrameTime();
//   self->duration_left -= dt;

//   if (self->duration_left <= 0.0) {
//     // go to the next frame and reset the state of the animation
//     self->duration_left = self->speed;
//     self->cur += self->step;

//     // CHALLENGE: find a way to turn these two if statements into one
//     // (hint. use the value of step in the if statement?)
//     if (self->cur > self->last) {
//       // handle reaching the end of the animation going forwards
//       switch (self->type) {
//       case REPEATING:
//         self->cur = self->first;
//         break;
//       case ONESHOT:
//         self->cur = self->last;
//         break;
//       }
//     } else if (self->cur < self->first) {
//       // handle reaching the end (which is the beginning) of an animation going
//       // backwards
//       switch (self->type) {
//       case REPEATING:
//         self->cur = self->last;
//         break;
//       case ONESHOT:
//         self->cur = self->first;
//         break;
//       }
//     }
//   }
// }

// Rectangle animation_frame(Animation *self, int num_frames_per_row) {
//   // memorize this! Converting from index -> coord and vice versa is extremely
//   // common in game development For example, Minecraft stores a chunk in a 1D
//   // array. The coordinates are retrieved using this method (with a third
//   // dimension of course).
//   int x = (self->cur % num_frames_per_row) * CHARACTER_FRAME_WIDTH;
//   int y = (self->cur / num_frames_per_row) * CHARACTER_FRAME_HEIGHT;

//   return (Rectangle){
//       .x = (float)x,
//       .y = (float)y,
//       .width = (float)CHARACTER_FRAME_WIDTH,
//       .height = (float)CHARACTER_FRAME_HEIGHT};
// }