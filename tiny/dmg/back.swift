// The picture behind the icons of the disk image: 640 x 400 points, for both kinds of screen. swift back.swift marcellus.ttf OUT
import AppKit
let a = CommandLine.arguments; CTFontManagerRegisterFontsForURL(URL(fileURLWithPath: a[1]) as CFURL, .process, nil)
let W = 640.0, H = 400.0, ink = NSColor(srgbRed: 0.08, green: 0.095, blue: 0.10, alpha: 1)
for s in [1.0, 2.0] {
  let r = NSBitmapImageRep(bitmapDataPlanes: nil, pixelsWide: Int(W * s), pixelsHigh: Int(H * s), bitsPerSample: 8, samplesPerPixel: 4, hasAlpha: true, isPlanar: false, colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0)!
  r.size = NSSize(width: W, height: H); NSGraphicsContext.saveGraphicsState(); NSGraphicsContext.current = NSGraphicsContext(bitmapImageRep: r)
  NSColor(srgbRed: 0.965, green: 0.972, blue: 0.976, alpha: 1).setFill(); NSRect(x: 0, y: 0, width: W, height: H).fill()
  let t = NSAttributedString(string: "Drag Theseus to Applications", attributes: [.font: NSFont(name: "Marcellus-Regular", size: 34)!, .foregroundColor: ink, .kern: -0.9]); let z = t.size(); t.draw(at: NSPoint(x: (W - z.width) / 2, y: H - 62 - z.height / 2))
  ink.setFill(); NSRect(x: 40, y: H - 104, width: W - 80, height: 1).fill()
  let p = NSBezierPath(); p.lineWidth = 3; p.lineCapStyle = .round; p.lineJoinStyle = .round; let y = H - 226.0; p.move(to: NSPoint(x: 278, y: y)); p.line(to: NSPoint(x: 362, y: y)); p.move(to: NSPoint(x: 346, y: y + 15)); p.line(to: NSPoint(x: 362, y: y)); p.line(to: NSPoint(x: 346, y: y - 15)); NSColor(srgbRed: 0.12, green: 0.39, blue: 0.77, alpha: 1).setStroke(); p.stroke()
  NSGraphicsContext.restoreGraphicsState(); try! r.representation(using: .png, properties: [:])!.write(to: URL(fileURLWithPath: a[2] + (s == 1 ? "/back.png" : "/back@2x.png")))
}
