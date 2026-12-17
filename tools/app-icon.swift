// Draws Soft Serve's app icon: a soft, swirled gradient in a rounded square, like the plugin's picture.
//   swift tools/app-icon.swift <out.iconset folder>     then: iconutil -c icns <folder> -o installer/AppIcon.icns
// Colors are Strawberry, Vanilla Bean and Blue Raspberry from the Classics tub.
import AppKit

let out = CommandLine.arguments.count > 1 ? CommandLine.arguments[1] : "AppIcon.iconset"
try? FileManager.default.createDirectory(atPath: out, withIntermediateDirectories: true)

func hex(_ v: UInt32) -> NSColor {
    NSColor(srgbRed: CGFloat((v >> 16) & 255) / 255, green: CGFloat((v >> 8) & 255) / 255, blue: CGFloat(v & 255) / 255, alpha: 1)
}

func draw(_ px: Int) -> Data {
    let rep = NSBitmapImageRep(bitmapDataPlanes: nil, pixelsWide: px, pixelsHigh: px, bitsPerSample: 8, samplesPerPixel: 4,
                               hasAlpha: true, isPlanar: false, colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0)!
    rep.size = NSSize(width: 1024, height: 1024)     // draw in 1024 units at any pixel size
    NSGraphicsContext.saveGraphicsState()
    NSGraphicsContext.current = NSGraphicsContext(bitmapImageRep: rep)
    NSGraphicsContext.current!.imageInterpolation = .high

    // Apple's icon grid: an 824 square with ~185 corner radius, centred on 1024.
    let tile = NSRect(x: 100, y: 100, width: 824, height: 824)
    let shape = NSBezierPath(roundedRect: tile, xRadius: 185, yRadius: 185)
    NSGraphicsContext.saveGraphicsState()
    shape.addClip()
    NSGradient(colors: [hex(0xFFF8EC), hex(0xF6EBD9), hex(0xF7B6C2)])!.draw(in: tile, angle: -60)

    // Soft blobs: big blurred discs, the way the shader melts color into color.
    func blob(_ c: NSColor, _ x: CGFloat, _ y: CGFloat, _ r: CGFloat) {
        let g = NSGradient(colors: [c.withAlphaComponent(0.9), c.withAlphaComponent(0.45), c.withAlphaComponent(0)],
                           atLocations: [0, 0.5, 1], colorSpace: .sRGB)!
        g.draw(fromCenter: NSPoint(x: x, y: y), radius: 0, toCenter: NSPoint(x: x, y: y), radius: r, options: [])
    }
    blob(hex(0xE8586E), 300, 330, 520)    // strawberry
    blob(hex(0x1E6BFF), 780, 260, 480)    // blue raspberry
    blob(hex(0x8FD3FF), 720, 800, 420)
    blob(hex(0xFFF8EC), 380, 760, 420)    // vanilla
    blob(hex(0xE5170F), 560, 160, 300)    // the brand red, low and soft

    // The swirl: one soft cream stroke curling in.
    let s = NSBezierPath()
    s.move(to: NSPoint(x: 250, y: 520))
    s.curve(to: NSPoint(x: 700, y: 640), controlPoint1: NSPoint(x: 330, y: 820), controlPoint2: NSPoint(x: 640, y: 830))
    s.curve(to: NSPoint(x: 520, y: 400), controlPoint1: NSPoint(x: 760, y: 470), controlPoint2: NSPoint(x: 620, y: 360))
    s.curve(to: NSPoint(x: 470, y: 560), controlPoint1: NSPoint(x: 420, y: 430), controlPoint2: NSPoint(x: 420, y: 540))
    s.lineWidth = 56; s.lineCapStyle = .round
    hex(0xFFF8EC).withAlphaComponent(0.85).setStroke(); s.stroke()
    NSGraphicsContext.restoreGraphicsState()

    // A faint edge so it reads on white and on dark.
    hex(0x2B160E).withAlphaComponent(0.12).setStroke(); shape.lineWidth = 4; shape.stroke()
    NSGraphicsContext.restoreGraphicsState()
    return rep.representation(using: .png, properties: [:])!
}

for (name, px) in [("16x16", 16), ("16x16@2x", 32), ("32x32", 32), ("32x32@2x", 64), ("128x128", 128),
                   ("128x128@2x", 256), ("256x256", 256), ("256x256@2x", 512), ("512x512", 512), ("512x512@2x", 1024)] {
    try! draw(px).write(to: URL(fileURLWithPath: "\(out)/icon_\(name).png"))
}
