#include <vkvg-svg.hpp>

using namespace vkvg;

Svg::Svg() : _p(nullptr) {}
Svg::Svg(VkvgSvg _p) : _p(_p) {}

void Svg::Destroy() {
    if (_p == nullptr)
        return;
    vkvg_svg_destroy(_p);
}

Surface Svg::CreateSurface(const Device &device, uint32_t width, uint32_t height, const std::string &svg_file_path) {
    return Surface(vkvg_surface_create_from_svg(device._p, width, height, svg_file_path.c_str()));
}
Surface Svg::CreateSurfaceFromFragment(const Device &device, uint32_t w, uint32_t h,
                                       const std::string &svg_code_fragment) {
    return Surface(vkvg_surface_create_from_svg_fragment(device._p, w, h, svg_code_fragment.c_str()));
}
Svg Svg::Load(const std::string &file_path) { return Svg(vkvg_svg_load(file_path.c_str())); }
Svg Svg::LoadFragment(const std::string &svg_code_fragment) {
    return Svg(vkvg_svg_load_fragment(const_cast<char *>(svg_code_fragment.data())));
}
void Svg::Render(const Context &ctx) { vkvg_svg_render(_p, ctx._p, nullptr); }
void Svg::Render(const Context &ctx, const std::string &id) { vkvg_svg_render(_p, ctx._p, id.c_str()); }
