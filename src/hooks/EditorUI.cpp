
#include "../layers/ImportPopup.h"

#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {

    void onImgToGD(CCObject*) {
        auto selectedObjs =
            CCArrayExt<GameObject*>(this->getSelectedObjects());

        if (selectedObjs.size() != 1) {
            FLAlertLayer::create(
                "Info",
                "You have to choose <cg>exactly one</c> object to be the down-left corner of the image!",
                "OK"
            )->show();
            return;
        }

        auto* importPopup =
            ImportPopup::create(selectedObjs[0]->getPosition());

        if (!importPopup) {
            log::error("Geometrize2GD: Failed to create ImportPopup");
            return;
        }

        auto* scene = CCScene::get();

        if (!scene) {
            log::error("Geometrize2GD: Current scene is null");
            return;
        }

        scene->addChild(importPopup);
    }

    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) {
            return false;
        }

        auto* button = this->getSpriteButton(
            "geometrize2gd.png"_spr,
            menu_selector(MyEditorUI::onImgToGD),
            nullptr,
            0.9f
        );

        if (!button) {
            log::error("Geometrize2GD: Failed to create button");
            return true;
        }

        auto* menu = CCMenu::create();

        if (!menu) {
            log::error("Geometrize2GD: Failed to create menu");
            return true;
        }

        menu->addChild(button);

        menu->setContentSize({50.f, 50.f});
        button->setPosition({25.f, 25.f});

        auto winSize = CCDirector::get()->getWinSize();

        menu->setPosition({
            winSize.width - 50.f,
            winSize.height / 2.f
        });

        this->addChild(menu, 100);

        log::info("Geometrize2GD: Button created");

        return true;
    }
};


