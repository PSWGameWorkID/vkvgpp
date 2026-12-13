#include "vkvg.h"
#include <utility>
#include <vkvg.hpp>

using namespace vkvg;

Context::Context() : _p(nullptr) {}
Context::Context(Context &&o) : _p(std::exchange(o._p, nullptr)) {}
Context &Context::operator=(Context &&o) {
    if (this != &o) {
        if (_p)
            vkvg_destroy(_p);
        _p = o._p;
    }
    return *this;
}
Context::Context(VkvgContext _p) : _p(_p) {}
Context::~Context() {
    if (_p == nullptr)
        return;
    vkvg_destroy(_p);
}

Context Context::Create(const Surface &sfc) { return Context(vkvg_create(sfc._p)); }

vkvg_status_t Context::Status() const { return vkvg_status(_p); }
std::string Context::StatusToString(vkvg_status_t s) { return vkvg_status_to_string(s); }
Context Context::Reference() const { return Context(vkvg_reference(_p)); }
uint32_t Context::GetReferenceCount() const { return vkvg_get_reference_count(_p); }
void Context::Flush() { vkvg_flush(_p); }
void Context::NewPath() { vkvg_new_path(_p); }
void Context::ClosePath() { vkvg_close_path(_p); }
void Context::NewSubPath() { vkvg_new_sub_path(_p); }
void Context::PathExtents(float &x1, float &y1, float &x2, float &y2) { vkvg_path_extents(_p, &x1, &y1, &x2, &y2); }
void Context::GetCurrentPoint(float &x, float &y) { vkvg_get_current_point(_p, &x, &y); }
void Context::LineTo(float x, float y, bool relative) { (relative ? vkvg_rel_line_to : vkvg_line_to)(_p, x, y); }
void Context::MoveTo(float x, float y, bool relative) { (relative ? vkvg_rel_move_to : vkvg_move_to)(_p, x, y); }
void Context::Arc(float xc, float yc, float radius, float a1, float a2, bool negative) {
    (negative ? vkvg_arc_negative : vkvg_arc)(_p, xc, yc, radius, a1, a2);
}
void Context::CurveTo(float x1, float y1, float x2, float y2, float x3, float y3, bool relative) {
    (relative ? vkvg_rel_curve_to : vkvg_curve_to)(_p, x1, y1, x2, y2, x3, y3);
}
void Context::QuadraticTo(float x1, float y1, float x2, float y2, bool relative) {
    (relative ? vkvg_rel_quadratic_to : vkvg_quadratic_to)(_p, x1, y1, x2, y2);
}
vkvg_status_t Context::Rectangle(float x, float y, float w, float h) { return vkvg_rectangle(_p, x, y, w, h); }
vkvg_status_t Context::RoundedRectangle(float x, float y, float w, float h, float radius) {
    return vkvg_rounded_rectangle(_p, x, y, w, h, radius);
}
void Context::RoundedRectangle(float x, float y, float w, float h, float rx, float ry) {
    return vkvg_rounded_rectangle2(_p, x, y, w, h, rx, ry);
}
void Context::Ellipse(float rX, float rY, float x, float y, float rotation) {
    vkvg_ellipse(_p, rX, rY, x, y, rotation);
}
void Context::EllipticArcTo(float x, float y, bool large_arc, bool sweep, float rx, float ry, float phi,
                            bool relative) {
    (relative ? vkvg_rel_elliptic_arc_to : vkvg_elliptic_arc_to)(_p, x, y, large_arc, sweep, rx, ry, phi);
}
void Context::Stroke(bool preserve) { (preserve ? vkvg_stroke_preserve : vkvg_stroke)(_p); }
void Context::Fill(bool preserve) { (preserve ? vkvg_fill_preserve : vkvg_fill)(_p); }
void Context::Paint() { vkvg_paint(_p); }
void Context::Clear() { vkvg_clear(_p); }
void Context::ResetClip() { vkvg_reset_clip(_p); }
void Context::Clip(bool preserve) { (preserve ? vkvg_clip_preserve : vkvg_clip)(_p); }
void Context::SetOpacity(float opacity) { vkvg_set_opacity(_p, opacity); }
float Context::GetOpacity() const { return vkvg_get_opacity(_p); }
void Context::SetSourceColor(uint32_t c) { vkvg_set_source_color(_p, c); }
// void Context::SetSourceColor(const std::string &name) { vkvg_set_source_color_name(_p, name.c_str()); }
void Context::SetSourceColor(float r, float g, float b, float a) { vkvg_set_source_rgba(_p, r, g, b, a); }
void Context::SetSourceColor(float r, float g, float b) { vkvg_set_source_rgb(_p, r, g, b); }
void Context::SetSourceSurface(const Surface &surface, float x, float y) {
    vkvg_set_source_surface(_p, surface._p, x, y);
}
void Context::SetSource(const Pattern &pattern) { vkvg_set_source(_p, pattern._p); }
void Context::SetLineWidth(float width) { vkvg_set_line_width(_p, width); }
void Context::SetMiterLimit(float limit) { vkvg_set_miter_limit(_p, limit); }
float Context::GetMiterLimit() const { return vkvg_get_miter_limit(_p); }
void Context::SetLineCap(vkvg_line_cap_t cap) { vkvg_set_line_cap(_p, cap); }
void Context::SetLineJoin(vkvg_line_join_t join) { vkvg_set_line_join(_p, join); }
void Context::SetOperator(vkvg_operator_t op) { vkvg_set_operator(_p, op); }
void Context::SetFillRule(vkvg_fill_rule_t rule) { vkvg_set_fill_rule(_p, rule); }
void Context::SetDash(std::vector<float> dashes, float offset) {
    vkvg_set_dash(_p, dashes.data(), dashes.size(), offset);
}
void Context::GetDash(std::vector<float> &dashes, float &offset) const {
    uint32_t size;
    float off;
    vkvg_get_dash(_p, nullptr, &size, &off);
    float *f = new float[size + 1];
    vkvg_get_dash(_p, f, &size, &off);
    for (int i = 0; i < size; i++)
        dashes.push_back(f[i]);
    delete[] f;
}
float Context::GetLineWidth() const { return vkvg_get_line_width(_p); }

vkvg_line_cap_t Context::GetLineCap(vkvg_line_cap_t cap) const { return vkvg_get_line_cap(_p); }
vkvg_line_join_t Context::GetLineJoin(vkvg_line_join_t join) const { return vkvg_get_line_join(_p); }
vkvg_operator_t Context::GetOperator(vkvg_operator_t op) const { return vkvg_get_operator(_p); }
vkvg_fill_rule_t Context::GetFillRule(vkvg_fill_rule_t rule) const { return vkvg_get_fill_rule(_p); }
Pattern Context::GetSource() const { return Pattern(vkvg_get_source(_p)); }
Surface Context::GetTarget() const { return Surface(vkvg_get_target(_p)); }
bool Context::HasCurrentPoint() const { return vkvg_has_current_point(_p); }
void Context::Save() { vkvg_save(_p); }
void Context::Restore() { vkvg_restore(_p); }
void Context::Translate(float x, float y) { vkvg_translate(_p, x, y); }
void Context::Scale(float sx, float sy) { vkvg_scale(_p, sx, sy); }
void Context::Rotate(float radian) { vkvg_rotate(_p, radian); }
void Context::Transform(const vkvg_matrix_t *matrix) { vkvg_transform(_p, matrix); }
void Context::SetMatrix(const vkvg_matrix_t *matrix) { vkvg_set_matrix(_p, matrix); }
void Context::GetMatrix(vkvg_matrix_t *matrix) { vkvg_get_matrix(_p, matrix); }
void Context::IdentityMatrix() { vkvg_identity_matrix(_p); }
void Context::SelectFontFace(const std::string &face) { vkvg_select_font_face(_p, face.c_str()); }
void Context::LoadFontFromPath(const std::string &path, uint32_t size) {
    vkvg_load_font_from_path(_p, path.c_str(), size);
}
void Context::SetFontSize(uint32_t size) { vkvg_set_font_size(_p, size); }
void Context::SetTextDirection(vkvg_direction_t direction) { vkvg_set_text_direction(_p, direction); }
void Context::SetFont(const Font &font) { vkvg_set_font(_p, font._p); }
Font Context::GetFont() const { return Font(vkvg_get_font(_p)); }
void Context::ShowText(const std::string &utf8) { vkvg_show_text(_p, utf8.c_str()); }
void Context::GetTextExtents(const std::string &utf8, TextExtents &extents) {
    vkvg_text_extents(_p, utf8.c_str(), &extents);
}
void Context::GetFontExtents(FontExtents &extents) { vkvg_font_extents(_p, &extents); }
void Context::RenderText(const Text &txt) { vkvg_text_render(_p, txt._p); }
