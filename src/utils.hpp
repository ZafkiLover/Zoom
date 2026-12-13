#pragma once

#include <Geode/Geode.hpp>
using namespace geode::prelude;

CCSize getScreenSize();
void clampPlayLayerPos(CCNode* playLayer);
void zoomPlayLayer(CCNode* playLayer, float zoom, CCPoint screenAnchor);
float clamp(float d, float min, float max);

// Finds the PlayLayer / PauseLayer of the current scene.
// First by node ID, then by type, so the mod keeps working if a GD update changes the IDs.
CCNode* getPlayLayerNode();
CCNode* getPauseLayerNode();