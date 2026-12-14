#!/usr/bin/env python3
# Writes flavours/candidates/*.txt - the M6 draft flavours for the cut at stop F.
# One line per candidate: "NNN softserve1 / Name / colours / soft N / grain N / move N".
# Numbers run 001.. across all tubs so the cut can be answered with numbers.
# Edit the lists here, run it, then: node tools/sheet.mjs candidates
import os

TUBS = [
 ("Classics", [
  ("Vanilla Bean", "F6EBD9 EED9B7 FFF8EC D9C2A0 3A2A1E", 70, 20, 30),
  ("Chocolate", "2B160E 4A2617 7A4328 C08457 1A0C07", 55, 25, 30),
  ("Strawberry", "F7B6C2 E8586E FFE3E8 C73650 8A1F35", 65, 15, 40),
  ("Mint Chip", "BDF2D5 7FD9AE E9FFF3 3E2A1F 5BBF94", 60, 20, 35),
  ("Blue Raspberry", "0A1F5C 1E6BFF 8FD3FF F6F1E7", 60, 20, 35),
  ("Pistachio", "B8C98A DDE6B8 8FA35E F2EEDD 6B7D45", 70, 15, 30),
  ("Twist", "F3E6D0 3A1F14 F7F1E6 5C3522", 45, 20, 55),
  ("Black Cherry", "1A0510 4D0B26 8E1538 D94A6A 2A0A18", 55, 25, 40),
  ("Neapolitan", "F4B6C2 FFF4E2 5A3221 E88FA1 F2E2C4 3B1F14", 50, 20, 40),
  ("Butter Pecan", "F2DDA8 D9B06A A8743A FFF1CF 6E4521", 65, 20, 30),
  ("Cookies & Cream", "F4F1EA 1C1A19 D9D4CA 3A3633 FFFFFF", 50, 30, 35),
  ("Coffee", "3B2416 7A5236 C49A6C EAD7BC 24150C", 65, 20, 30),
  ("Rum Raisin", "F1E3C6 5A2236 8C4A55 D8BF97 2E0F1C", 60, 20, 35),
  ("Rocky Road", "3A2015 F3E9DE 6B3E26 C7A27A 1E0F08", 50, 30, 45),
 ]),
 ("Sorbet", [
  ("Lemon Sorbet", "FFF3A3 FFE45C FFFBE0 F2C230 FFFFFF", 70, 10, 35),
  ("Raspberry Sorbet", "E0245E FF6F91 FFC2D1 A3123F FFE8EE", 60, 15, 40),
  ("Mango", "FFB347 FF8C1A FFD98A F26B1D FFF0C7", 65, 10, 40),
  ("Blood Orange", "C81D25 F26430 FF9E58 5E0B15 FFD0A8", 55, 15, 45),
  ("Lime", "C8F060 8FD13F EFFFB8 4E9A2A F7FFE6", 65, 10, 40),
  ("Passion Fruit", "F9C80E F86624 EA3546 662E9B FFE6A0", 50, 15, 50),
  ("Watermelon", "FF4F6D FF8FA3 2F8F4E FFD3DB 1B5E33", 55, 15, 45),
  ("Grapefruit", "FF8A80 FFB3A7 FFD9CF E85D5D FFF2EC", 70, 10, 35),
  ("Peach", "FFCBA4 FFA978 FFE6D3 F28A5B FFF5EC", 75, 10, 30),
  ("Blackcurrant", "3C0F3D 7B2A6E B44C9A E6A4D6 1E0620", 55, 20, 40),
  ("Kiwi", "9CCB3B 5E8C23 E8F5C4 3D2B1F C9E77A", 60, 15, 40),
  ("Cantaloupe", "FFB27A F7C59F FFE0C2 E88D4F FFF4E8", 75, 10, 30),
  ("Pink Lemonade", "FFD1DC FFF59D FF8FAB FFFBEA FFB3C6", 70, 10, 40),
  ("Cucumber Mint", "D8F3DC 95D5B2 F1FFF5 52B788 B7E4C7", 75, 10, 30),
 ]),
 ("Boston", [
  ("Boston Cream", "F5E6B8 E8C97A 2B160E FFF6DC 5A3221", 60, 20, 35),
  ("Jimmies", "3A1F14 FF5C8A FFD23F 3EC1D3 F6EBD9 7A4328", 45, 30, 55),
  ("Frappe", "D9BFA0 F2E6D6 8A5A3C FFF9F0 B58A66", 70, 20, 35),
  ("Common at Dusk", "1B2A4A 3E5C8A E08A5F F2C38B 0E1626", 60, 20, 35),
  ("Harbour Fog", "B8C4CC 8A9BA8 E6ECEF 5C6E7A D0D9DE", 80, 25, 25),
  ("Brownstone", "6B3A2A 9C5B43 C98B6B 3A1E15 E2C2A8", 60, 25, 30),
  ("Indian Pudding", "8A4B1F C27A3D 4A2410 E8B57E F5DEC0", 65, 20, 30),
  ("Snow Day", "FFFFFF E8EEF3 C9D6E0 F7FAFC A9BAC8", 80, 30, 25),
  ("Late Train", "0B0F1A 1F3A5F E8B04A 26150F 4A6C8F", 55, 25, 40),
  ("Brick and Ivy", "8E3B2E 2F5D3A B5654A 1D3A24 D9A38A", 55, 20, 35),
  ("Cranberry Bog", "7A0F24 B3203A E04A5F 3A0812 F2A0AE", 60, 20, 35),
  ("Maple Walnut", "C8873A F0C98A 6B3D1E FFF0D6 9A5A28", 65, 20, 30),
  ("Clam Shack", "F2E8D5 D9C3A0 8FA9B5 FFFFFF C79F6E", 70, 25, 30),
 ]),
 ("After Hours", [
  ("Last Call", "120818 3B0F45 8A1E6B E04A8C 06030A", 55, 25, 40),
  ("Espresso Martini", "120A06 3A2216 C9A27A 241309 F2E3CC", 55, 25, 35),
  ("Black Sesame", "16151A 2E2C33 4D4A54 8A8792 0A0A0D", 60, 30, 30),
  ("Midnight Fudge", "0D0604 2B140B 4E2617 1A0A05 6E3A22", 60, 25, 35),
  ("Blackberry Night", "0E0614 2A0F3D 4E1C6B 7E3FA0 05020A", 55, 25, 40),
  ("Dark Cherry Cola", "140406 3D0A12 6E1420 A62A35 08020A", 55, 25, 40),
  ("Smoke Vanilla", "1A1714 3A332C 6E6255 C9B89E 0D0B09", 65, 30, 30),
  ("Ube After Dark", "120A1F 3B1F66 6A3FA6 B39DDB 07040D", 55, 25, 40),
  ("Coal and Ember", "0A0605 2A0E08 8C2A10 E8622A 140805", 50, 30, 45),
  ("Deep Sea Salt", "04121A 0B2B3D 145A73 5FA8BF 020A0F", 60, 25, 35),
  ("Liquorice", "080808 1F1A1C 3A1F2A 5E2A3F 000000", 60, 30, 35),
  ("Wine Gum", "1A0612 5A0F2E 8E1B47 2A3F8C 0A030A", 50, 25, 45),
  ("Velvet Hour", "1C0A14 4A1430 2A1A4A 8A2A50 0A050C", 60, 25, 35),
  ("Afterglow", "0F0A1A 2E1A3F 8A3A5A E07A5A 1A0F2A", 55, 25, 40),
 ]),
 ("Neon", [
  ("Electric Lime", "0A0F05 B6FF1A 39FF88 1A3300 F2FF8A", 45, 20, 55),
  ("Hot Pink", "FF1A8C FF66B3 2A0018 FF99CC 8C004D", 50, 20, 50),
  ("Laser Lemon", "FFFF1A FFE600 1A1A00 FFF599 FF9900", 50, 15, 50),
  ("Cyber Grape", "1A0033 7A00FF D500FF 00E5FF 0A001A", 45, 20, 55),
  ("Blue Raspberry Slush", "001A66 0066FF 00E5FF 66FFFF 000A33", 45, 20, 55),
  ("Sour Apple", "66FF00 CCFF33 003300 99FF66 1AFF8C", 50, 20, 50),
  ("Tangerine Fizz", "FF5500 FF9900 FF2200 FFCC00 330A00", 50, 15, 50),
  ("Ultraviolet", "0D001A 5500FF 9933FF FF00CC 1A0033", 45, 25, 55),
  ("Glow Stick", "00FF99 00FFEE 001A12 66FFCC 00CC66", 45, 20, 55),
  ("Cotton Candy Rave", "FF33CC 33CCFF FF99EE 99E6FF 1A001A", 45, 20, 55),
  ("Fruit Punch", "FF0033 FF6600 FF0099 FFCC00 330008", 45, 20, 55),
  ("Bubblegum Shock", "FF4DD2 00E5FF FFF000 FF0080 0A0A1A", 40, 20, 60),
  ("Toxic Mint", "00FFB3 0A1A14 33FF99 B3FFE6 00805A", 45, 25, 50),
  ("Plasma", "FF0066 6600FF 00CCFF 1A0033 FF66CC", 40, 20, 60),
 ]),
 ("Pastel", [
  ("Strawberry Milk", "FFD6DE FFC2CF FFF0F3 F5A9B8 FFFFFF", 80, 10, 30),
  ("Lavender Honey", "E6DDF5 D1C2EB F5E9C9 FFF8E7 BBA8DE", 80, 10, 30),
  ("Baby Blue", "D6ECFF B8DCFF F0F8FF 9CCBF5 FFFFFF", 80, 10, 30),
  ("Pistachio Milk", "E3EDCF D2E0B3 F5F8EB C1D49A FFFFFF", 80, 10, 30),
  ("Peach Melba", "FFE0CC FFC9AD FFF3EB F7D0D9 FFB89A", 80, 10, 30),
  ("Mint Cream", "D9F7EA C2F0DC F2FFF9 A8E6CC FFFFFF", 80, 10, 30),
  ("Lilac", "EBDDF7 D9C2F0 F8F0FF C6A8E6 FFFFFF", 80, 10, 30),
  ("Butter Cake", "FFF3C4 FFE9A3 FFFBEB F5DC8A FFFFFF", 80, 10, 30),
  ("Cotton Candy", "FFC8E8 C8E8FF FFE6F5 E6F5FF FFFFFF", 75, 10, 35),
  ("Rainbow Sherbet", "FFC2D1 FFE0A3 C8F0B0 B8DCFF F0C8F0", 70, 10, 40),
  ("Matcha Latte", "D8E4BC B9CC8A F3F0E1 9CB36B E8E0C8", 75, 15, 30),
  ("Sea Glass", "CFEDE6 A8DCD1 E8F7F3 8CC7BA D6E9F0", 80, 15, 30),
  ("Rose Water", "F7D6DC EFC0C9 FDF0F2 E3A6B3 FFF8EE", 80, 10, 30),
 ]),
 ("Warm", [
  ("Caramel", "C8742A E8A45C F5D29E 8A4A18 FFF0D6", 65, 15, 35),
  ("Dulce de Leche", "B5763A D9A066 F2D3A8 7A4A22 FFEBD0", 70, 15, 30),
  ("Honeycomb", "F2A900 FFC93C FFE7A0 C47A00 5A3300", 60, 20, 40),
  ("Pumpkin Spice", "D9661F F2994A 8A3A12 F5C890 4A1E0A", 60, 20, 35),
  ("Cinnamon Roll", "A65A2E D99A6C F5E1C8 6E3618 FFF6EA", 65, 20, 35),
  ("Apricot", "F7A25C FFC48A FFE2C4 E07A3A FFF4E8", 70, 10, 35),
  ("Toffee", "8A5220 B87A3D E0B077 4A2A0E F5DDBA", 60, 20, 30),
  ("Saffron", "F5A300 FFCC33 E06A00 FFE699 7A2E00", 55, 15, 45),
  ("Brown Butter", "8C5A2B C69560 EBD2A6 5A3517 F7EBD7", 70, 20, 30),
  ("Chai", "B07C52 D8B08A F0DEC8 7A4F2E E6C9A8", 75, 20, 30),
  ("Hot Fudge Sundae", "2B120A FFF6EA 7A2E1A D91E36 F2D7B8", 50, 20, 45),
  ("Sweet Potato Pie", "C2552A E8874F F5C29A 7A2E14 FFE6CC", 65, 15, 35),
  ("Marmalade", "F27A12 FFA94D FFD299 B84A00 FFF0D9", 60, 15, 40),
  ("Ginger Snap", "9C4A1A C97B3F E8B583 5E2A0C F5DCC0", 60, 25, 35),
 ]),
 ("Cold", [
  ("Glacier", "E6F4FA B3DCEE 7FC1DE FFFFFF 4A93B8", 75, 15, 30),
  ("Blue Ice", "1E4FD9 6B9BFF B3CCFF E6EEFF 0A2266", 60, 15, 40),
  ("Frozen Lake", "0E3A5A 2A6F99 9CC9E0 E8F4FA 06202F", 65, 20, 30),
  ("Peppermint", "FFFFFF E8F7F2 C8102E 9FE0C8 FFE6EA", 55, 15, 45),
  ("Arctic Berry", "2A2F6B 5A5FB3 A8AEF0 E6E8FF 7A3F8C", 60, 15, 40),
  ("Spearmint", "A8EED6 5BD1A8 E6FFF6 1F8A66 D0F5E8", 70, 15, 35),
  ("Ice Blue Slush", "8FE3FF 3DC1F2 E0F8FF 0A8AC7 FFFFFF", 65, 15, 40),
  ("Wintergreen", "0F4D3A 2A8A66 7FD1B0 E6FFF5 062A20", 60, 20, 35),
  ("Blueberry", "2A2466 4A3F9C 8A7FD1 D9D4F5 14103A", 60, 20, 35),
  ("Sea Salt", "DCE8EE F7FAFB A9C2CE 6E8C9A FFFFFF", 80, 25, 25),
  ("Frostbite", "E8F0FF A3B8E6 5A73B3 FFFFFF 2A3A6E", 70, 20, 35),
  ("Mint Julep", "C8F0D8 8AD9AE 3FA878 F0FFF5 1E6B4A", 70, 15, 30),
  ("Icicle", "F2FAFF D0EAF7 A8D4EB FFFFFF 7FB8D6", 80, 15, 25),
  ("Cold Brew", "1A120D 3D2E24 6E5A4A A8C4D1 0D0906", 60, 25, 35),
 ]),
 ("Mono", [
  ("Milk", "FFFFFF F5F3EF E8E5DE FAF8F4", 85, 20, 25),
  ("Charcoal", "1A1A1A 2E2E2E 454545 0D0D0D", 65, 30, 30),
  ("All Strawberry", "FFD6DE F7A1B2 E8586E B32E48", 65, 15, 35),
  ("All Blueberry", "D9DEFF 9CA6F0 5A66D1 2A3399", 65, 15, 35),
  ("All Lime", "EFFFC2 C8F060 8FD13F 4E9A2A", 65, 15, 35),
  ("All Mango", "FFE6B3 FFC266 FF9E1A D96E00", 65, 15, 35),
  ("All Grape", "EAD9F5 C79BE6 9A5AD1 5E2A99", 65, 15, 35),
  ("All Mint", "E0FFF2 A8F0D2 5BD1A8 1F8A66", 65, 15, 35),
  ("All Chocolate", "C08457 8A5232 5A3221 2B160E", 65, 20, 35),
  ("Grey Matter", "D9D9D9 A6A6A6 737373 404040 F2F2F2", 70, 30, 30),
  ("All Cherry", "FFC2CC E04A5F A3122E 5E0A18", 60, 15, 40),
  ("All Ocean", "C2EEFF 66C7F2 1E8AC7 0A4A73", 65, 15, 35),
 ]),
 ("Sunrise-Sunset", [
  ("First Light", "1A1F3A 4A4A7A E8A0A0 FFD9B3 FFF2E0", 70, 15, 30),
  ("Golden Hour", "FFB347 FF8A5C FFD27F F25F5C FFF0C2", 65, 15, 35),
  ("Pink Sky", "FFB3C6 FF8FAB FFD6A5 C77DFF FFE5EC", 70, 10, 35),
  ("Dusk Sherbet", "2E2A5A 7A4A8C E07A8A FFB38A 140F2E", 60, 15, 40),
  ("Morning Fog", "E8E0DA D9CCC2 F5EFEA C2B3A8 FFFFFF", 85, 25, 25),
  ("Tequila Sunrise", "FF4D1A FF9933 FFD24D E01A4F FFF2B3", 55, 15, 45),
  ("Blue Hour", "0A1433 1F3A73 4A6FB3 8AA3D9 05091A", 65, 20, 35),
  ("Sunset Swirl", "FF6B35 F7C59F 2E294E EFEFD0 D7263D", 50, 15, 50),
  ("Afterlight", "3A1F4A 8A3A6E E86A5A FFB36B 1A0F26", 60, 15, 40),
  ("Daybreak", "FFF3D6 FFD1A6 FFA98A 8AB3D9 F5F7FA", 75, 10, 30),
  ("Red Sky", "3A0A0A 8C1A1A E0441A FF9A3D 1A0505", 55, 20, 40),
  ("Lavender Dawn", "B3A6D9 E6C2D9 FFE0CC 8A7AB8 F7F0F5", 75, 10, 30),
  ("High Noon", "FFFBE6 FFF0A8 FFE066 FFFFFF F5D63D", 80, 10, 30),
  ("Night Falls", "05050F 14143A 2A1F5A 5A3A7A 0A0A1F", 60, 25, 35),
 ]),
 ("TPA", [
  # Brand colours from the TPA brand page: 003FBA (background), 34A1E5 (icon), FFFFFF (font),
  # E5170F (hard stop signal red). Every other colour here is a mix or tint of those, made for the blend.
  ("Brand Blue", "003FBA 34A1E5 FFFFFF 002A80", 60, 20, 35),
  ("Alarm Box", "E5170F 8A0D08 FF6A5C FFFFFF", 50, 20, 45),
  ("Hard Stop", "E5170F 003FBA FFFFFF 0A0A0A", 40, 20, 55),
  ("Signal", "003FBA E5170F 34A1E5 FFFFFF 001F5C", 45, 20, 50),
  ("Icon Blue", "34A1E5 8AC9F0 FFFFFF 1F7AB8", 70, 15, 30),
  ("Deep Brand", "001F5C 003FBA 002A80 34A1E5 000F2E", 60, 25, 35),
  ("White Room", "FFFFFF E6F2FB 34A1E5 F5F9FD", 80, 20, 25),
  ("Blue Light", "003FBA 34A1E5 001F5C 6FB8EB", 55, 20, 45),
  ("Red Alert", "E5170F 1A0302 8A0D08 FF6A5C 0A0A0A", 50, 25, 50),
  ("House Lights", "FFFFFF 34A1E5 003FBA E5170F", 55, 15, 45),
 ]),
]

root = os.path.join( os.path.dirname( os.path.abspath( __file__ ) ), '..', 'flavours', 'candidates' )
os.makedirs( root, exist_ok=True )
for f in os.listdir( root ):
	if f.endswith( '.txt' ):
		os.remove( os.path.join( root, f ) )
n = 0
names = set()
for t, ( tub, items ) in enumerate( TUBS, 1 ):
	lines = [ f'# {tub} - candidates for the cut at stop F. Not a tub file: more than 8 lines, and a number in front of each.' ]
	for name, cols, soft, grain, move in items:
		n += 1
		assert name.lower() not in names, name
		names.add( name.lower() )
		lines.append( f'{n:03d} softserve1 / {name} / {cols} / soft {soft} / grain {grain} / move {move}' )
	with open( os.path.join( root, f'{t:02d} {tub}.txt' ), 'w' ) as fh:
		fh.write( '\n'.join( lines ) + '\n' )
print( n, 'candidates in', len( TUBS ), 'tubs' )
