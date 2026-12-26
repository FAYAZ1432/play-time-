#pragma once
#include <string>
class Game;
// يلعب الجناح الأول كاملًا آليًا، ويحفظ لقطات في المجلد، ويرجع عدد الأخطاء.
int runSelfTest(Game& game, const std::string& dir, int from = 1);   // 2 يبدأ من الجناح الثاني
