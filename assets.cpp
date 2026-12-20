#include <iostream>
#include "assets.h"
#include <vector>
using namespace std;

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
    cafeMusic.push_back(LoadMusicStream("Music/And That's The Way It Goes - Chris von Sneidern.mp3"));
    cafeMusic.push_back(LoadMusicStream("Music/Gold Dust Dreams - Chris von Sneidern.mp3"));
    cafeMusic.push_back(LoadMusicStream("Music/Hesitation Blues - The Soundlings.mp3"));
    cafeMusic.push_back(LoadMusicStream("Music/I Dance Alone - Spitshine feat. Josh Lamkin.mp3"));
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