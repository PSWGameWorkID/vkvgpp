#include <cstdint>
#include <format>
#include <stdexcept>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>
// have to put comment here, clang-format likes to sort includes
#include <vkvg.hpp>

class VkThrow {
  public:
    VkThrow(VkResult result) {
        if (result != VK_SUCCESS) {
            throw std::runtime_error(std::format("Vulkan error: {}", (int)result));
        }
    }

    static VkThrow _;
};
#define VK_CHECK VkThrow::_ =

VkDevice PickDevice(VkInstance &inst, VkPhysicalDevice &phd, uint32_t &pIndex, uint32_t &qfIndex) {
    uint32_t dev_count;
    VK_CHECK vkEnumeratePhysicalDevices(inst, &dev_count, nullptr);
    std::vector<VkPhysicalDevice> devices(dev_count);
    VK_CHECK vkEnumeratePhysicalDevices(inst, &dev_count, devices.data());

    //
    uint32_t idx = 0;
    for (VkPhysicalDevice device : devices) {
        uint32_t fpSize;
        vkGetPhysicalDeviceQueueFamilyProperties2(device, &fpSize, nullptr);
        std::vector<VkQueueFamilyProperties2> family_props(fpSize);
        vkGetPhysicalDeviceQueueFamilyProperties2(device, &fpSize, family_props.data());
        uint32_t qfi = 0;
        for (VkQueueFamilyProperties2 prop : family_props) {
            if (prop.queueFamilyProperties.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
                phd = device;
                qfIndex = qfi;
                pIndex = idx;
                VkDeviceCreateInfo dci{};

                VkDeviceQueueCreateInfo qMkInfo{};
                qMkInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
                qMkInfo.pNext = nullptr;
                qMkInfo.flags = 0;
                qMkInfo.queueFamilyIndex = qfi;
                qMkInfo.queueCount = 1;
                float qP = 1.0f;
                qMkInfo.pQueuePriorities = &qP;

                uint32_t d_ext;
                vkvg::Device::GetRequiredDeviceExtensions(device, nullptr, &d_ext);
                std::vector<const char *> f_ext(d_ext);
                vkvg::Device::GetRequiredDeviceExtensions(device, f_ext.data(), &d_ext);

                VkPhysicalDeviceFeatures feat{};
                feat.fillModeNonSolid = true;

                dci.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
                dci.pNext = nullptr;
                dci.flags = 0;
                dci.queueCreateInfoCount = 1;
                dci.pQueueCreateInfos = &qMkInfo;
                dci.enabledLayerCount = 0;
                dci.enabledExtensionCount = d_ext;
                dci.ppEnabledExtensionNames = f_ext.data();
                dci.pEnabledFeatures = &feat;
                VkDevice dev;
                VK_CHECK vkCreateDevice(device, &dci, nullptr, &dev);
                return dev;
            }
            qfi++;
        }
        idx++;
    }

    throw std::runtime_error("No vulkan device?");
}

VkInstance CreateVulkanInstance() {

    uint32_t count = 0;
    vkvg::Device::GetRequiredExtensions(nullptr, &count);

    const char **extensions = new const char *[count];
    vkvg::Device::GetRequiredExtensions(extensions, &count);

    VkApplicationInfo app{};
    app.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app.pNext = nullptr;
    app.pApplicationName = ("VKVG C++ Wrapper");
    app.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    app.pEngineName = "vkvgpp";
    app.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    app.apiVersion = VK_API_VERSION_1_1;

    VkInstanceCreateInfo vki{};
    vki.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    vki.pNext = nullptr;
    vki.flags = 0;
    vki.pApplicationInfo = &app;
    vki.ppEnabledExtensionNames = extensions;
    vki.enabledExtensionCount = count;
    VkInstance r;
    VK_CHECK vkCreateInstance(&vki, nullptr, &r);
    delete[] extensions;
    return r;
}

int main() {
    VkInstance inst = CreateVulkanInstance();

    vkvg::DeviceCreateInfo dci;
    dci.inst = inst;
    dci.samples = VK_SAMPLE_COUNT_4_BIT;
    VkPhysicalDevice phy;
    dci.vkdev = PickDevice(inst, phy, dci.qIndex, dci.qFamIdx);
    dci.phy = phy;
    dci.deferredResolve = false;
    dci.threadAware = true;
#if defined(VKVG_USE_FONTCONFIG)
    dci.fontsDirectories = nullptr;
#elif defined(__linux__)
    dci.fontsDirectories = "/usr/share/fonts/TTF";
#elif defined(_MSC_VER)
    dci.fontsDirectories = "C:\\Windows\\Fonts";
#else
#error "Your platform is not supported due to font restriction, but might be helped by using FontConfig"
#endif
    vkvg::Device dev = vkvg::Device::Create(dci);
    vkvg::Surface sfc = vkvg::Surface::Create(dev, 1280, 720, dci.samples);
    vkvg::Context ctx = vkvg::Context::Create(sfc);
    ctx.Rectangle(10, 10, 512, 512);
    ctx.SetSourceColor(0x880099FF);
    ctx.Fill();
    ctx.Rectangle(128, 128, 768, 768);
    ctx.SetSourceColor(0x44FF0099);
    ctx.Fill();
    ctx.Rectangle(512, 512, 512, 512);
    ctx.SetSourceColor(0xCCDDAA22);
    ctx.Fill();
    ctx.Flush();
    sfc.WriteToPng("./test.png");
    return 0;
}
