#ifndef ASSETS_H
#define ASSETS_H
#include <vector>
#include "raylib.h"
using namespace std;
/**
defined our own colors
*/

// Color Palette

    const Color CREAM = {232,220,200,255};
    const Color LATTE = { 166, 124, 99, 255 };
    const Color SAGE = { 107, 112, 92, 255 };
    const Color ESPRESSO = { 74, 64, 58, 255 };
    const Color DARKEST_BROWN = {45, 11, 1, 255};
    const Color DARK_CREAM = {245, 235, 220, 255};
    const Color TAN = {225, 192, 130, 255};
    const Color LIGHT_BLACK = {0, 0, 0, 100};
    /* Made this color palatte with the help of chatgpt
    Question asked:  make me a coffee theme color palatte
    It generated:
    const Color CREAM = { 232, 220, 200, 255 };
    const Color LATTE = { 166, 124, 99, 255 };
    const Color SAGE = { 107, 112, 92, 255 };
    const Color ESPRESSO = { 74, 64, 58, 255 };
    */
    /*Used chatgpt to understand how to use external font
    question asked: how to get external font using raylib
    generated answer: 
    // Font
    extern Font cafeFont;
    // Asset functions
    void LoadAssets();
    void UnloadAssets();
    
    */

    extern Font cafeFont;
    void LoadFontAsset();
    void UnloadFontAsset();

    extern vector<Music> cafeMusic;
    /*
    Asked Chatgpt: How to add music using raylib function and where can I find free music in summary
    Generated answer: 
    . Finding the right Raylib functions: We identify the music-related functions you need:
    - LoadMusicStream() — loads an audio file.
    - PlayMusicStream() — starts playing the music.
    - PauseMusicStream() — pauses it.
    - ResumeMusicStream() — continues paused music.
    - UpdateMusicStream() — keeps the music stream playing properly.
    - UnloadMusicStream() — frees the music when the game closes.
    2. Organizing the music files: You download six background tracks from the YouTube Audio Library and place them in your project's assets/music folder.
    
    */

    void LoadMusicAssets();
    void UnloadMusicAssets();

#endif