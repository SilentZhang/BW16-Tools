# 字库裁剪工具：扫描固件源码字符串字面量，生成只含实际用字的 12px 点阵子集。
# 用法：powershell -File tools/fontgen.ps1
# 输出：src/BW16-Tools/mini_font_data.h（自动被 mini_u8g2.h 引用）
# 依赖：Windows 系统宋体（SimSun），无需第三方工具。

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$srcDir = Join-Path $root 'src\BW16-Tools'
$outHeader = Join-Path $srcDir 'mini_font_data.h'
$preview = Join-Path $env:TEMP 'bw16_font_preview.png'

Add-Type -AssemblyName System.Drawing

$cs = @'
using System;
using System.Collections.Generic;
using System.Drawing;
using System.Drawing.Text;
using System.IO;
using System.Text;
using System.Text.RegularExpressions;

public static class FontGen {
    class Glyph {
        public int code;
        public int offset;
        public int width;
        public int advance;
        public bool[,] bits;
    }

    public static void Run(string srcDir, string outHeader, string previewPath) {
        var codes = new SortedSet<int>();
        for (int i = 32; i < 127; i++) codes.Add(i);

        foreach (string file in Directory.GetFiles(srcDir, "*.*", SearchOption.AllDirectories)) {
            string ext = Path.GetExtension(file).ToLowerInvariant();
            if (ext != ".ino" && ext != ".h" && ext != ".hpp" && ext != ".cpp" && ext != ".c") continue;
            if (file.Replace('\\', '/').Contains("/WebPages/")) continue; // 网页中文由浏览器渲染
            if (Path.GetFileName(file) == "mini_font_data.h") continue;

            string text = File.ReadAllText(file, Encoding.UTF8);
            foreach (Match m in Regex.Matches(text, "\"((?:\\\\.|[^\"\\\\])*)\"")) {
                string s = m.Groups[1].Value;
                for (int i = 0; i < s.Length; i++) {
                    int cp;
                    if (char.IsHighSurrogate(s[i]) && i + 1 < s.Length && char.IsLowSurrogate(s[i + 1])) {
                        cp = char.ConvertToUtf32(s[i], s[i + 1]);
                        i++;
                    } else {
                        cp = s[i];
                    }
                    if (cp < 128 || cp > 0xFFFF) continue;  // emoji 超出单色点阵字体范围
                    if (cp == 0xFE0F) continue;             // variation selector
                    if (cp >= 0xE000 && cp <= 0xF8FF) continue;
                    codes.Add(cp);
                }
            }
        }

        FontFamily family;
        try { family = new FontFamily("SimSun"); }
        catch { family = new FontFamily("Microsoft YaHei"); }
        using (Font font = new Font(family, 12f, FontStyle.Regular, GraphicsUnit.Pixel)) {
            int em = family.GetEmHeight(FontStyle.Regular);
            int ascent = (int)Math.Round(family.GetCellAscent(FontStyle.Regular) * 12.0 / em);
            int lineH = (int)Math.Ceiling(family.GetLineSpacing(FontStyle.Regular) * 12.0 / em);
            if (lineH < 12) lineH = 12;
            if (ascent > lineH) ascent = lineH;

            int bmpW = 24;
            var glyphs = new List<Glyph>();
            var warnings = new List<string>();
            int offset = 0;

            foreach (int cp in codes) {
                string ch = char.ConvertFromUtf32(cp);
                var bits = new bool[bmpW, lineH];
                using (var bmp = new Bitmap(bmpW, lineH))
                using (Graphics g = Graphics.FromImage(bmp)) {
                    g.Clear(Color.Black);
                    g.TextRenderingHint = TextRenderingHint.SingleBitPerPixelGridFit;
                    g.DrawString(ch, font, Brushes.White, 0, 0, StringFormat.GenericTypographic);
                    for (int y = 0; y < lineH; y++)
                        for (int x = 0; x < bmpW; x++)
                            bits[x, y] = bmp.GetPixel(x, y).R > 127;
                }

                int minX = bmpW, maxX = -1;
                for (int y = 0; y < lineH; y++)
                    for (int x = 0; x < bmpW; x++)
                        if (bits[x, y]) { if (x < minX) minX = x; if (x > maxX) maxX = x; }

                int w = (maxX >= 0) ? maxX - minX + 1 : 0;
                if (w > 16) w = 16;
                if (w == 0 && cp != 32) warnings.Add(string.Format("U+{0:X4} {1} 渲染为空", cp, ch));

                // 全角字符保持 12px 步进，其余按实际宽度 +1 间距
                bool fullWidth = cp >= 0x2E80 || (cp >= 0x3000 && cp <= 0x303F) || (cp >= 0xFF01 && cp <= 0xFF60);
                int adv = fullWidth ? 12 : (w > 0 ? w + 1 : 6);

                var gl = new Glyph { code = cp, offset = offset, width = w, advance = adv, bits = bits };
                // bits 平移到左侧，数据只保留 w 列
                if (w > 0) {
                    var cropped = new bool[16, lineH];
                    for (int y = 0; y < lineH; y++)
                        for (int x = 0; x < w; x++)
                            cropped[x, y] = bits[minX + x, y];
                    gl.bits = cropped;
                }
                glyphs.Add(gl);
                offset += lineH * 2;
            }

            // 输出 C 头文件
            var sb = new StringBuilder();
            sb.AppendLine("// 本文件由 tools/fontgen.ps1 自动生成，请勿手工修改。");
            sb.AppendLine("// 修改界面用字后重新运行该脚本即可更新子集。");
            sb.AppendLine("#ifndef MINI_FONT_DATA_H");
            sb.AppendLine("#define MINI_FONT_DATA_H");
            sb.AppendLine("#include <stdint.h>");
            sb.AppendLine(string.Format("#define MINI_FONT_H {0}", lineH));
            sb.AppendLine(string.Format("#define MINI_FONT_ASCENT {0}", ascent));
            sb.AppendLine(string.Format("#define MINI_FONT_COUNT {0}", glyphs.Count));
            sb.AppendLine("struct MiniGlyph { uint32_t code; uint16_t offset; uint8_t w; uint8_t adv; };");
            sb.AppendLine(string.Format("const uint8_t mini_font_bitmap[{0}] = {{", offset));
            int n = 0;
            foreach (var gl in glyphs) {
                for (int y = 0; y < lineH; y++) {
                    ushort row = 0;
                    for (int x = 0; x < gl.width; x++)
                        if (gl.bits[x, y]) row |= (ushort)(0x8000 >> x);
                    sb.Append(string.Format("0x{0:X2},0x{1:X2},", row >> 8, row & 0xFF));
                    if (++n % 16 == 0) sb.AppendLine();
                }
            }
            sb.AppendLine("};");
            sb.AppendLine("const MiniGlyph mini_font_glyphs[MINI_FONT_COUNT] = {");
            foreach (var gl in glyphs)
                sb.AppendLine(string.Format("  {{0x{0:X4},{1},{2},{3}}},", gl.code, gl.offset, gl.width, gl.advance));
            sb.AppendLine("};");
            sb.AppendLine("#endif");
            File.WriteAllText(outHeader, sb.ToString(), new UTF8Encoding(false));

            // 预览图：白底黑字，便于核对字模质量
            int scale = 3, cols = 16, cellW = 14, cellH = lineH + 2;
            int rows = (glyphs.Count + cols - 1) / cols;
            using (var pv = new Bitmap(cols * cellW * scale, rows * cellH * scale))
            using (Graphics g = Graphics.FromImage(pv)) {
                g.Clear(Color.White);
                for (int i = 0; i < glyphs.Count; i++) {
                    var gl = glyphs[i];
                    int ox = (i % cols) * cellW, oy = (i / cols) * cellH;
                    for (int y = 0; y < lineH; y++)
                        for (int x = 0; x < gl.width; x++)
                            if (gl.bits[x, y])
                                g.FillRectangle(Brushes.Black, (ox + x) * scale, (oy + y) * scale, scale, scale);
                }
                pv.Save(previewPath, System.Drawing.Imaging.ImageFormat.Png);
            }

            Console.WriteLine("glyphs={0}, bitmap={1} bytes, total~{2} bytes, ascent={3}, lineH={4}",
                glyphs.Count, offset, offset + glyphs.Count * 8, ascent, lineH);
            Console.WriteLine("header: " + outHeader);
            Console.WriteLine("preview: " + previewPath);
            if (warnings.Count > 0) Console.WriteLine("WARNINGS:\n" + string.Join("\n", warnings.ToArray()));
        }
    }
}
'@

Add-Type -TypeDefinition $cs -ReferencedAssemblies 'System', 'System.Core', 'System.Drawing'
[FontGen]::Run($srcDir, $outHeader, $preview)
