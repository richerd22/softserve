// Made by tools/build.mjs - do not edit. Change the source and run: node tools/build.mjs
#pragma once

// Classics, After Hours, Neon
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
};
static const int kNumBuiltinTubs = 3;
