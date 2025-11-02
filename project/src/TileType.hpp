#pragma once

enum class TileType : uint8 {
	None = 0,

	Cabinet = 0x10,
	CabinetCorner = 0x14,

	Freezer = 0x20,
	Cooker,
	Sink,

	Counter = 0x40
};
