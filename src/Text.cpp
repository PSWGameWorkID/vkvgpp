#include <vkvg.hpp>

using namespace vkvg;

Text::Text() : _p(nullptr) {}
Text::Text(VkvgText _p) : _p(_p) {}

void Text::Destroy() {
    if (_p == nullptr)
        return;
    vkvg_text_destroy(_p);
}

Text Text::CreateText(const Context &ctx, const std::string &utf8) {
    return Text(vkvg_text_create_with_length(ctx._p, utf8.c_str(), utf8.length()));
}
Text Text::CreateText(const Context &ctx, const char *utf8, uint32_t length) {
    return Text(vkvg_text_create_with_length(ctx._p, utf8, length));
}

void Text::GetExtent(TextExtents &extents) const { vkvg_text_get_extents(_p, &extents); }
uint32_t Text::GetGlyphCount() { return vkvg_text_get_glyph_count(_p); }
GlyphInfo Text::operator[](const uint32_t &at) const { return vkvg_text_get_glyph_position(_p, at); }
