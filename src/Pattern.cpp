#include <utility>
#include <vkvg.hpp>

using namespace vkvg;

Pattern::Pattern() : _p(nullptr) {}
Pattern::Pattern(Pattern &&o) : _p(std::exchange(o._p, nullptr)) {}
Pattern &Pattern::operator=(Pattern &&o) {
    if (this != &o) {
        if (_p)
            vkvg_pattern_destroy(_p);
        _p = o._p;
    }
    return *this;
}
Pattern::Pattern(VkvgPattern _p) : _p(_p) {}
Pattern::~Pattern() {
    if (_p == nullptr)
        return;
    vkvg_pattern_destroy(_p);
}
vkvg_status_t Pattern::Status() { return vkvg_pattern_status(_p); }
Pattern Pattern::Reference() { return Pattern(vkvg_pattern_reference(_p)); }
uint32_t Pattern::GetReferenceCount() { return vkvg_pattern_get_reference_count(_p); }

Pattern Pattern::CreateForSurface(const Surface &surface) {
    return Pattern(vkvg_pattern_create_for_surface(surface._p));
}
Pattern Pattern::CreateLinear(float x0, float y0, float x1, float y1) {
    return Pattern(vkvg_pattern_create_linear(x0, y0, x1, y1));
}
Pattern Pattern::CreateRadial(float cx0, float cy0, float r0, float cx1, float cy1, float r1) {
    return Pattern(vkvg_pattern_create_radial(cx0, cy0, r0, cx1, cy1, r1));
}

vkvg_status_t Pattern::EditLinear(float x0, float y0, float x1, float y1) {
    return vkvg_pattern_edit_linear(_p, x0, y0, x1, y1);
}
vkvg_status_t Pattern::GetLinearPoints(float &x0, float &y0, float &x1, float &y1) const {
    return vkvg_pattern_get_linear_points(_p, &x0, &y0, &x1, &y1);
}
vkvg_status_t Pattern::EditRadial(float cx0, float cy0, float r0, float cx1, float cy1, float r1) {
    return vkvg_pattern_edit_radial(_p, cx0, cy0, r0, cx1, cy1, r1);
}

vkvg_status_t Pattern::GetColorStopCount(uint32_t &count) const {
    return vkvg_pattern_get_color_stop_count(_p, &count);
}
vkvg_status_t Pattern::GetColorStopRgba(uint32_t index, float &offset, float &r, float &g, float &b, float &a) const {
    return vkvg_pattern_get_color_stop_rgba(_p, index, &offset, &r, &g, &b, &a);
}
vkvg_status_t Pattern::AddColorStop(float offset, float r, float g, float b, float a) {
    return vkvg_pattern_add_color_stop(_p, offset, r, g, b, a);
}

void Pattern::SetExtend(Extend extend) { return vkvg_pattern_set_extend(_p, extend); }
void Pattern::SetFilter(vkvg_filter_t filter) { return vkvg_pattern_set_filter(_p, filter); }

Extend Pattern::GetExtend() const { return vkvg_pattern_get_extend(_p); }
vkvg_filter_t Pattern::GetFilter() const { return vkvg_pattern_get_filter(_p); }
vkvg_pattern_type_t Pattern::GetType() const { return vkvg_pattern_get_type(_p); }

void Pattern::SetMatrix(const vkvg_matrix_t *matrix) { vkvg_pattern_set_matrix(_p, matrix); }
void Pattern::GetMatrix(vkvg_matrix_t *matrix) const { vkvg_pattern_get_matrix(_p, matrix); }
