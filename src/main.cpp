#include "App.h"
#include "SettingsManager.h"

int main() {
    SettingsManager::getInstance().load();
    SettingsManager::getInstance().applyTheme();

    App app;
    return app.run();
}