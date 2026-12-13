#include "../layers/ImportPopup.h"

#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <alphalaneous.editortab_api/API.hpp>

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

        auto editMode =
            alpha::editor_tabs::getMode(alpha::editor_tabs::Edit);

        if (!editMode) {
            log::error("Geometrize2GD: Edit mode not found");
            return true;
        }

        auto editTab = editMode->getTab("edit");

        if (!editTab) {
            log::error("Geometrize2GD: Edit tab not found");
            return true;
        }

        auto* sprite = "geometrize2gd.png"_spr;

        if (!sprite) {
            log::error("Geometrize2GD: Sprite not found");
            return true;
        }

        auto* button = alpha::editor_tabs::createEditButton(
            sprite,
            1,
            [this](CCMenuItemSpriteExtra*) {
                this->onImgToGD(nullptr);
            }
        );

        if (!button) {
            log::error("Geometrize2GD: Button creation failed");
            return true;
        }

        editTab->getNode()->addItem(button);

        log::info("Geometrize2GD: Button added to EDIT tab");

        return true;
    }
};


