
#include "../layers/ImportPopup.h"

#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/EditButtonBar.hpp>
#include <Geode/binding/GameManager.hpp>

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

    void createMoveMenu() {
        // Create original editor menu first
        EditorUI::createMoveMenu();

        // Check EditButtonBar
        auto* buttonBar = m_editButtonBar;

        if (!buttonBar) {
            log::error("Geometrize2GD: EditButtonBar is null");
            return;
        }

        // Check button array
        auto* buttonArray = buttonBar->m_buttonArray;

        if (!buttonArray) {
            log::error("Geometrize2GD: Button array is null");
            return;
        }

        // Get grid dimensions
        auto* gm = GameManager::sharedState();

        if (!gm) {
            log::error("Geometrize2GD: GameManager is null");
            return;
        }

        int rows = gm->getIntGameVariable("0049");
        int columns = gm->getIntGameVariable("0050");

        // Prevent invalid grid dimensions
        if (rows <= 0 || columns <= 0) {
            log::error(
                "Geometrize2GD: Invalid EditButtonBar dimensions: {}x{}",
                rows,
                columns
            );
            return;
        }

        // Create Geometrize2GD button
        auto* btn = this->getSpriteButton(
            "geometrize2gd.png"_spr,
            menu_selector(MyEditorUI::onImgToGD),
            nullptr,
            0.9f
        );

        if (!btn) {
            log::error("Geometrize2GD: Failed to create button");
            return;
        }

        // Add button to the existing array
        buttonArray->addObject(btn);

        // Rebuild EditButtonBar
        buttonBar->reloadItems(rows, columns);

        log::info("Geometrize2GD: EditButtonBar successfully rebuilt");
    }
};
