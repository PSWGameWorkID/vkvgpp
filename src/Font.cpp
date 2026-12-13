#include <utility>
#include <vkvg.hpp>

using namespace vkvg;

Font::Font() : _p(nullptr) {}
Font::Font(Font &&o) : _p(std::exchange(o._p, nullptr)) {}
Font &Font::operator=(Font &&o) {
    if (this != &o) {
        if (_p)
            vkvg_font_destroy(_p);
        _p = o._p;
    }
    return *this;
}
Font::Font(VkvgFont f) : _p(f) {}
Font::~Font() {
    if (_p == nullptr)
        return;
    vkvg_font_destroy(_p);
}

void *Font::GetFace() { return vkvg_font_get_face(_p); }
uint32_t Font::GetReferenceCount() const { return vkvg_font_get_reference_count(_p); }
Font Font::Reference() { return Font(vkvg_font_reference(_p)); }
vkvg_status_t Font::Status() { return vkvg_font_status(_p); }

Font Font::Create(const Surface &sfc, const std::string &query, float pt) {
    return Font(vkvg_font_create(sfc._p, query.c_str(), pt));
}
Font Font::Create(const Surface &sfc, const std::string &path, int face_index, float pt) {
    return Font(vkvg_font_create_from_file(sfc._p, path.c_str(), face_index, pt));
}
