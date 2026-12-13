#include "utils.hpp"

#include <Geode/binding/PlayLayer.hpp>
#include <Geode/binding/PauseLayer.hpp>

using namespace geode::prelude;

void zoomPlayLayer(CCNode* playLayer, float delta, CCPoint screenAnchor) {
	if (!playLayer) return;

	CCSize contentSize = playLayer->getContentSize();
	CCPoint anchorPoint = ccp(
		screenAnchor.x - contentSize.width / 2,
		screenAnchor.y - contentSize.height / 2
	);

	float oldScale = playLayer->getScale();
	float newScale;

	if (delta < 0) {
		newScale = oldScale / (1 - delta);
	} else {
		newScale = oldScale * (1 + delta);
	}

	if (newScale < 1.0f) newScale = 1.0f;
	
	CCPoint deltaFromAnchorPrev = playLayer->getPosition() - anchorPoint;

	playLayer->setPosition(anchorPoint);
	playLayer->setScale(newScale);
	playLayer->setPosition(anchorPoint + deltaFromAnchorPrev * newScale / oldScale);
}

CCSize getScreenSize() {
	float screenTop = CCDirector::sharedDirector()->getScreenTop();
	float screenBottom = CCDirector::sharedDirector()->getScreenBottom();
	float screenLeft = CCDirector::sharedDirector()->getScreenLeft();
	float screenRight = CCDirector::sharedDirector()->getScreenRight();

	return CCSize{ screenRight - screenLeft, screenTop - screenBottom };
}

void clampPlayLayerPos(CCNode* playLayer) {
	if (!playLayer) return;

	CCPoint pos = playLayer->getPosition();
	CCSize screenSize = getScreenSize();
	CCSize contentSize = playLayer->getContentSize();

	float xLimit = (contentSize.width * playLayer->getScale() - screenSize.width) * 0.5f;
	float yLimit = (contentSize.height * playLayer->getScale() - screenSize.height) * 0.5f;

	pos.x = clamp(pos.x, -xLimit, xLimit);
	pos.y = clamp(pos.y, -yLimit, yLimit);

	playLayer->setPosition(pos);
}

float clamp(float d, float min, float max) {
	const float t = d < min ? min : d;
	return t > max ? max : t;
}

// Looks for a direct child of the scene by its type. Only live children of the current scene are touched.
template <class T>
static CCNode* findSceneChildByType(CCScene* scene) {
	CCObject* child = nullptr;
	CCARRAY_FOREACH(scene->getChildren(), child) {
		if (auto node = typeinfo_cast<T*>(child)) return node;
	}

	return nullptr;
}

CCNode* getPlayLayerNode() {
	auto scene = CCScene::get();
	if (!scene) return nullptr;

	if (auto node = scene->getChildByID("PlayLayer")) return node;
	return findSceneChildByType<PlayLayer>(scene);
}

CCNode* getPauseLayerNode() {
	auto scene = CCScene::get();
	if (!scene) return nullptr;

	if (auto node = scene->getChildByID("PauseLayer")) return node;
	return findSceneChildByType<PauseLayer>(scene);
}
