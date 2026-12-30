#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <alphalaneous.editortab_api/API.hpp>

#include <algorithm>
#include <random>
#include <vector>

using namespace geode::prelude;

class $modify(RandomTabUI, EditorUI) {
    struct Fields {
        std::vector<int> pool;                     // IDs de todas las pestañas
        std::vector<int> chosen;                   // IDs elegidos al azar
        std::vector<Ref<CreateMenuItem>> buttons;  // botones visibles
        CCNode* panel = nullptr;
        CCMenu* objects = nullptr;
        int page = 0;
        bool active = false;
        std::mt19937 rng{std::random_device{}()};
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        this->collectPool();
        this->createPanel();

        auto mode = alpha::editor_tabs::getMode(alpha::editor_tabs::Build);
        auto node = alpha::editor_tabs::EditorTab::create();
        auto icon = CCLabelBMFont::create("?", "bigFont.fnt");
        icon->setScale(0.5f);
        auto tab = mode->createTab("random"_spr, node, icon);

        node->addEventListener(
            alpha::editor_tabs::Tab::SwitchTabEvent(tab),
            [this](bool show) {
                m_fields->active = show;
                m_fields->panel->setVisible(show);
                // Si cambió la cantidad en las opciones, se vuelve a sortear
                if (show && static_cast<int>(m_fields->chosen.size()) != this->wantedCount()) {
                    this->shuffleObjects();
                }
            }
        );

        this->shuffleObjects();
        return true;
    }

    // Lee los botones que el juego ya creó en las demás pestañas
    void collectPool() {
        auto& pool = m_fields->pool;
        for (auto obj : CCArrayExt<CCObject*>(m_createButtonArray)) {
            auto item = typeinfo_cast<CreateMenuItem*>(obj);
            // Los IDs <= 0 son objetos personalizados
            if (!item || item->m_objectID <= 0) continue;
            if (std::find(pool.begin(), pool.end(), item->m_objectID) == pool.end()) {
                pool.push_back(item->m_objectID);
            }
        }
    }

    int wantedCount() {
        auto setting = Mod::get()->getSettingValue<int64_t>("object-count");
        return std::min<int>(static_cast<int>(setting), static_cast<int>(m_fields->pool.size()));
    }

    void createPanel() {
        auto win = CCDirector::get()->getWinSize();

        auto panel = CCNode::create();
        panel->setPosition({win.width / 2, m_toolbarHeight / 2});
        panel->setVisible(false);
        panel->setID("random-panel"_spr);
        this->addChild(panel, 10);
        m_fields->panel = panel;

        auto objects = CCMenu::create();
        objects->setPosition({0.f, 0.f});
        panel->addChild(objects);
        m_fields->objects = objects;

        auto controls = CCMenu::create();
        controls->setPosition({0.f, 0.f});
        panel->addChild(controls);

        float half = this->gridHalfWidth();

        auto addControl = [&](char const* frame, float scale, bool flip, CCPoint pos, auto callback) {
            auto sprite = CCSprite::createWithSpriteFrameName(frame);
            sprite->setScale(scale);
            sprite->setFlipX(flip);
            auto button = CCMenuItemExt::createSpriteExtra(sprite, callback);
            button->setPosition(pos);
            controls->addChild(button);
        };

        addControl("GJ_arrow_01_001.png", 0.4f, false, {-half - 12.f, 0.f},
            [this](CCMenuItemSpriteExtra*) { this->changePage(-1); });
        addControl("GJ_arrow_01_001.png", 0.4f, true, {half + 12.f, 0.f},
            [this](CCMenuItemSpriteExtra*) { this->changePage(1); });
        // Botón para cambiar los objetos
        addControl("GJ_updateBtn_001.png", 0.5f, false, {half + 42.f, 0.f},
            [this](CCMenuItemSpriteExtra*) { this->shuffleObjects(); });
    }

    int columns() {
        float width = CCDirector::get()->getWinSize().width - 300.f;
        return std::clamp(static_cast<int>(width / 42.f), 4, 10);
    }

    float gridHalfWidth() {
        return this->columns() * 42.f / 2.f;
    }

    void shuffleObjects() {
        auto ids = m_fields->pool;
        std::shuffle(ids.begin(), ids.end(), m_fields->rng);
        ids.resize(this->wantedCount());
        m_fields->chosen = ids;
        m_fields->page = 0;
        this->showPage();
    }

    void changePage(int step) {
        int perPage = this->columns() * 2;
        int total = static_cast<int>(m_fields->chosen.size());
        int pages = std::max(1, (total + perPage - 1) / perPage);
        m_fields->page = (m_fields->page + step + pages) % pages;
        this->showPage();
    }

    void showPage() {
        // Quitar los botones anteriores también de la lista del juego
        for (auto& button : m_fields->buttons) {
            m_createButtonArray->removeObject(button);
        }
        m_fields->buttons.clear();
        m_fields->objects->removeAllChildren();

        int cols = this->columns();
        int start = m_fields->page * cols * 2;
        int end = std::min<int>(start + cols * 2, m_fields->chosen.size());

        for (int i = start; i < end; i++) {
            auto button = this->getCreateBtn(m_fields->chosen[i], 4);
            if (!button) continue;
            // Necesario para que se marque el objeto seleccionado
            if (!m_createButtonArray->containsObject(button)) {
                m_createButtonArray->addObject(button);
            }
            int index = i - start;
            button->setPosition({
                -this->gridHalfWidth() + 21.f + (index % cols) * 42.f,
                index / cols == 0 ? 21.f : -21.f
            });
            m_fields->objects->addChild(button);
            m_fields->buttons.push_back(button);
        }
        this->updateCreateMenu(false);
    }

    // Ocultar el panel al salir del modo construir o al probar el nivel
    void toggleMode(CCObject* sender) {
        EditorUI::toggleMode(sender);
        if (auto panel = m_fields->panel) {
            panel->setVisible(m_fields->active && m_selectedMode == 2);
        }
    }

    void showUI(bool show) {
        EditorUI::showUI(show);
        if (auto panel = m_fields->panel) {
            panel->setVisible(show && m_fields->active && m_selectedMode == 2);
        }
    }
};
