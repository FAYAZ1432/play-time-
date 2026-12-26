// تشكيل النص العربي: يحوّل النص من ترتيب الكتابة إلى ترتيب العرض،
// ويستبدل كل حرف بشكله الصحيح (منفصل، أول، وسط، آخر) من نطاق Unicode FE70-FEFF.
// هذا الملف لا يعتمد على raylib حتى يسهل اختباره وحده.
#pragma once
#include <string>
#include <vector>

namespace ArabicShaper {
std::vector<int> decodeUtf8(const std::string& s);
// سطر واحد منطقي -> رموز جاهزة للرسم من اليسار إلى اليمين
std::vector<int> shape(const std::string& utf8);
// كل الرموز التي قد ينتجها التشكيل (لتحميلها في الخط)
std::vector<int> arabicCodepoints();
}
