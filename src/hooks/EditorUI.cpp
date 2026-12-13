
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
            log::error(
                "Geometrize2GD: Failed to create ImportPopup"
            );
            return;
        }

        auto* scene = CCScene::get();

        if (!scene) {
            log::error(
                "Geometrize2GD: Current scene is null"
            );
            return;
        }

        scene->addChild(importPopup);
    }
};

