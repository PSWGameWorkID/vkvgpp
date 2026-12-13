#include <utility>
#include <vkvg.hpp>

using namespace vkvg;

Device::Device() : _p(nullptr) {}

Device::Device(Device &&o) : _p(std::exchange(o._p, nullptr)) {}
Device &Device::operator=(Device &&o) {
    if (this != &o) {
        if (_p)
            vkvg_device_destroy(_p);
        _p = o._p;
    }
    return *this;
}
Device::Device(VkvgDevice _p) : _p(_p) {}
Device::~Device() {
    if (_p == nullptr)
        return;
    vkvg_device_destroy(_p);
}

Device Device::Create(DeviceCreateInfo &info) { return Device(vkvg_device_create(&info)); }
vkvg_status_t Device::Status() const { return vkvg_device_status(_p); }
Device Device::Reference() const { return Device(vkvg_device_reference(_p)); }
uint32_t Device::GetReferenceCount() const { return vkvg_device_get_reference_count(_p); }

void Device::GetRequiredExtensions(const char **pExtensions, uint32_t *pExtCount) {
    vkvg_get_required_instance_extensions(pExtensions, pExtCount);
}
void Device::GetRequiredExtensions(std::vector<std::string> &extensions) {
    uint32_t count;
    GetRequiredExtensions(nullptr, &count);
    const char **argv = new const char *[count];
    for (int i = 0; i < count; i++) {
        extensions.push_back(std::string(argv[i]));
    }
    delete[] argv;
}
vkvg_status_t vkvg::Device::GetRequiredDeviceExtensions(VkPhysicalDevice phy, const char **pExtensions,
                                                        uint32_t *pExtCount) {
    return vkvg_get_required_device_extensions(phy, pExtensions, pExtCount);
}
vkvg_status_t Device::GetRequiredDeviceExtensions(VkPhysicalDevice phy, std::vector<std::string> &extensions) {

    uint32_t count;
    vkvg_status_t st = GetRequiredDeviceExtensions(phy, nullptr, &count);
    const char **argv = new const char *[count];
    GetRequiredDeviceExtensions(phy, argv, &count);
    for (int i = 0; i < count; i++) {
        extensions.push_back(std::string(argv[i]));
    }
    delete[] argv;
    return st;
}
void Device::GetDeviceRequirements(VkPhysicalDeviceFeatures *pEnabledFeatures) {
    vkvg_get_device_requirements(pEnabledFeatures);
}
