// Made by tools/build.mjs - do not edit. Change the source and run: node tools/build.mjs
#pragma once

// Classics, After Hours, Neon, Sorbet, Boston, Pastel, Warm, Cold, Sunrise-Sunset, Mono, TPA, Extra Scoop
struct BuiltinTub { const char* file; const char* text; };
static const BuiltinTub kBuiltinTubs[] = {
	{ "Classics", R"SS(# Classics
softserve1 / Vanilla Bean / F6EBD9 EED9B7 FFF8EC D9C2A0 3A2A1E / soft 70 / grain 20 / move 30
softserve1 / Chocolate / 2B160E 4A2617 7A4328 C08457 1A0C07 / soft 55 / grain 25 / move 30
softserve1 / Strawberry / F7B6C2 E8586E FFE3E8 C73650 8A1F35 / soft 65 / grain 15 / move 40
softserve1 / Mint Chip / BDF2D5 7FD9AE E9FFF3 3E2A1F 5BBF94 / soft 60 / grain 20 / move 35
softserve1 / Blue Raspberry / 0A1F5C 1E6BFF 8FD3FF F6F1E7 / soft 60 / grain 20 / move 35
softserve1 / Pistachio / B8C98A DDE6B8 8FA35E F2EEDD 6B7D45 / soft 70 / grain 15 / move 30
softserve1 / Twist / F3E6D0 3A1F14 F7F1E6 5C3522 / soft 45 / grain 20 / move 55
softserve1 / Black Cherry / 1A0510 4D0B26 8E1538 D94A6A 2A0A18 / soft 55 / grain 25 / move 40
)SS" },
	{ "After Hours", R"SS(# After Hours
softserve1 / Last Call / 120818 3B0F45 8A1E6B E04A8C 06030A / soft 55 / grain 25 / move 40
softserve1 / Espresso Martini / 120A06 3A2216 C9A27A 241309 F2E3CC / soft 55 / grain 25 / move 35
softserve1 / Blackberry Night / 0E0614 2A0F3D 4E1C6B 7E3FA0 05020A / soft 55 / grain 25 / move 40
softserve1 / Ube After Dark / 120A1F 3B1F66 6A3FA6 B39DDB 07040D / soft 55 / grain 25 / move 40
softserve1 / Coal and Ember / 0A0605 2A0E08 8C2A10 E8622A 140805 / soft 50 / grain 30 / move 45
softserve1 / Deep Sea Salt / 04121A 0B2B3D 145A73 5FA8BF 020A0F / soft 60 / grain 25 / move 35
softserve1 / Wine Gum / 1A0612 5A0F2E 8E1B47 2A3F8C 0A030A / soft 50 / grain 25 / move 45
softserve1 / Afterglow / 0F0A1A 2E1A3F 8A3A5A E07A5A 1A0F2A / soft 55 / grain 25 / move 40
)SS" },
	{ "Neon", R"SS(# Neon
softserve1 / Electric Lime / 0A0F05 B6FF1A 39FF88 1A3300 F2FF8A / soft 45 / grain 20 / move 55
softserve1 / Hot Pink / FF1A8C FF66B3 2A0018 FF99CC 8C004D / soft 50 / grain 20 / move 50
softserve1 / Cyber Grape / 1A0033 7A00FF D500FF 00E5FF 0A001A / soft 45 / grain 20 / move 55
softserve1 / Blue Raspberry Slush / 001A66 0066FF 00E5FF 66FFFF 000A33 / soft 45 / grain 20 / move 55
softserve1 / Tangerine Fizz / FF5500 FF9900 FF2200 FFCC00 330A00 / soft 50 / grain 15 / move 50
softserve1 / Glow Stick / 00FF99 00FFEE 001A12 66FFCC 00CC66 / soft 45 / grain 20 / move 55
softserve1 / Fruit Punch / FF0033 FF6600 FF0099 FFCC00 330008 / soft 45 / grain 20 / move 55
softserve1 / Plasma / FF0066 6600FF 00CCFF 1A0033 FF66CC / soft 40 / grain 20 / move 60
)SS" },
	{ "Sorbet", R"SS(# Sorbet
softserve1 / Lemon Sorbet / FFF3A3 FFE45C FFFBE0 F2C230 FFFFFF / soft 70 / grain 10 / move 35
softserve1 / Raspberry Sorbet / E0245E FF6F91 FFC2D1 A3123F FFE8EE / soft 60 / grain 15 / move 40
softserve1 / Mango / FFB347 FF8C1A FFD98A F26B1D FFF0C7 / soft 65 / grain 10 / move 40
softserve1 / Blood Orange / C81D25 F26430 FF9E58 5E0B15 FFD0A8 / soft 55 / grain 15 / move 45
softserve1 / Lime / C8F060 8FD13F EFFFB8 4E9A2A F7FFE6 / soft 65 / grain 10 / move 40
softserve1 / Passion Fruit / F9C80E F86624 EA3546 662E9B FFE6A0 / soft 50 / grain 15 / move 50
softserve1 / Watermelon / FF4F6D FF8FA3 2F8F4E FFD3DB 1B5E33 / soft 55 / grain 15 / move 45
softserve1 / Blackcurrant / 3C0F3D 7B2A6E B44C9A E6A4D6 1E0620 / soft 55 / grain 20 / move 40
)SS" },
	{ "Boston", R"SS(# Boston
softserve1 / Boston Cream / F5E6B8 E8C97A 2B160E FFF6DC 5A3221 / soft 60 / grain 20 / move 35
softserve1 / Jimmies / 3A1F14 FF5C8A FFD23F 3EC1D3 F6EBD9 7A4328 / soft 45 / grain 30 / move 55
softserve1 / Frappe / D9BFA0 F2E6D6 8A5A3C FFF9F0 B58A66 / soft 70 / grain 20 / move 35
softserve1 / Common at Dusk / 1B2A4A 3E5C8A E08A5F F2C38B 0E1626 / soft 60 / grain 20 / move 35
softserve1 / Harbour Fog / B8C4CC 8A9BA8 E6ECEF 5C6E7A D0D9DE / soft 80 / grain 25 / move 25
softserve1 / Late Train / 0B0F1A 1F3A5F E8B04A 26150F 4A6C8F / soft 55 / grain 25 / move 40
softserve1 / Cranberry Bog / 7A0F24 B3203A E04A5F 3A0812 F2A0AE / soft 60 / grain 20 / move 35
softserve1 / Maple Walnut / C8873A F0C98A 6B3D1E FFF0D6 9A5A28 / soft 65 / grain 20 / move 30
)SS" },
	{ "Pastel", R"SS(# Pastel
softserve1 / Strawberry Milk / FFD6DE FFC2CF FFF0F3 F5A9B8 FFFFFF / soft 80 / grain 10 / move 30
softserve1 / Lavender Honey / E6DDF5 D1C2EB F5E9C9 FFF8E7 BBA8DE / soft 80 / grain 10 / move 30
softserve1 / Baby Blue / D6ECFF B8DCFF F0F8FF 9CCBF5 FFFFFF / soft 80 / grain 10 / move 30
softserve1 / Peach Melba / FFE0CC FFC9AD FFF3EB F7D0D9 FFB89A / soft 80 / grain 10 / move 30
softserve1 / Mint Cream / D9F7EA C2F0DC F2FFF9 A8E6CC FFFFFF / soft 80 / grain 10 / move 30
softserve1 / Cotton Candy / FFC8E8 C8E8FF FFE6F5 E6F5FF FFFFFF / soft 75 / grain 10 / move 35
softserve1 / Rainbow Sherbet / FFC2D1 FFE0A3 C8F0B0 B8DCFF F0C8F0 / soft 70 / grain 10 / move 40
softserve1 / Sea Glass / CFEDE6 A8DCD1 E8F7F3 8CC7BA D6E9F0 / soft 80 / grain 15 / move 30
)SS" },
	{ "Warm", R"SS(# Warm
softserve1 / Caramel / C8742A E8A45C F5D29E 8A4A18 FFF0D6 / soft 65 / grain 15 / move 35
softserve1 / Honeycomb / F2A900 FFC93C FFE7A0 C47A00 5A3300 / soft 60 / grain 20 / move 40
softserve1 / Pumpkin Spice / D9661F F2994A 8A3A12 F5C890 4A1E0A / soft 60 / grain 20 / move 35
softserve1 / Cinnamon Roll / A65A2E D99A6C F5E1C8 6E3618 FFF6EA / soft 65 / grain 20 / move 35
softserve1 / Saffron / F5A300 FFCC33 E06A00 FFE699 7A2E00 / soft 55 / grain 15 / move 45
softserve1 / Hot Fudge Sundae / 2B120A FFF6EA 7A2E1A D91E36 F2D7B8 / soft 50 / grain 20 / move 45
softserve1 / Marmalade / F27A12 FFA94D FFD299 B84A00 FFF0D9 / soft 60 / grain 15 / move 40
softserve1 / Ginger Snap / 9C4A1A C97B3F E8B583 5E2A0C F5DCC0 / soft 60 / grain 25 / move 35
)SS" },
	{ "Cold", R"SS(# Cold
softserve1 / Glacier / E6F4FA B3DCEE 7FC1DE FFFFFF 4A93B8 / soft 75 / grain 15 / move 30
softserve1 / Blue Ice / 1E4FD9 6B9BFF B3CCFF E6EEFF 0A2266 / soft 60 / grain 15 / move 40
softserve1 / Frozen Lake / 0E3A5A 2A6F99 9CC9E0 E8F4FA 06202F / soft 65 / grain 20 / move 30
softserve1 / Peppermint / FFFFFF E8F7F2 C8102E 9FE0C8 FFE6EA / soft 55 / grain 15 / move 45
softserve1 / Arctic Berry / 2A2F6B 5A5FB3 A8AEF0 E6E8FF 7A3F8C / soft 60 / grain 15 / move 40
softserve1 / Ice Blue Slush / 8FE3FF 3DC1F2 E0F8FF 0A8AC7 FFFFFF / soft 65 / grain 15 / move 40
softserve1 / Wintergreen / 0F4D3A 2A8A66 7FD1B0 E6FFF5 062A20 / soft 60 / grain 20 / move 35
softserve1 / Cold Brew / 1A120D 3D2E24 6E5A4A A8C4D1 0D0906 / soft 60 / grain 25 / move 35
)SS" },
	{ "Sunrise-Sunset", R"SS(# Sunrise-Sunset
softserve1 / First Light / 1A1F3A 4A4A7A E8A0A0 FFD9B3 FFF2E0 / soft 70 / grain 15 / move 30
softserve1 / Golden Hour / FFB347 FF8A5C FFD27F F25F5C FFF0C2 / soft 65 / grain 15 / move 35
softserve1 / Pink Sky / FFB3C6 FF8FAB FFD6A5 C77DFF FFE5EC / soft 70 / grain 10 / move 35
softserve1 / Dusk Sherbet / 2E2A5A 7A4A8C E07A8A FFB38A 140F2E / soft 60 / grain 15 / move 40
softserve1 / Tequila Sunrise / FF4D1A FF9933 FFD24D E01A4F FFF2B3 / soft 55 / grain 15 / move 45
softserve1 / Blue Hour / 0A1433 1F3A73 4A6FB3 8AA3D9 05091A / soft 65 / grain 20 / move 35
softserve1 / Sunset Swirl / FF6B35 F7C59F 2E294E EFEFD0 D7263D / soft 50 / grain 15 / move 50
softserve1 / Afterlight / 3A1F4A 8A3A6E E86A5A FFB36B 1A0F26 / soft 60 / grain 15 / move 40
)SS" },
	{ "Mono", R"SS(# Mono
softserve1 / Milk / FFFFFF F5F3EF E8E5DE FAF8F4 / soft 85 / grain 20 / move 25
softserve1 / Charcoal / 1A1A1A 2E2E2E 454545 0D0D0D / soft 65 / grain 30 / move 30
softserve1 / All Strawberry / FFD6DE F7A1B2 E8586E B32E48 / soft 65 / grain 15 / move 35
softserve1 / All Blueberry / D9DEFF 9CA6F0 5A66D1 2A3399 / soft 65 / grain 15 / move 35
softserve1 / All Lime / EFFFC2 C8F060 8FD13F 4E9A2A / soft 65 / grain 15 / move 35
softserve1 / All Mango / FFE6B3 FFC266 FF9E1A D96E00 / soft 65 / grain 15 / move 35
softserve1 / All Grape / EAD9F5 C79BE6 9A5AD1 5E2A99 / soft 65 / grain 15 / move 35
softserve1 / All Cherry / FFC2CC E04A5F A3122E 5E0A18 / soft 60 / grain 15 / move 40
)SS" },
	{ "TPA", R"SS(# TPA
softserve1 / Brand Blue / 003FBA 34A1E5 FFFFFF 002A80 / soft 60 / grain 20 / move 35
softserve1 / Alarm Box / E5170F 8A0D08 FF6A5C FFFFFF / soft 50 / grain 20 / move 45
softserve1 / Hard Stop / E5170F 003FBA FFFFFF 0A0A0A / soft 40 / grain 20 / move 55
softserve1 / Signal / 003FBA E5170F 34A1E5 FFFFFF 001F5C / soft 45 / grain 20 / move 50
softserve1 / Deep Brand / 001F5C 003FBA 002A80 34A1E5 000F2E / soft 60 / grain 25 / move 35
softserve1 / Blue Light / 003FBA 34A1E5 001F5C 6FB8EB / soft 55 / grain 20 / move 45
softserve1 / Red Alert / E5170F 1A0302 8A0D08 FF6A5C 0A0A0A / soft 50 / grain 25 / move 50
softserve1 / House Lights / FFFFFF 34A1E5 003FBA E5170F / soft 55 / grain 15 / move 45
)SS" },
	{ "Extra Scoop", R"SS(# Extra Scoop
softserve1 / Neapolitan / F4B6C2 FFF4E2 5A3221 E88FA1 F2E2C4 3B1F14 / soft 50 / grain 20 / move 40
softserve1 / Cookies & Cream / F4F1EA 1C1A19 D9D4CA 3A3633 FFFFFF / soft 50 / grain 30 / move 35
softserve1 / Rocky Road / 3A2015 F3E9DE 6B3E26 C7A27A 1E0F08 / soft 50 / grain 30 / move 45
softserve1 / Pink Lemonade / FFD1DC FFF59D FF8FAB FFFBEA FFB3C6 / soft 70 / grain 10 / move 40
softserve1 / Brick and Ivy / 8E3B2E 2F5D3A B5654A 1D3A24 D9A38A / soft 55 / grain 20 / move 35
softserve1 / Velvet Hour / 1C0A14 4A1430 2A1A4A 8A2A50 0A050C / soft 60 / grain 25 / move 35
softserve1 / Bubblegum Shock / FF4DD2 00E5FF FFF000 FF0080 0A0A1A / soft 40 / grain 20 / move 60
softserve1 / Red Sky / 3A0A0A 8C1A1A E0441A FF9A3D 1A0505 / soft 55 / grain 20 / move 40
)SS" },
};
static const int kNumBuiltinTubs = 12;
