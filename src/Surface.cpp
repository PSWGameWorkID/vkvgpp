#include <utility>
#include <vkvg.hpp>

using namespace vkvg;

Surface::Surface() : _p(0) {}
Surface::Surface(Surface &&o) : _p(std::exchange(o._p, nullptr)) {}
Surface &Surface::operator=(Surface &&o) {
    if (this != &o) {
        if (_p)
            vkvg_surface_destroy(_p);
        _p = o._p;
    }
    return *this;
}
Surface::Surface(VkvgSurface _p) : _p(_p) {};
Surface::~Surface() {
    if (_p == nullptr)
        return;
    vkvg_surface_destroy(_p);
};

Surface Surface::Create(const Device &device, uint32_t w, uint32_t h) {
    return Surface(vkvg_surface_create(device._p, w, h));
}
Surface Surface::Create(const Device &device, uint32_t w, uint32_t h, VkSampleCountFlags sampleCount) {
    return Surface(vkvg_surface_create_ms(device._p, w, h, sampleCount));
}
Surface Surface::CreateFromFile(const Device &device, const std::string &path) {
    return Surface(vkvg_surface_create_from_image(device._p, path.c_str()));
}
Surface Surface::CreateForVkhImage(const Device &device, void *vkh_image) {
    return Surface(vkvg_surface_create_for_VkhImage(device._p, vkh_image));
}
Surface Surface::CreateFromBitmap(const Device &device, uint8_t *img, uint32_t width, uint32_t height) {
    return Surface(vkvg_surface_create_from_bitmap(device._p, img, width, height));
}

vkvg_status_t Surface::Status() const { return vkvg_surface_status(_p); }
Surface Surface::Reference() const { return Surface(vkvg_surface_reference(_p)); }
uint32_t Surface::GetReferenceCount() const { return vkvg_surface_get_reference_count(_p); }
VkImage Surface::GetVkImage() const { return vkvg_surface_get_vk_image(_p); }
VkFormat Surface::GetVkFormat() const { return vkvg_surface_get_vk_format(_p); }
void Surface::Clear() { return vkvg_surface_clear(_p); }
uint32_t Surface::GetWidth() const { return vkvg_surface_get_width(_p); }
uint32_t Surface::GetHeight() const { return vkvg_surface_get_height(_p); }
void Surface::SetDpy(int hdpy, int vdpy) { return vkvg_surface_set_dpy(_p, hdpy, vdpy); }
void Surface::GetDpy(int &hdpy, int &vdpy) const { return vkvg_surface_get_dpy(_p, &hdpy, &vdpy); }
vkvg_status_t Surface::WriteToPng(const std::string &path) const { return vkvg_surface_write_to_png(_p, path.c_str()); }
vkvg_status_t Surface::WriteToMemory(uint8_t *const bitmap) const { return vkvg_surface_write_to_memory(_p, bitmap); }
void Surface::Resolve() { vkvg_surface_resolve(_p); }
