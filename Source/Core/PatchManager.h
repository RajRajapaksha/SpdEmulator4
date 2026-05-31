#pragma once
#include "AppState.h"

class PatchManager
{
public:
    static void loadPatch (AppState* appState, int patchIndex);
    static void savePatch (AppState* appState, int patchIndex);
};
