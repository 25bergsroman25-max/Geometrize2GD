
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
        EditorUI::createMoveMenu();

        if (!m_editButtonBar) {
            log::error("Geometrize2GD: m_editButtonBar is null");
            return;
        }

        if (!m_editButtonBar->m_buttonArray) {
            log::error("Geometrize2GD: m_buttonArray is null");
            return;
        }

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

        m_editButtonBar->m_buttonArray->addObject(btn);

        auto* gm = GameManager::sharedState();

        if (!gm) {
            log::error("Geometrize2GD: GameManager is null");
            return;
        }

        auto rows = gm->getIntGameVariable("0049");
        auto columns = gm->getIntGameVariable("0050");

        m_editButtonBar->reloadItems(rows, columns);
    }
};

