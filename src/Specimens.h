// عينات الأرشيف: مخلوقات منحوتة داخل اللعبة نفسها، تُستعمل كأي مجسم آخر بأسمائها.
#pragma once
#include "World.h"

void addSpecimens(World& w);
Mesh3 fungusCap();      // قبعة الفطر الناتئة من ظهر الوحش
Mesh3 fungusStem();
void addAnimals(World& w);        // نماذج الجناح السادس
void addWorms(World& w);          // نماذج الجناح السابع
void addArthropods(World& w);     // نماذج الجناح الثامن والأستاذ
void addFungi(World& w);          // نماذج الجناح الخامس
void addProtists(World& w);      // نماذج الجناح الرابع
void addMicrobes(World& w);      // نماذج الجناح الثالث
