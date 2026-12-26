
#include "../layers/ImportPopup.h"

#include <Geode/Geode.hpp>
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

        auto* sprite = "geometrize2gd.png"_spr;

        if (!sprite) {
            log::error("Geometrize2GD: Sprite not found");
            return true;
        }

        auto* button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(MyEditorUI::onImgToGD)
        );

        if (!button) {
            log::error("Geometrize2GD: Button creation failed");
            return true;
        }

        auto* menu = CCMenu::create();
        if (!menu) {
            return true;
        }

        menu->addChild(button);
        menu->setPosition({ 45.f, 30.f });
        this->addChild(menu);

        log::info("Geometrize2GD: Button added");

        return true;
    }
};

