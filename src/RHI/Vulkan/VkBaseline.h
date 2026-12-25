// The backend targets Vulkan 1.2 on every device: the instance asks for 1.2, and what it uses beyond 1.2 core
// (dynamic rendering, synchronization2, extended dynamic state 1 and 2) comes from extensions, also on 1.3+
// drivers, where 1.3 core names and feature structs are out of reach of a 1.2 application. Serves MoltenVK
// and Mesa's dozen as it does desktop drivers.
#pragma once

#include "RHI/Vulkan/VkCommon.h"

namespace rhi
{
namespace vk
{
namespace baseline
{

struct Support
{
    bool bOk = false;            // everything required is there
    bool bMaintenance4 = false;  // optional: relaxed vertex/fragment interface matching
    bool b4444 = false;          // optional: VK_EXT_4444_formats (A4R4G4B4 textures)
    std::vector<const char*> kExtensions;   // device extensions to enable
    std::string kMissing;        // what is absent when !bOk
};

// Checks a physical device for the 1.2 baseline and its extensions and features.
Support Query(VkPhysicalDevice hPhysical);

// Extension feature structs to enable, chained in front of pNext; the storage lives in Enable.
struct Enable
{
    VkPhysicalDeviceDynamicRenderingFeaturesKHR kRendering = {
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES_KHR};
    VkPhysicalDeviceSynchronization2FeaturesKHR kSync2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES_KHR};
    VkPhysicalDeviceExtendedDynamicStateFeaturesEXT kEds = {
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT};
    VkPhysicalDeviceExtendedDynamicState2FeaturesEXT kEds2 = {
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_2_FEATURES_EXT};
    VkPhysicalDeviceMaintenance4FeaturesKHR kMaint4 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_4_FEATURES_KHR};
    VkPhysicalDevice4444FormatsFeaturesEXT k4444 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_4444_FORMATS_FEATURES_EXT};
};
void* Chain(Enable& e, const Support& s, void* pNext);

// After volkLoadDevice: the core-named entry points the backend calls, from their extensions.
void LoadEntryPoints(const Support& s);

}  // namespace baseline
}  // namespace vk
}  // namespace rhi
