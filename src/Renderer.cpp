#include "Renderer.h"
#include <algorithm>
#include <cmath>
#include <rlgl.h>

const Quality kQualities[4] = {
    {"منخفضة", 0.55f, 2, 512, 0, 0, 8, 4, 8, 8},
    {"متوسطة", 0.70f, 3, 1024, 6, 0, 12, 4, 13, 12},
    {"عالية", 0.85f, 5, 1024, 8, 18, 16, 3, 20, 16},
    {"قصوى", 1.00f, 8, 2048, 14, 30, 24, 2, 30, 24},
};
static const int kAtlas = 4096, kTiles = 8, kTile = kAtlas / kTiles;

void Frame::clear() {
    opaque.clear();
    decals.clear();
    fur.clear();
    glass.clear();
    sprites.v.clear();
    sprites.i.clear();
    lamps.clear();
    extra.clear();
}

Frustum::Frustum(const Matrix& m) {
    const Vector4 r[4] = {{m.m0, m.m4, m.m8, m.m12}, {m.m1, m.m5, m.m9, m.m13}, {m.m2, m.m6, m.m10, m.m14}, {m.m3, m.m7, m.m11, m.m15}};
    for (int i = 0; i < 6; i++) {
        const Vector4 &a = r[i / 2], &w = r[3];
        const float s = i % 2 ? -1.0f : 1.0f;
        p[i] = {w.x + s * a.x, w.y + s * a.y, w.z + s * a.z, w.w + s * a.w};
    }
}
bool Frustum::sees(const BoundingBox& b) const {
    for (const Vector4& q : p)
        if (q.x * (q.x > 0 ? b.max.x : b.min.x) + q.y * (q.y > 0 ? b.max.y : b.min.y) + q.z * (q.z > 0 ? b.max.z : b.min.z) + q.w < 0) return false;
    return true;
}
BoundingBox transformBounds(const BoundingBox& b, const Matrix& m) {
    const Vector3 c = Vector3Transform((b.min + b.max) * 0.5f, m), h = (b.max - b.min) * 0.5f;
    const Vector3 e = {fabsf(m.m0) * h.x + fabsf(m.m4) * h.y + fabsf(m.m8) * h.z, fabsf(m.m1) * h.x + fabsf(m.m5) * h.y + fabsf(m.m9) * h.z,
                       fabsf(m.m2) * h.x + fabsf(m.m6) * h.y + fabsf(m.m10) * h.z};
    return {c - e, c + e};
}

static unsigned depthTexture(int size) {
    unsigned t = 0;
    glGenTextures(1, &t);
    glBindTexture(GL_TEXTURE_2D, t);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT16, size, size, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, nullptr);
    for (unsigned f : {GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER}) glTexParameteri(GL_TEXTURE_2D, f, GL_LINEAR);
    for (unsigned f : {GL_TEXTURE_WRAP_S, GL_TEXTURE_WRAP_T}) glTexParameteri(GL_TEXTURE_2D, f, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
    return t;
}
static unsigned depthFbo(unsigned tex) {
    unsigned f = 0;
    glGenFramebuffers(1, &f);
    glBindFramebuffer(GL_FRAMEBUFFER, f);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, tex, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glClear(GL_DEPTH_BUFFER_BIT);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return f;
}

bool Renderer::load(const std::string& d) {
    bool ok = gbuffer_.load(d, "gbuffer.vs", "gbuffer.fs");
    ok &= decal_.load(d, "gbuffer.vs", "gbuffer.fs", "#define DECAL");
    ok &= fur_.load(d, "gbuffer.vs", "fur.fs", "#define FUR");
    ok &= shadow_.load(d, "shadow.vs", "shadow.fs");
    ok &= light_.load(d, "screen.vs", "light.fs");
    ok &= ssao_.load(d, "screen.vs", "ssao.fs");
    ok &= blur_.load(d, "screen.vs", "blur.fs");
    ok &= ssr_.load(d, "screen.vs", "ssr.fs");
    ok &= volume_.load(d, "screen.vs", "volume.fs");
    ok &= bloom_.load(d, "screen.vs", "bloom.fs");
    ok &= final_.load(d, "screen.vs", "final.fs");
    ok &= fxaa_.load(d, "screen.vs", "fxaa.fs");
    ok &= sprite_.load(d, "sprite.vs", "sprite.fs");
    ok &= glass_.load(d, "gbuffer.vs", "glass.fs");
    glDepthMask(1);
    glEnable(GL_DEPTH_TEST);
    atlasStatic_ = depthTexture(kAtlas);
    atlasLive_ = depthTexture(kAtlas);
    atlasFbo_[0] = depthFbo(atlasStatic_);
    atlasFbo_[1] = depthFbo(atlasLive_);
    Image one = GenImageColor(4, 4, WHITE), flat = GenImageColor(4, 4, {128, 128, 255, 255});
    white_ = uploadImage(one, true);
    flat_ = uploadImage(flat, true);
    UnloadImage(one);
    UnloadImage(flat);
    for (auto& set : queries_) glGenQueries(kPasses, set);
    return ok;
}

void Renderer::unload() {
    for (Program* p : {&gbuffer_, &decal_, &fur_, &shadow_, &light_, &ssao_, &blur_, &ssr_, &volume_, &bloom_, &final_, &fxaa_, &sprite_, &glass_}) p->unload();
    for (Target* t : {&g_, &hdr_, &ao_[0], &ao_[1], &ssrT_, &vol_[0], &vol_[1], &ldr_}) t->destroy();
    for (Target& t : bloomT_) t.destroy();
    sprites_.unload();
}

void Renderer::setProbes(int nx, int ny, int nz, Vector3 origin, Vector3 spacing) {
    pn_[0] = nx; pn_[1] = ny; pn_[2] = nz;
    // مركز أول مجس عند منتصف أول تكسل
    pOrigin_ = origin - spacing * 0.5f;
    pScale_ = {1 / (nx * spacing.x), 1 / (ny * spacing.y), 1 / (nz * spacing.z)};
    if (probe_[0]) glDeleteTextures(3, probe_);
    glGenTextures(3, probe_);
    for (unsigned t : probe_) {
        glBindTexture(GL_TEXTURE_3D, t);
        glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA16F, nx, ny, nz, 0, GL_RGBA, GL_FLOAT, nullptr);
        for (unsigned f : {GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER}) glTexParameteri(GL_TEXTURE_3D, f, GL_LINEAR);
        for (unsigned f : {GL_TEXTURE_WRAP_S, GL_TEXTURE_WRAP_T, GL_TEXTURE_WRAP_R}) glTexParameteri(GL_TEXTURE_3D, f, GL_CLAMP_TO_EDGE);
    }
}

void Renderer::uploadProbes(const float* r, const float* g, const float* b) {
    const float* src[3] = {r, g, b};
    for (int k = 0; k < 3; k++) {
        glBindTexture(GL_TEXTURE_3D, probe_[k]);
        glTexSubImage3D(GL_TEXTURE_3D, 0, 0, 0, 0, pn_[0], pn_[1], pn_[2], GL_RGBA, GL_FLOAT, src[k]);
    }
}

void Renderer::resize(int sw, int sh) {
    const Quality& q = kQualities[quality_];
    const int w = std::max(320, (int)(sw * q.scale * adapt_)), h = std::max(180, (int)(sh * q.scale * adapt_));
    if (w == w_ && h == h_) return;
    w_ = w;
    h_ = h;
    g_.create(w, h, {GL_RGBA8, GL_RGB10_A2, GL_RGBA8}, true);
    hdr_.create(w, h, {GL_R11F_G11F_B10F}, false, g_.depth);
    ldr_.create(w, h, {GL_RGBA8});
    for (Target& t : ao_) t.create(q.ssao ? w / 2 : 1, q.ssao ? h / 2 : 1, {GL_RGBA16F});
    ssrT_.create(q.ssr ? w / 2 : 1, q.ssr ? h / 2 : 1, {GL_R11F_G11F_B10F});
    for (Target& t : vol_) t.create(w / q.volumeDiv, h / q.volumeDiv, {GL_RGBA16F});
    int bw = w / 2, bh = h / 2;
    for (Target& t : bloomT_) { t.create(bw, bh, {GL_R11F_G11F_B10F}); bw /= 2; bh /= 2; }
    if (flashSize_ != q.flashSize) {
        if (flashTex_) { glDeleteTextures(1, &flashTex_); glDeleteFramebuffers(1, &flashFbo_); }
        flashSize_ = q.flashSize;
        flashTex_ = depthTexture(flashSize_);
        flashFbo_ = depthFbo(flashTex_);
    }
}

const char* Renderer::passName(int p) {
    static const char* n[kPasses] = {"shadows", "gbuffer", "ssao", "light", "ssr", "volume", "forward", "post"};
    return n[p];
}
// يقيس زمن كرت الشاشة للإطار بختمين زمنيين، ثم يعدل الدقة ليبقى فوق 60 إطارًا
void Renderer::measure() {
    if (!whole_[0]) glGenQueries(4, whole_);
    const int slot = wholeFrame_ % 4;
    if (wholeFrame_ >= 4) {
        unsigned ready = 0;
        glGetQueryObjectuiv(whole_[slot], GL_QUERY_RESULT_AVAILABLE, &ready);
        if (ready) {
            unsigned long long ns = 0;
            glGetQueryObjectui64v(whole_[slot], GL_QUERY_RESULT, &ns);
            load_ = mixf(load_, ns / 1e6f, load_ == 0 ? 1 : 0.15f);
        }
    }
    glBeginQuery(GL_TIME_ELAPSED, whole_[slot]);
    wholeFrame_++;
    if (++settle_ < 24) return;
    float next = adapt_;
    if (!adaptive || quality_ == 3) next = 1;
    else if (load_ > 13.2f) next = std::max(0.58f, adapt_ - (load_ > 17 ? 0.14f : 0.07f));
    else if (load_ < 9.0f && settle_ > 120) next = std::min(1.0f, adapt_ + 0.07f);
    if (next == adapt_) return;
    adapt_ = next;
    settle_ = 0;
}
void Renderer::begin(int pass) {
    if (!timing) return;
    end();
    if (qFrame_ >= 2) {
        unsigned long long ns = 0;
        glGetQueryObjectui64v(queries_[qFrame_ % 2][pass], GL_QUERY_RESULT, &ns);
        ms_[pass] = mixf(ms_[pass], ns / 1e6f, ms_[pass] == 0 ? 1 : 0.1f);
    }
    glBeginQuery(GL_TIME_ELAPSED, queries_[qFrame_ % 2][pass]);
    qActive_ = pass;
}
void Renderer::end() {
    if (qActive_ >= 0) glEndQuery(GL_TIME_ELAPSED);
    qActive_ = -1;
}

void Renderer::bindMaterial(Program& p, const Material3& m) {
    p.texture("tAlbedo", 0, m.albedo ? m.albedo : white_);
    p.texture("tNormal", 1, m.normal ? m.normal : flat_);
    p.texture("tArm", 2, m.arm ? m.arm : white_);
    p.set("tint", m.tint);
    p.set("emissive", m.emissive);
    p.set("uvScale", m.uvScale);
    p.set("roughMul", m.rough);
    p.set("metalMul", m.metal);
    p.set("normalScale", m.normalScale);
    p.set("wet", m.wet);
    p.set("grime", m.grime);
    p.set("rim", m.rim);
    p.set("alphaTest", (int)m.alphaTest);
    p.set("emissiveMap", (int)m.emissiveMap);
}

void Renderer::drawDepth(const std::vector<DrawItem>& items, const Matrix& vp) {
    shadow_.use();
    shadow_.set("viewProj", vp);
    const Material3* last = nullptr;
    for (const DrawItem& d : items) {
        if (d.mat != last) {
            shadow_.set("alphaTest", (int)d.mat->alphaTest);
            if (d.mat->alphaTest) shadow_.texture("tAlbedo", 0, d.mat->albedo ? d.mat->albedo : white_);
            last = d.mat;
        }
        shadow_.set("model", d.m);
        d.mesh->draw();
    }
}

Matrix Renderer::lampMatrix(const Lamp& l) const {
    const float half = l.outer > -0.99f ? acosf(l.outer) : 75 * DEG2RAD;
    const Vector3 up = fabsf(l.dir.y) > 0.9f ? Vector3{0, 0, 1} : Vector3{0, 1, 0};
    return MatrixMultiply(MatrixLookAt(l.pos, l.pos + l.dir, up), MatrixPerspective(std::min(2 * half + 0.05f, 2.75f), 1, 0.10, l.range));
}

void Renderer::renderShadows(std::vector<Lamp>& lamps, const Casters& casters, int budget) {
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(1);
    glDepthFunc(GL_LESS);
    glDisable(GL_CULL_FACE);
    glEnable(GL_SCISSOR_TEST);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.6f, 2.5f);
    for (Lamp& l : lamps) {
        if (l.tile < 0 || l.off) continue;
        const int x = l.tile % kTiles * kTile, y = l.tile / kTiles * kTile;
        const Matrix vp = lampMatrix(l);
        const Frustum fr(vp);
        bool changed = false;
        if (l.dirty && budget > 0) {
            budget--;
            items_.clear();
            casters(l.pos, l.range, fr, false, items_);
            glBindFramebuffer(GL_FRAMEBUFFER, atlasFbo_[0]);
            glViewport(x, y, kTile, kTile);
            glScissor(x, y, kTile, kTile);
            glClear(GL_DEPTH_BUFFER_BIT);
            drawDepth(items_, vp);
            l.dirty = false;
            changed = true;
        }
        items_.clear();
        if (l.level > 0.01f) casters(l.pos, l.range, fr, true, items_);
        const bool live = !items_.empty();
        if (changed || live || l.live) {
            glBindFramebuffer(GL_READ_FRAMEBUFFER, atlasFbo_[0]);
            glBindFramebuffer(GL_DRAW_FRAMEBUFFER, atlasFbo_[1]);
            glViewport(x, y, kTile, kTile);
            glScissor(x, y, kTile, kTile);
            glBlitFramebuffer(x, y, x + kTile, y + kTile, x, y, x + kTile, y + kTile, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
            if (live) drawDepth(items_, vp);
        }
        l.live = live;
    }
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_POLYGON_OFFSET_FILL);
}

// يرفع بيانات المشهد المشتركة لأي برنامج يحتاج الإضاءة
void Renderer::sceneUniforms(Program& p, const Frame& f, int slot) {
    static float pos[24 * 4], col[24 * 4], dir[24 * 4], aux[24 * 4], mats[24 * 16];
    const int n = (int)active_.size();
    for (int i = 0; i < n; i++) {
        const Lamp& l = *active_[i];
        const float k = l.power * l.level;
        const float P[4] = {l.pos.x, l.pos.y, l.pos.z, l.range}, C[4] = {l.color.x * k, l.color.y * k, l.color.z * k, l.radius};
        const float D[4] = {l.dir.x, l.dir.y, l.dir.z, l.outer}, A[4] = {std::max(l.inner, l.outer + 0.01f), (float)l.tile, l.sweep, 0};
        std::copy(P, P + 4, pos + i * 4);
        std::copy(C, C + 4, col + i * 4);
        std::copy(D, D + 4, dir + i * 4);
        std::copy(A, A + 4, aux + i * 4);
        if (l.tile >= 0) { const float16 m = MatrixToFloatV(lampMatrix(l)); std::copy(m.v, m.v + 16, mats + i * 16); }
    }
    if (n) {
        glUniform4fv(p.loc("lightPos"), n, pos);
        glUniform4fv(p.loc("lightCol"), n, col);
        glUniform4fv(p.loc("lightDir"), n, dir);
        glUniform4fv(p.loc("lightAux"), n, aux);
        glUniformMatrix4fv(p.loc("lightMat"), n, 0, mats);
    }
    int idx[24];
    for (int i = 0; i < 24; i++) idx[i] = i;
    glUniform1iv(p.loc("lightIdx"), 24, idx);
    p.set("lightCount", n);
    p.set("atlasTiles", (float)kTiles);
    p.set("atlasTexel", 1.0f / kTile);
    p.set("flashPos", Vector4{f.flash.pos.x, f.flash.pos.y, f.flash.pos.z, f.flash.range});
    p.set("flashDir", Vector4{f.flash.dir.x, f.flash.dir.y, f.flash.dir.z, f.flash.power});
    p.set("flashCol", f.flash.color);
    p.set("flashMat", flashVp_);
    p.set("flashTexel", 1.0f / std::max(1, flashSize_));
    p.set("probeOrigin", pOrigin_);
    p.set("probeScale", pScale_);
    p.set("ambientFloor", Vector3{0.0016f, 0.0021f, 0.0030f});
    p.set("invViewProj", inv_);
    p.set("viewProj", vp_);
    p.set("camPos", f.cam.position);
    p.set("time", f.time);
    p.texture("shadowAtlas", slot, atlasLive_);
    p.texture("flashMap", slot + 1, flashTex_);
    p.texture("shR", slot + 2, probe_[0], GL_TEXTURE_3D);
    p.texture("shG", slot + 3, probe_[1], GL_TEXTURE_3D);
    p.texture("shB", slot + 4, probe_[2], GL_TEXTURE_3D);
}

void Renderer::render(Frame& f, const Casters& casters, int sw, int sh, unsigned outFbo) {
    if (!timing) measure();
    resize(sw, sh);
    const Quality& q = kQualities[quality_];
    vp_ = MatrixMultiply(MatrixLookAt(f.cam.position, f.cam.target, f.cam.up), MatrixPerspective(f.cam.fovy * DEG2RAD, (double)w_ / h_, 0.03, 90));
    inv_ = MatrixInvert(vp_);
    const Frustum view(vp_);

    // أقرب المصابيح وأقواها أثرًا على الصورة
    active_.clear();
    std::vector<Lamp*> all = f.lamps;
    for (Lamp& l : f.extra) all.push_back(&l);
    for (Lamp* l : all) {
        const BoundingBox b = {l->pos - Vector3{l->range, l->range, l->range}, l->pos + Vector3{l->range, l->range, l->range}};
        const float d = Vector3Distance(l->pos, f.cam.position);
        l->score = l->level * l->power <= 0.001f || !view.sees(b) ? -1 : l->level * l->power * (l->color.x + l->color.y + l->color.z) / (4 + d * d) * (l->tile >= 0 ? 1.3f : 1);
    }
    std::sort(all.begin(), all.end(), [](const Lamp* a, const Lamp* b) { return a->score > b->score; });
    for (Lamp* l : all) if (l->score > 0 && (int)active_.size() < q.lights) active_.push_back(l);

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(1);
    glColorMask(1, 1, 1, 1);

    begin(0);
    {
        const Vector3 up = fabsf(f.flash.dir.y) > 0.95f ? Vector3{0, 0, 1} : Vector3{0, 1, 0};
        flashVp_ = MatrixMultiply(MatrixLookAt(f.flash.pos, f.flash.pos + f.flash.dir, up), MatrixPerspective(62 * DEG2RAD, 1, 0.12, f.flash.range));
        if (f.flash.power > 0) {
            items_.clear();
            const Frustum fr(flashVp_);
            casters(f.flash.pos, f.flash.range, fr, false, items_);
            casters(f.flash.pos, f.flash.range, fr, true, items_);
            glBindFramebuffer(GL_FRAMEBUFFER, flashFbo_);
            glViewport(0, 0, flashSize_, flashSize_);
            glClear(GL_DEPTH_BUFFER_BIT);
            glDepthFunc(GL_LESS);
            glDisable(GL_CULL_FACE);
            glEnable(GL_POLYGON_OFFSET_FILL);
            glPolygonOffset(1.5f, 2.0f);
            drawDepth(items_, flashVp_);
            glDisable(GL_POLYGON_OFFSET_FILL);
        }
    }

    begin(1);
    g_.bind();
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    // الأقرب أولًا يوفر رسم ما خلفه، ثم نجمع المتشابه في الخامة
    gbuffer_.use();
    gbuffer_.set("viewProj", vp_);
    gbuffer_.set("camPos", f.cam.position);
    gbuffer_.set("time", f.time);
    const Vector3 eye = f.cam.position;
    std::vector<std::pair<float, const DrawItem*>> order;
    order.reserve(f.opaque.size());
    for (const DrawItem& d : f.opaque) {
        const BoundingBox b = transformBounds(d.mesh->bounds, d.m);
        order.push_back({Vector3DistanceSqr(eye, Vector3Clamp(eye, b.min, b.max)), &d});
    }
    std::sort(order.begin(), order.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first < b.first : a.second < b.second; });
    const Material3* last = nullptr;
    for (const auto& [dist, item] : order) {
        const DrawItem& d = *item;
        if (d.mat != last) {
            bindMaterial(gbuffer_, *d.mat);
            if (d.mat->twoSided) glDisable(GL_CULL_FACE); else glEnable(GL_CULL_FACE);
            last = d.mat;
        }
        gbuffer_.set("model", d.m);
        d.mesh->draw();
    }
    glEnable(GL_CULL_FACE);
    if (!f.fur.empty()) {
        fur_.use();
        fur_.set("viewProj", vp_);
        for (const FurItem& d : f.fur) {
            const BoundingBox box = transformBounds(d.mesh->bounds, d.m);
            const Vector3 pad = {d.length, d.length, d.length};
            if (!view.sees({box.min - pad, box.max + pad})) continue;
            // البعيد تكفيه قشور أقل
            const float away = Vector3Distance(f.cam.position, Vector3Clamp(f.cam.position, box.min, box.max));
            const int shells = std::clamp((int)(q.shells * d.shells * (1.25f - away * 0.085f)), std::max(6, q.shells / 3), std::max(6, (int)(q.shells * d.shells)));
            const FurLook& look = d.look ? *d.look : f.furLook;
            fur_.set("furRoot", look.root);
            fur_.set("furTip", look.tip);
            fur_.set("furHighlight", look.highlight);
            fur_.set("wound", look.wound);
            fur_.set("furSkin", look.skin);
            fur_.set("shells", shells);
            fur_.set("model", d.m);
            fur_.set("furLength", d.length);
            fur_.set("furDensity", d.density);
            fur_.set("furSway", d.sway);
            if (d.mesh->hairy) { d.mesh->draw(1); d.mesh->draw(shells, d.mesh->hairy); }
            else d.mesh->draw(shells);
        }
    }
    if (!f.decals.empty()) {
        decal_.use();
        decal_.set("viewProj", vp_);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColorMaski(0, 1, 1, 1, 0);
        glColorMaski(1, 0, 0, 0, 0);
        glColorMaski(2, 0, 0, 0, 0);
        glDepthMask(0);
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(-1, -2);
        for (const DrawItem& d : f.decals) {
            decal_.texture("tAlbedo", 0, d.mat->albedo ? d.mat->albedo : white_);
            decal_.set("tint", d.mat->tint);
            decal_.set("model", d.m);
            d.mesh->draw();
        }
        glDisable(GL_POLYGON_OFFSET_FILL);
        glDisable(GL_BLEND);
        glColorMask(1, 1, 1, 1);
        glDepthMask(1);
    }
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    begin(2);
    if (q.ssao) {
        ao_[0].bind();
        ssao_.use();
        ssao_.texture("gDepth", 0, g_.depth);
        ssao_.texture("g1", 1, g_.color[1]);
        ssao_.set("invViewProj", inv_);
        ssao_.set("camPos", f.cam.position);
        ssao_.set("projScale", 0.5f / tanf(f.cam.fovy * DEG2RAD / 2));
        ssao_.set("samples", q.ssao);
        drawFullscreen();
        blur_.use();
        // تنعيم أفقي ثم رأسي؛ العمق محفوظ في القناة الثانية
        for (int k = 0; k < 2; k++) {
            ao_[1 - k].bind();
            blur_.texture("tex", 0, ao_[k].color[0]);
            blur_.texture("tDepth", 1, ao_[k].color[0]);
            blur_.set("dir", k ? Vector2{0, 1.0f / ao_[0].h} : Vector2{1.0f / ao_[0].w, 0});
            drawFullscreen();
        }
    } else {
        ao_[0].bind();
        glClearColor(1, 1, 1, 1);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    begin(3);
    hdr_.bind();
    light_.use();
    light_.texture("g0", 0, g_.color[0]);
    light_.texture("g1", 1, g_.color[1]);
    light_.texture("g2", 2, g_.color[2]);
    light_.texture("gDepth", 3, g_.depth);
    light_.texture("tAo", 4, ao_[0].color[0]);
    light_.set("shadowTaps", q.shadowTaps);
    sceneUniforms(light_, f, 5);
    {
        // نقسم الشاشة إلى مربعات، ولكل مربع قائمة المصابيح التي تصله فقط
        const int nx = 12, ny = 7;
        const Matrix view3 = MatrixLookAt(f.cam.position, f.cam.target, f.cam.up);
        const float th = tanf(f.cam.fovy * DEG2RAD / 2), tw = th * w_ / h_;
        std::vector<Vector3> c(active_.size());
        for (size_t i = 0; i < active_.size(); i++) c[i] = Vector3Transform(active_[i]->pos, view3);
        glEnable(GL_SCISSOR_TEST);
        for (int y = 0; y < ny; y++)
            for (int x = 0; x < nx; x++) {
                const float x0 = (2.0f * x / nx - 1) * tw, x1 = (2.0f * (x + 1) / nx - 1) * tw, y0 = (2.0f * y / ny - 1) * th, y1 = (2.0f * (y + 1) / ny - 1) * th;
                const Vector3 pl[4] = {Vector3Normalize({1, 0, x0}), Vector3Normalize({-1, 0, -x1}), Vector3Normalize({0, 1, y0}), Vector3Normalize({0, -1, -y1})};
                int idx[24], n = 0;
                for (size_t i = 0; i < active_.size(); i++) {
                    bool in = c[i].z < active_[i]->range;
                    for (const Vector3& p : pl) in = in && Vector3DotProduct(p, c[i]) > -active_[i]->range;
                    if (in) idx[n++] = (int)i;
                }
                if (n) glUniform1iv(light_.loc("lightIdx"), n, idx);
                light_.set("lightCount", n);
                const int px = w_ * x / nx, py = h_ * y / ny;
                glScissor(px, py, w_ * (x + 1) / nx - px, h_ * (y + 1) / ny - py);
                drawFullscreen();
            }
        glDisable(GL_SCISSOR_TEST);
    }

    begin(4);
    if (q.ssr) {
        ssrT_.bind();
        ssr_.use();
        ssr_.texture("g0", 0, g_.color[0]);
        ssr_.texture("g1", 1, g_.color[1]);
        ssr_.texture("g2", 2, g_.color[2]);
        ssr_.texture("gDepth", 3, g_.depth);
        ssr_.texture("hdr", 4, hdr_.color[0]);
        ssr_.set("invViewProj", inv_);
        ssr_.set("viewProj", vp_);
        ssr_.set("camPos", f.cam.position);
        ssr_.set("steps", q.ssr);
        drawFullscreen();
    }

    begin(5);
    {
        vol_[0].bind();
        volume_.use();
        volume_.texture("gDepth", 0, g_.depth);
        volume_.set("steps", q.volume);
        volume_.set("density", f.look.density);
        sceneUniforms(volume_, f, 5);
        volume_.set("lightCount", std::min((int)active_.size(), q.volume / 3));
        drawFullscreen();
        // العمق الخطي موجود في هدف الظل، وهو كافٍ لحفظ الحواف
        blur_.use();
        for (int k = 0; k < 2; k++) {
            vol_[1 - k].bind();
            blur_.texture("tex", 0, vol_[k].color[0]);
            blur_.texture("tDepth", 1, ao_[0].color[0]);
            blur_.set("dir", k ? Vector2{0, 1.0f / vol_[0].h} : Vector2{1.0f / vol_[0].w, 0});
            drawFullscreen();
        }
    }

    begin(6);
    glBindFramebuffer(GL_FRAMEBUFFER, hdr_.fbo);
    glViewport(0, 0, w_, h_);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(0);
    const Vector2 texel = {1.0f / w_, 1.0f / h_};
    if (!f.glass.empty()) {
        glass_.use();
        sceneUniforms(glass_, f, 5);
        glass_.texture("gDepth", 0, g_.depth);
        glass_.set("texel", texel);
        for (const GlassItem& d : f.glass) {
            glass_.set("model", d.m);
            glass_.set("tint", d.tint);
            glass_.set("glow", d.glow);
            glass_.set("opacity", d.opacity);
            d.mesh->draw();
        }
    }
    if (!f.sprites.i.empty()) {
        sprites_.update(f.sprites);
        sprite_.use();
        sceneUniforms(sprite_, f, 5);
        sprite_.texture("gDepth", 0, g_.depth);
        sprite_.set("texel", texel);
        sprites_.draw();
    }
    glDisable(GL_BLEND);
    glDepthMask(1);

    begin(7);
    bloom_.use();
    bloom_.set("down", 1);
    unsigned src = hdr_.color[0];
    Vector2 t = texel;
    for (int k = 0; k < 6; k++) {
        bloomT_[k].bind();
        bloom_.set("first", (int)(k == 0));
        bloom_.set("texel", t);
        bloom_.texture("tex", 0, src);
        drawFullscreen();
        src = bloomT_[k].color[0];
        t = {1.0f / bloomT_[k].w, 1.0f / bloomT_[k].h};
    }
    bloom_.set("down", 0);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);
    for (int k = 4; k >= 0; k--) {
        bloomT_[k].bind();
        bloom_.set("texel", Vector2{1.0f / bloomT_[k + 1].w, 1.0f / bloomT_[k + 1].h});
        bloom_.texture("tex", 0, bloomT_[k + 1].color[0]);
        drawFullscreen();
    }
    glDisable(GL_BLEND);

    ldr_.bind();
    final_.use();
    final_.texture("hdr", 0, hdr_.color[0]);
    final_.texture("tVolume", 1, vol_[0].color[0]);
    final_.texture("tBloom", 2, bloomT_[0].color[0]);
    final_.texture("tSsr", 3, ssrT_.color[0]);
    if (!q.ssr) { ssrT_.bind(); glClearColor(0, 0, 0, 0); glClear(GL_COLOR_BUFFER_BIT); ldr_.bind(); }
    const Look& k = f.look;
    final_.set("exposure", k.exposure);
    final_.set("aberration", k.aberration);
    final_.set("vignette", k.vignette);
    final_.set("grain", k.grain);
    final_.set("danger", k.danger);
    final_.set("fade", k.fade);
    final_.set("stun", k.stun);
    final_.set("shake", k.shake);
    final_.set("time", f.time);
    drawFullscreen();

    glBindFramebuffer(GL_FRAMEBUFFER, outFbo);
    glViewport(0, 0, sw, sh);
    fxaa_.use();
    fxaa_.texture("tex", 0, ldr_.color[0]);
    fxaa_.set("texel", texel);
    fxaa_.set("sharpen", 0.35f);
    drawFullscreen();
    end();
    qFrame_++;
    if (!timing) glEndQuery(GL_TIME_ELAPSED);

    // نعيد الحالة التي تتوقعها raylib لرسم الواجهة
    glBindVertexArray(0);
    glUseProgram(0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);
}
