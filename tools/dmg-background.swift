// Draws the DMG window background: Soft Serve on the left, an arrow, Applications on the right.
//   swift tools/dmg-background.swift <out.png> <scale>
// The icons themselves are placed by tools/make-dmg.sh at x 160 and 480, y 190 (window 640 x 400).
import AppKit

let args = CommandLine.arguments
let out = args.count > 1 ? args[1] : "background.png"
let scale = args.count > 2 ? CGFloat(Double(args[2]) ?? 1) : 1
let w: CGFloat = 640, h: CGFloat = 400

let rep = NSBitmapImageRep(bitmapDataPlanes: nil, pixelsWide: Int(w * scale), pixelsHigh: Int(h * scale),
                           bitsPerSample: 8, samplesPerPixel: 4, hasAlpha: true, isPlanar: false,
                           colorSpaceName: .deviceRGB, bytesPerRow: 0, bitsPerPixel: 0)!
rep.size = NSSize(width: w, height: h)
NSGraphicsContext.saveGraphicsState()
NSGraphicsContext.current = NSGraphicsContext(bitmapImageRep: rep)

func hex(_ v: UInt32, _ a: CGFloat = 1) -> NSColor {
    NSColor(srgbRed: CGFloat((v >> 16) & 255) / 255, green: CGFloat((v >> 8) & 255) / 255, blue: CGFloat(v & 255) / 255, alpha: a)
}
let cream = hex(0xFFF8EC), ink = hex(0x2B160E), red = hex(0xE5170F)

// A soft gradient, like the plugin: vanilla to strawberry, top to bottom.
NSGradient(colors: [hex(0xFFF8EC), hex(0xF6EBD9), hex(0xF7D3D3)])!.draw(in: NSRect(x: 0, y: 0, width: w, height: h), angle: -90)

func text(_ s: String, _ size: CGFloat, _ weight: NSFont.Weight, _ color: NSColor, y: CGFloat) {
    let p = NSMutableParagraphStyle(); p.alignment = .center
    let a: [NSAttributedString.Key: Any] = [.font: NSFont.systemFont(ofSize: size, weight: weight), .foregroundColor: color, .paragraphStyle: p]
    NSAttributedString(string: s, attributes: a).draw(in: NSRect(x: 0, y: y, width: w, height: size * 1.5))
}
// Flipped coordinates are not used: y counts from the bottom.
text("Drag Soft Serve to Applications", 22, .heavy, ink, y: h - 62)
text("Then open it from Applications and press Install.  Uninstall is in the same app.", 12, .medium, ink.withAlphaComponent(0.65), y: 34)

// The arrow between the two icons (icon centres at y = 400 - 190 = 210 from the bottom).
let arrow = NSBezierPath()
let y: CGFloat = 214
arrow.move(to: NSPoint(x: 250, y: y)); arrow.line(to: NSPoint(x: 378, y: y))
arrow.lineWidth = 6; arrow.lineCapStyle = .round
red.setStroke(); arrow.stroke()
let head = NSBezierPath()
head.move(to: NSPoint(x: 394, y: y)); head.line(to: NSPoint(x: 370, y: y + 16)); head.line(to: NSPoint(x: 370, y: y - 16)); head.close()
red.setFill(); head.fill()
_ = cream

NSGraphicsContext.restoreGraphicsState()
try! rep.representation(using: .png, properties: [:])!.write(to: URL(fileURLWithPath: out))
