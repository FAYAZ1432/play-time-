// نقطة البداية: النافذة ومكان الملفات والحلقة الرئيسية.
#include <algorithm>
#include <cstring>
#include <memory>
#include <raylib.h>
#include "Game.h"
#include "SelfTest.h"

// مجلد assets بجانب البرنامج أو فوقه (عند التشغيل من مجلد build)
static std::string findAssets() {
    const std::string app = GetApplicationDirectory();
    for (const std::string& p : {app + "assets", app + "../assets", std::string("assets")})
        if (DirectoryExists(p.c_str())) return p;
    return "";
}

int main(int argc, char** argv) {
    const bool test = argc >= 3 && !strcmp(argv[1], "--selftest");
    SetTraceLogLevel(LOG_WARNING);
    SetConfigFlags(test ? FLAG_WINDOW_HIDDEN : FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1280, 720, "معمل الأحياء الحيوية");
    if (!IsWindowReady()) return 1;
    SetWindowMinSize(800, 450);
    SetExitKey(KEY_NULL);  // Esc للإيقاف المؤقت لا للخروج
    if (!test) {
        BeginDrawing();  // إطار أسود أول حتى لا تظهر نافذة فارغة أثناء التحميل
        ClearBackground(BLACK);
        EndDrawing();
    }

    const std::string assets = findAssets();
    auto game = std::make_unique<Game>();
    game->automated = test;
    if (assets.empty() || !game->load(assets, test)) {
        TraceLog(LOG_ERROR, "ملفات اللعبة (assets) ناقصة");
        CloseWindow();
        return 1;
    }

    int code = 0;
    if (test) {
        code = runSelfTest(*game, argv[2], argc > 3 ? atoi(argv[3]) : 1);
    } else {
        while (!WindowShouldClose() && !game->quit) {
            BeginDrawing();
            // نحد طول الإطار حتى لا يقفز اللاعب بعد توقف مفاجئ
            game->frame(game->readInput(), std::min(GetFrameTime(), 0.05f));
            EndDrawing();
        }
    }
    game->unload();
    CloseWindow();
    return code;
}
