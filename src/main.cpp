
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <cstdlib>
#include <ctime>

using namespace geode::prelude;

class $modify(EpicLayoutEditor, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto menu = CCMenu::create();
        menu->setID("epic-layout-menu"_spr);
        menu->setPosition({120.f, 45.f});

        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create(
                "EPIC GENERATE",
                "goldFont.fnt",
                "GJ_button_01.png",
                0.8f
            ),
            this,
            menu_selector(EpicLayoutEditor::generateEpic)
        );

        menu->addChild(button);
        this->addChild(menu, 999);

        return true;
    }

    void generateEpic(CCObject*) {
        std::srand(static_cast<unsigned>(std::time(nullptr)));

        float x = 300.f;
        float y = 105.f;
        int objects = 0;

        for (int i = 0; i < 40; i++) {
            int pattern = std::rand() % 5;

            switch (pattern) {
                case 0:
                    if (this->createObject(8, {x, y}))
                        objects++;
                    break;

                case 1:
                    if (this->createObject(1, {x, y + 30.f}))
                        objects++;
                    break;

                case 2:
                    if (this->createObject(8, {x, y}))
                        objects++;
                    if (this->createObject(8, {x + 30.f, y}))
                        objects++;
                    break;

                case 3:
                    if (this->createObject(1, {x, y}))
                        objects++;
                    break;

                case 4:
                    if (this->createObject(8, {x + 30.f, y}))
                        objects++;
                    break;
            }

            x += 90.f;
        }

        FLAlertLayer::create(
            "EPIC GENERATOR",
            fmt::format(
                "¡Sección generada!\nObjetos colocados: {}",
                objects
            ).c_str(),
            "OK"
        )->show();
    }
};
