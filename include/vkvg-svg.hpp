#pragma once
#include "vkvg.hpp"

extern "C" {
#include "vkvg-svg.h"
}
namespace vkvg {
    struct Svg;
    struct Device;
    struct Surface;
    struct Context;

    struct Svg {
      private:
        VkvgSvg _p;
        Svg(VkvgSvg _p);

      public:
        Svg();
        /// Destroy the loaded SVG resource
        void Destroy();
        /// Create surface from SVG file path
        static Surface CreateSurface(const Device &device, uint32_t width, uint32_t height,
                                     const std::string &svg_file_path);
        /// Create surface from SVG code fragment
        static Surface CreateSurfaceFromFragment(const Device &device, uint32_t width, uint32_t height,
                                                 const std::string &svg_code_fragment);

        /// Load SVG from file path
        static Svg Load(const std::string &file_path);
        /// Load SVG from SVG code fragment
        static Svg LoadFragment(const std::string &svg_code_fragment);

        /// Render SVG to context
        void Render(const Context &ctx);
        /// Render specific SVG <g> element to context
        void Render(const Context &ctx, const std::string &id);
    };
} // namespace vkvg
