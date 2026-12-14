// Made by tools/build.mjs - do not edit. Change the source and run: node tools/build.mjs
#pragma once

// Classics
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
};
static const int kNumBuiltinTubs = 1;
