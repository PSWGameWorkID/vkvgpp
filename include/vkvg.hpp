#pragma once
#include <string>
#include <vector>

extern "C" {
#include "vkvg.h"
}
namespace vkvg {

    struct Surface;
    struct Device;
    struct Context;
    struct Pattern;
    struct Text;
    struct Font;
    struct Svg;
    typedef vkvg_device_create_info_t DeviceCreateInfo;
    typedef vkvg_text_extents_t TextExtents;
    typedef vkvg_font_extents_t FontExtents;
    typedef vkvg_glyph_info_t GlyphInfo;
    typedef vkvg_extend_t Extend;

    /**
     * Device handle for the drawing operation
     */
    struct Device {
      private:
        VkvgDevice _p;
        explicit Device(VkvgDevice _p);

        friend Surface;
        friend Context;
        friend Pattern;
        friend Text;
        friend Font;
        friend Svg;

      public:
        Device();
        Device(const Device &o) = delete;
        Device &operator=(const Device &o) = delete;
        Device(Device &&o);
        Device &operator=(Device &&o);
        /// Decrease reference count of this object, only destroyed when
        /// refcount is <= 0
        ~Device();

        /// Create device from Vulkan context
        static Device Create(DeviceCreateInfo &info);
        /// Status of the device
        vkvg_status_t Status() const;
        /// Increase reference count of this device object
        Device Reference() const;
        /// Get reference count of this device object
        uint32_t GetReferenceCount() const;

        /// Get required Vulkan instance extensions
        /// @param pExtensions ptr to char array to store the extension name list, nullptr is permitted
        /// @param pExtCount ptr to a number to store extension count
        static void GetRequiredExtensions(const char **pExtensions, uint32_t *pExtCount);
        /// Get required Vulkan instance extensions via std::vector
        static void GetRequiredExtensions(std::vector<std::string> &extensions);
        /// Get required Vulkan physical device extensions
        /// @param phy Vulkan physical device
        /// @param pExtensions ptr to char array to store the extension name list, nullptr is permitted
        /// @param pExtCount ptr to a number to store extension count
        static vkvg_status_t GetRequiredDeviceExtensions(VkPhysicalDevice phy, const char **pExtensions,
                                                         uint32_t *pExtCount);
        /// Get required Vulkan physical device extensions via std::vector
        /// @param phy Vulkan physical device
        static vkvg_status_t GetRequiredDeviceExtensions(VkPhysicalDevice phy, std::vector<std::string> &extensions);
        /// Get required Vulkan physical device pheatures
        static void GetDeviceRequirements(VkPhysicalDeviceFeatures *pEnabledFeatures);
    };

    /**
     * Surface to draw upon
     */
    struct Surface {
      private:
        VkvgSurface _p;

        explicit Surface(VkvgSurface _p);

        friend Device;
        friend Context;
        friend Pattern;
        friend Text;
        friend Font;
        friend Svg;

      public:
        /// Invalid surface
        Surface();
        /// New reference
        Surface(const Surface &o) = delete;
        Surface &operator=(const Surface &o) = delete;
        Surface(Surface &&o);
        Surface &operator=(Surface &&o);
        /// Decrease reference count of this object, only destroyed when
        /// refcount is <= 0
        ~Surface();

        /// Create a surface of width and height on this device
        static Surface Create(const Device &device, uint32_t w, uint32_t h);
        /// Create a surface of width and height on this device with multisample count
        static Surface Create(const Device &device, uint32_t w, uint32_t h, VkSampleCountFlags sampleCount);
        /// Create surface from file path
        static Surface CreateFromFile(const Device &device, const std::string &path);
        /// Create surface for VkhImage (Vulkan helper, used by vkvg)
        static Surface CreateForVkhImage(const Device &device, void *vkh_image);
        /// Create surface from in memory bitmap in RGBA8 format
        static Surface CreateFromBitmap(const Device &device, uint8_t *img, uint32_t width, uint32_t height);

        /// Status of this surface
        vkvg_status_t Status() const;
        /// Increase reference count of this Surface
        Surface Reference() const;
        /// Get reference count of this Surface
        uint32_t GetReferenceCount() const;
        /// Get backing Vulkan Image of this surface
        VkImage GetVkImage() const;
        /// Get backing Vulkan Format of this surface
        VkFormat GetVkFormat() const;
        /// Clear this surface
        void Clear();
        /// Get width of this surface
        uint32_t GetWidth() const;
        /// Get height of this surface
        uint32_t GetHeight() const;
        /// Set density / DPI of this surface
        void SetDpy(int hdpy, int vdpy);
        /// Get density / DPI of this surface
        void GetDpy(int &hdpy, int &vdpy) const;
        /// Encode the content of this surface as PNG and write to this path
        vkvg_status_t WriteToPng(const std::string &path) const;
        /// Copy the content of this surface into specified CPU memory ( must be large enough )
        vkvg_status_t WriteToMemory(uint8_t *const bitmap) const;
        /// Resolve multisampling if the device is created with `deferredResolve` set to false
        void Resolve();
    };

    /**
     * Handle for fonts with specific size
     */
    struct Font {
      private:
        VkvgFont _p;
        explicit Font(VkvgFont f);

        friend Surface;
        friend Device;
        friend Context;
        friend Pattern;
        friend Text;

      public:
        /// Invalid font
        Font();
        /// New reference
        Font(const Font &o) = delete;
        Font(Font &&o);
        Font operator=(const Font &o) = delete;
        Font &operator=(Font &&o);
        /// Decrease reference count of this object, only destroyed when
        /// refcount is <= 0
        ~Font();

        /// Create a font using FontConfig
        static Font Create(const Surface &surface, const std::string &query, float pt);
        /// Create a font from this file size, face_index if font is a variable font.
        static Font Create(const Surface &surface, const std::string &path, int face_index, float pt);

        /// Get backing font face data used in the backend
        void *GetFace();
        /// Get reference count of this Font
        uint32_t GetReferenceCount() const;
        /// Increase reference count of this Font
        Font Reference();
        /// Status of this Font
        vkvg_status_t Status();
    };

    /**
     * Handle for texts
     */
    struct Text {
      private:
        VkvgText _p;
        explicit Text(VkvgText _p);

        friend Surface;
        friend Device;
        friend Context;
        friend Pattern;
        friend Font;

      public:
        Text();
        /// Decrease reference count of this object, only destroyed when
        /// refcount is <= 0
        void Destroy();

        /// Encapsulate text for drawing
        static Text CreateText(const Context &ctx, const std::string &utf8);
        /// Encapsulate text for drawing, using memory buffer with specific length
        static Text CreateText(const Context &ctx, const char *utf8, uint32_t length);

        /// Get the extent / size of the entire text based on the active font in the Context this
        /// Text is made for
        void GetExtent(TextExtents &extents) const;
        /// Get glyph count found in Context's active Font
        uint32_t GetGlyphCount();
        /// Get Context's active Font glyph info at specific index
        GlyphInfo operator[](const uint32_t &at) const;
    };

    /**
     * Handle to contain images with configurable parameters
     */
    struct Pattern {
      private:
        VkvgPattern _p;
        explicit Pattern(VkvgPattern _p);

        friend Surface;
        friend Device;
        friend Context;
        friend Text;
        friend Font;

      public:
        /// Invalid pattern
        Pattern();
        Pattern(const Pattern &o);
        Pattern(Pattern &&o);
        Pattern operator=(const Pattern &o);
        Pattern &operator=(Pattern &&o);
        /// Decrease reference count of this object, only destroyed when
        /// refcount is <= 0
        ~Pattern();
        /// Status of this Pattern
        vkvg_status_t Status();
        /// Increase reference count of this Pattern
        Pattern Reference();
        /// Get reference count of this Pattern
        uint32_t GetReferenceCount();

        /// Create pattern for this surface so it can be rendered using more parameters
        static Pattern CreateForSurface(const Surface &surface);
        /// Create linear gradient pattern
        static Pattern CreateLinear(float x0, float y0, float x1, float y1);
        /// Update linear gradient pattern
        vkvg_status_t EditLinear(float x0, float y0, float x1, float y1);
        /// Get linear points
        vkvg_status_t GetLinearPoints(float &x0, float &y0, float &x1, float &y1) const;
        /// Create radial gradient pattern
        static Pattern CreateRadial(float cx0, float cy0, float r0, float cx1, float cy1, float r1);
        /// Update radial gradient pattern
        vkvg_status_t EditRadial(float cx0, float cy0, float r0, float cx1, float cy1, float r1);
        /// Get the amount color stops in this pattern, only valid for gradients
        vkvg_status_t GetColorStopCount(uint32_t &count) const;
        /// Get the color and offset of color stop in this index
        vkvg_status_t GetColorStopRgba(uint32_t index, float &offset, float &r, float &g, float &b, float &a) const;
        /// Add color stop
        vkvg_status_t AddColorStop(float offset, float r, float g, float b, float a);
        /// Set pattern extend
        void SetExtend(Extend extend);
        /// Set rendering filter
        void SetFilter(vkvg_filter_t filter);
        /// Get pattern extend
        Extend GetExtend() const;
        /// Get rendering filter
        vkvg_filter_t GetFilter() const;
        /// Get type of this pattern
        vkvg_pattern_type_t GetType() const;
        /// Set transform matrix of this pattern
        void SetMatrix(const vkvg_matrix_t *matrix);
        /// Get transform matrix of this pattern
        void GetMatrix(vkvg_matrix_t *matrix) const;
    };

    /**
     * Context to draw on Surface
     */
    struct Context {
      private:
        VkvgContext _p;
        explicit Context(VkvgContext _p);

        friend Surface;
        friend Device;
        friend Pattern;
        friend Text;
        friend Font;
        friend Svg;

      public:
        /// Invalid context
        Context();
        Context(const Context &o);
        Context(Context &&o);
        Context operator=(const Context &o);
        Context &operator=(Context &&o);
        /// Decrease reference count of this object, only destroyed when
        /// refcount is <= 0
        ~Context();
        /// Create context to work with this surface
        static Context Create(const Surface &sfc);

        /// Status of this Context
        vkvg_status_t Status() const;
        /// Convert status to string
        static std::string StatusToString(vkvg_status_t);
        /// Get reference count of this Context
        Context Reference() const;
        /// Get reference count of this Pattern
        uint32_t GetReferenceCount() const;

        // Perform pending drawing commands on this context
        void Flush();
        // Begin a new path
        void NewPath();
        // Close last path
        void ClosePath();
        // Begin a new sub path
        void NewSubPath();
        // Get extent of the surface that backs this context
        void PathExtents(float &x1, float &y1, float &x2, float &y2);
        // Get current point
        void GetCurrentPoint(float &x, float &y);
        // Add line to this coordinate for the current path in this context
        void LineTo(float x, float y, bool relative = false);
        // Move path current point of the current path in this context
        void MoveTo(float x, float y, bool relative = false);
        // Add circular arc to current path in this context
        void Arc(float xc, float yc, float radius, float a1, float a2, bool negative = false);
        // Add bezier curve to current path in this context
        void CurveTo(float x1, float y1, float x2, float y2, float x3, float y3, bool relative = false);
        // Add quadratic curve to current path in this context
        void QuadraticTo(float x1, float y1, float x2, float y2, bool relative = false);
        // Add rectangle to subpath to this context
        vkvg_status_t Rectangle(float x, float y, float w, float h);
        // Add rounded rectangle to subpath to this context
        vkvg_status_t RoundedRectangle(float x, float y, float w, float h, float radius);
        // Add rounded rectangle to subpath to this context, with per-axis radius control
        void RoundedRectangle(float x, float y, float w, float h, float rx, float ry);
        // Add ellipse to subpath to this context
        void Ellipse(float rX, float rY, float x, float y, float rotation);
        // Add elliptic arc to current path in this context
        void EllipticArcTo(float x, float y, bool large_arc, bool sweep, float rx, float ry, float phi,
                           bool relative = false);
        /// Draw stroke of the shape of current active path
        /// @param preserve - do not clear path
        void Stroke(bool preserve = false);
        /// Fill the shape of current active path
        /// @param preserve - do not clear path
        void Fill(bool preserve = false);
        /// Fill context with source color, mostly used with Clip
        void Paint();
        /// Clear context
        void Clear();
        /// Remove all clip region
        void ResetClip();
        /// Use current path as clip region
        void Clip(bool preserve = false);
        /// Set drawing opacity
        void SetOpacity(float opacity);
        /// Get drawing opacity
        float GetOpacity() const;
        /// Set color to draw with, 0xAABBGGRR
        /// You can also use CreateRgba macro
        void SetSourceColor(uint32_t c);
        /// Set color to draw with, using color name
        // void SetSourceColor(const std::string &name);
        /// Set color to draw with, RGBA 0.0f - 1.0f
        void SetSourceColor(float r, float g, float b, float a);
        /// Set color to draw with, RGB 0.0f - 1.0f
        void SetSourceColor(float r, float g, float b);
        /// Use surface as fill and stroke
        void SetSourceSurface(const Surface &surface, float x, float y);
        /// Use pattern as fill and stroke
        void SetSource(const Pattern &pattern);
        /// Set stroke line width
        void SetLineWidth(float width);
        /// Set line join miter limit
        void SetMiterLimit(float limit);
        /// Get line join miter limit
        float GetMiterLimit() const;
        /// Set the shape of stroke line endings
        void SetLineCap(vkvg_line_cap_t cap);
        /// Set the shape of stroke line joins
        void SetLineJoin(vkvg_line_join_t join);
        /// Set how to blend source color with the one on the context
        void SetOperator(vkvg_operator_t op);
        /// Set how to fill overlapping paths
        void SetFillRule(vkvg_fill_rule_t rule);
        /// Set dash configuration for strokes
        void SetDash(std::vector<float> dashes, float offset);
        /// Get dash configuration for strokes
        void GetDash(std::vector<float> &dashes, float &offset) const;
        /// Get stroke line width
        float GetLineWidth() const;

        /// Get the shape of stroke line endings
        vkvg_line_cap_t GetLineCap(vkvg_line_cap_t cap) const;
        /// Get the shape of stroke line joins
        vkvg_line_join_t GetLineJoin(vkvg_line_join_t join) const;
        /// Get how to blend source color with the one on the context
        vkvg_operator_t GetOperator(vkvg_operator_t op) const;
        /// Get how to fill overlapping paths
        vkvg_fill_rule_t GetFillRule(vkvg_fill_rule_t rule) const;
        /// Get active pattern source
        Pattern GetSource() const;
        /// Get backing surface
        Surface GetTarget() const;
        /// Check if context has current drawing point
        bool HasCurrentPoint() const;
        /// Save current states
        void Save();
        /// Restore stats
        void Restore();
        /// Translate point location for subsequent drawing operation
        void Translate(float x, float y);
        /// Scale point location for subsequent drawing operation
        void Scale(float sx, float sy);
        /// Rotate point location for subsequent drawing operation
        void Rotate(float radian);
        /// Transform subsequent drawing operation with raw matrix
        void Transform(const vkvg_matrix_t *matrix);
        /// Set subsequent drawing operation matrix
        void SetMatrix(const vkvg_matrix_t *matrix);
        /// Get subsequent drawing operation matrix
        void GetMatrix(vkvg_matrix_t *matrix);
        /// Reset matrix to identity
        void IdentityMatrix();
        /// Select font face using registered name (usually from TTF, or
        /// for manually registered font, the font name specified during load)
        void SelectFontFace(const std::string &face);
        /// Load font from path with specified size
        void LoadFontFromPath(const std::string &path, uint32_t pt);
        /// Set current font size
        void SetFontSize(uint32_t size);
        /// Set current text drawing direction
        void SetTextDirection(vkvg_direction_t direction);
        /// Set active font
        void SetFont(const Font &font);
        /// Get active font
        Font GetFont() const;
        /// Draw text
        void ShowText(const std::string &utf8);
        /// Measure the extent of text
        void GetTextExtents(const std::string &utf8, TextExtents &extents);
        /// Measure the extent of font
        void GetFontExtents(FontExtents &extents);
        /// Draw text encapsulated in the Text type
        void RenderText(const Text &txt);
    };

} // namespace vkvg
