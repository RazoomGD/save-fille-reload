#include <Geode/Geode.hpp>

using namespace geode::prelude;

#include <Geode/modify/LevelBrowserLayer.hpp>

class $modify(MyLevelBrowserLayer, LevelBrowserLayer) {
	bool init(GJSearchObject* p0) {
		if (!LevelBrowserLayer::init(p0)) return false;

		auto menu = getChildByID("bottom-left-menu");
		if (!menu) return true;
		
		// reload button
		auto reloadBtnText = CCLabelBMFont::create("LOAD", "bigFont.fnt");
		auto reloadBtnSpr = CircleButtonSprite::create(reloadBtnText);
		reloadBtnSpr->setScale(0.575f);
		auto reloadButton = CCMenuItemSpriteExtra::create(
			reloadBtnSpr, this, menu_selector(MyLevelBrowserLayer::onReloadButton)
		);

		// save button
		auto saveBtnText = CCLabelBMFont::create("SAVE", "bigFont.fnt");
		auto saveBtnSpr = CircleButtonSprite::create(saveBtnText);
		saveBtnSpr->setScale(0.575f);
		auto saveBtn = CCMenuItemSpriteExtra::create(
			saveBtnSpr, this, menu_selector(MyLevelBrowserLayer::onSaveButton)
		);

		reloadBtnText->setScale(0.4f); // fix ugly
		saveBtnText->setScale(0.4f);

		// update menu
		menu->setContentHeight(menu->getContentHeight() + 40);
		menu->setPositionY(menu->getPositionY() + 20);

		menu->addChild(reloadButton);
		menu->addChild(saveBtn);
		menu->updateLayout();

		return true;
	}


	void onSaveButton(CCObject*) {
		auto llm = LocalLevelManager::get();
		llm->save(false);
	}

	
	void onReloadButton(CCObject*) {

		auto llm = LocalLevelManager::get();
		llm->m_localLevels->removeAllObjects();
		llm->m_localLists->removeAllObjects();
		llm->loadDataFromFile("CCLocalLevels.dat");

		auto scene = CCScene::create();
		auto layer = LevelBrowserLayer::create(
			GJSearchObject::create(SearchType::MyLevels)
		);
		scene->addChild(layer);
		CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(.5f, scene));
	}
};

