#include <iostream>
#include "assets.h"
#include <vector>
using namespace std;
/**
inside we have our music files, and fonts
*/
Font cafeFont;

void LoadFontAsset(){
    cafeFont = LoadFont("static/PlayfairDisplay-Bold.ttf");
}

void UnloadFontAsset()
{
    UnloadFont(cafeFont);
}

vector<Music> cafeMusic;

void LoadMusicAssets()
{
    cafeMusic.push_back(LoadMusicStream("Music/01. Beat Eater.mp3"));
    cafeMusic.push_back(LoadMusicStream("Music/2-13. Romeo & Cinderella.mp3"));
    cafeMusic.push_back(LoadMusicStream("Music/05. Miracle Paint.mp3"));
    cafeMusic.push_back(LoadMusicStream("Music/10. Bitter Choco Decoration.mp3"));
    cafeMusic.push_back(LoadMusicStream("Music/Quite Like You - The Soundlings.mp3"));
    cafeMusic.push_back(LoadMusicStream("Music/Statesboro Blues - The Soundlings.mp3"));
}


void UnloadMusicAssets()
{
    for (int i = 0; i < cafeMusic.size(); i++)
    {
        UnloadMusicStream(cafeMusic.at(i));
    }
    cafeMusic.clear();
}