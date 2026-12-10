#include <Geode/Geode.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <Geode/modify/TextArea.hpp>
#include "translations.hpp"

using namespace geode::prelude;

static void applyTranslation(CCLabelBMFont* label, const char* originalStr) {
    if (!label || !originalStr) return;
    auto it = translations.find(originalStr);
    if (it != translations.end()) {
        float oldWidth = label->getContentSize().width * label->getScaleX();
        label->setFntFile("rusFont.fnt"_spr);
        label->setString(it->second.c_str());

        if (oldWidth > 10.0f) {
            float newWidth = label->getContentSize().width * label->getScaleX();
            if (newWidth > oldWidth * 1.15f) {
                label->limitLabelWidth(oldWidth * 1.15f, label->getScaleX(), 0.2f);
            }
        }
    }
}

class $modify(RusLabel, CCLabelBMFont) {
    static CCLabelBMFont* create(const char* str, const char* fntFile) {
        auto label = CCLabelBMFont::create(str, fntFile);
        applyTranslation(label, str);
        return label;
    }

    void setString(const char* newString) {
        CCLabelBMFont::setString(newString);
        applyTranslation(this, newString);
    }
};

class $modify(RusTextArea, TextArea) {
    static TextArea* create(gd::string str, char const* font, float scale, float width, CCPoint anchor, float lineHeight, bool disableColor) {
        auto it = translations.find(std::string(str));
        if (it != translations.end()) {
            return TextArea::create(it->second, "rusFont.fnt"_spr, scale, width, anchor, lineHeight, disableColor);
        }
        return TextArea::create(str, font, scale, width, anchor, lineHeight, disableColor);
    }

    void setString(gd::string newString) {
        auto it = translations.find(std::string(newString));
        if (it != translations.end()) {
            this->m_fontFile = "rusFont.fnt"_spr;
            TextArea::setString(it->second);
            return;
        }
        TextArea::setString(newString);
    }
};
 э
