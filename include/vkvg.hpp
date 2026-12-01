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
    typedef vkvg_device_create_info_t DeviceCreateInfo;
    typedef vkvg_text_extents_t TextExtents;
    typedef vkvg_font_extents_t FontExtents;
    typedef vkvg_glyph_info_t GlyphInfo;
    typedef vkvg_extend_t Extend;

    struct Device {
      private:
        VkvgDevice _p;
        explicit Device(VkvgDevice _p);

        friend Surface;
        friend Context;
        friend Pattern;
        friend Text;
        friend Font;

      public:
        ~Device();

        static Device Create(DeviceCreateInfo &info);
        vkvg_status_t Status() const;
        Device Reference() const;
        uint32_t GetReferenceCount() const;

        static void GetRequiredExtensions(const char **pExtensions, uint32_t *pExtCount);
        static void GetRequiredExtensions(std::vector<std::string> &extensions);
        static vkvg_status_t GetRequiredDeviceExtensions(VkPhysicalDevice phy, const char **pExtensions,
                                                         uint32_t *pExtCount);
        static vkvg_status_t GetRequiredDeviceExtensions(VkPhysicalDevice phy, std::vector<std::string> &extensions);
        static void GetDeviceRequirements(VkPhysicalDeviceFeatures *pEnabledFeatures);
    };

    struct Surface {
      private:
        VkvgSurface _p;

        explicit Surface(VkvgSurface _p);

        friend Device;
        friend Context;
        friend Pattern;
        friend Text;
        friend Font;

      public:
        ~Surface();

        static Surface Create(const Device &device, uint32_t w, uint32_t h);
        static Surface Create(const Device &device, uint32_t w, uint32_t h, VkSampleCountFlags sampleCount);
        static Surface CreateFromFile(const Device &device, const std::string &path);
        static Surface CreateForVkhImage(const Device &device, void *vkh_image);
        static Surface CreateFromBitmap(const Device &device, uint8_t *img, uint32_t width, uint32_t height);

        vkvg_status_t Status() const;
        Surface Reference() const;
        uint32_t GetReferenceCount() const;
        VkImage GetVkImage() const;
        VkFormat GetVkFormat() const;
        void Clear();
        uint32_t GetWidth() const;
        uint32_t GetHeight() const;
        void SetDpy(int hdpy, int vdpy);
        void GetDpy(int &hdpy, int &vdpy) const;
        vkvg_status_t WriteToPng(const std::string &path) const;
        vkvg_status_t WriteToMemory(uint8_t *const bitmap) const;
        void Resolve();
    };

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
        ~Font();

        static Font Create(const Surface &surface, const std::string &query, float pt);
        static Font Create(const Surface &surface, const std::string &path, int face_index, float pt);

        void *GetFace();
        uint32_t GetReferenceCount() const;
        Font Reference();
        vkvg_status_t Status();
    };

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
        ~Text();

        static Text CreateText(const Context &ctx, const std::string &utf8);
        static Text CreateText(const Context &ctx, const char *utf8, uint32_t length);

        void GetExtent(TextExtents &extents) const;
        uint32_t GetGlyphCount();
        GlyphInfo operator[](const uint32_t &at) const;
    };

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
        ~Pattern();
        vkvg_status_t Status();
        Pattern Reference();
        uint32_t GetReferenceCount();

        static Pattern CreateForSurface(const Surface &surface);
        static Pattern CreateLinear(float x0, float y0, float x1, float y1);
        vkvg_status_t EditLinear(float x0, float y0, float x1, float y1);
        vkvg_status_t GetLinearPoints(float &x0, float &y0, float &x1, float &y1) const;
        static Pattern CreateRadial(float cx0, float cy0, float r0, float cx1, float cy1, float r1);
        vkvg_status_t EditRadial(float cx0, float cy0, float r0, float cx1, float cy1, float r1);
        vkvg_status_t GetColorStopCount(uint32_t &count) const;
        vkvg_status_t GetColorStopRgba(uint32_t index, float &offset, float &r, float &g, float &b, float &a) const;
        vkvg_status_t AddColorStop(float offset, float r, float g, float b, float a);
        void SetExtend(Extend extend);
        void SetFilter(vkvg_filter_t filter);
        Extend GetExtend() const;
        vkvg_filter_t GetFilter() const;
        vkvg_pattern_type_t GetType() const;
        void SetMatrix(const vkvg_matrix_t *matrix);
        void GetMatrix(vkvg_matrix_t *matrix) const;
    };

    struct Context {
      private:
        VkvgContext _p;
        explicit Context(VkvgContext _p);

        friend Surface;
        friend Device;
        friend Pattern;
        friend Text;
        friend Font;

      public:
        ~Context();
        static Context Create(const Surface &sfc);

        vkvg_status_t Status() const;
        static std::string StatusToString(vkvg_status_t);
        Context Reference() const;
        uint32_t GetReferenceCount() const;
        void Flush();
        void NewPath();
        void ClosePath();
        void NewSubPath();
        void PathExtents(float &x1, float &y1, float &x2, float &y2);
        void GetCurrentPoint(float &x, float &y);
        void LineTo(float x, float y, bool relative = false);
        void MoveTo(float x, float y, bool relative = false);
        void Arc(float xc, float yc, float radius, float a1, float a2, bool negative = false);
        void CurveTo(float x1, float y1, float x2, float y2, float x3, float y3, bool relative = false);
        void QuadraticTo(float x1, float y1, float x2, float y2, bool relative = false);
        vkvg_status_t Rectangle(float x, float y, float w, float h);
        vkvg_status_t RoundedRectangle(float x, float y, float w, float h, float radius);
        void RoundedRectangle(float x, float y, float w, float h, float rx, float ry);
        void Ellipse(float rX, float rY, float x, float y, float rotation);
        void EllipticArcTo(float x, float y, bool large_arc, bool sweep, float rx, float ry, float phi,
                           bool relative = false);
        void Stroke(bool preserve = false);
        void Fill(bool preserve = false);
        void Paint();
        void Clear();
        void ResetClip();
        void Clip(bool preserve = false);
        void SetOpacity(float opacity);
        float GetOpacity() const;
        void SetSourceColor(uint32_t c);
        // void SetSourceColor(const std::string &name);
        void SetSourceColor(float r, float g, float b, float a);
        void SetSourceColor(float r, float g, float b);
        void SetSourceSurface(const Surface &surface, float x, float y);
        void SetSource(const Pattern &pattern);
        void SetLineWidth(float width);
        void SetMiterLimit(float limit);
        float GetMiterLimit() const;
        void SetLineCap(vkvg_line_cap_t cap);
        void SetLineJoin(vkvg_line_join_t join);
        void SetOperator(vkvg_operator_t op);
        void SetFillRule(vkvg_fill_rule_t rule);
        void SetDash(std::vector<float> dashes, float offset);
        void GetDash(std::vector<float> &dashes, float &offset) const;
        float GetLineWidth() const;

        vkvg_line_cap_t GetLineCap(vkvg_line_cap_t cap) const;
        vkvg_line_join_t GetLineJoin(vkvg_line_join_t join) const;
        vkvg_operator_t GetOperator(vkvg_operator_t op) const;
        vkvg_fill_rule_t GetFillRule(vkvg_fill_rule_t rule) const;
        Pattern GetSource() const;
        Surface GetTarget() const;
        bool HasCurrentPoint() const;
        void Save();
        void Restore();
        void Translate(float x, float y);
        void Scale(float sx, float sy);
        void Rotate(float radian);
        void Transform(const vkvg_matrix_t *matrix);
        void SetMatrix(const vkvg_matrix_t *matrix);
        void GetMatrix(vkvg_matrix_t *matrix);
        void IdentityMatrix();
        void SelectFontFace(const std::string &face);
        void LoadFontFromPath(const std::string &path, uint32_t size);
        void SetFontSize(uint32_t size);
        void SetTextDirection(vkvg_direction_t direction);
        void SetFont(const Font &font);
        Font GetFont() const;
        void ShowText(const std::string &utf8);
        void GetTextExtents(const std::string &utf8, TextExtents &extents);
        void GetFontExtents(FontExtents &extents);
        void RenderText(const Text &txt);
    };

} // namespace vkvg
