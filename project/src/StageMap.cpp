#include "StageMap.hpp"

StageMap::StageMap(FilePathView path) :
	m_billboard(MeshData::Billboard()){

	CSV csv{ path };
	if (not csv) {
		throw Error{ U"Failed to load '{}'"_fmt(path) };
	}

	m_map.resize(csv.rows(), csv.columns(0));

	for (size_t row = 0; row < csv.rows(); ++row) {
		for (size_t col = 0; col < csv.columns(row); ++col) {
			TileType type = TileType::None;
			uint8 data = ParseInt<uint8>(csv.get(row, col), 16);
			uint8 index = 0;

			if (data & static_cast<uint8>(TileType::Cabinet)) {
				if (data < static_cast<uint8>(TileType::Cabinet) + 4) {
					type = TileType::Cabinet;
					index = data - static_cast<uint8>(TileType::Cabinet);
				}
				else if (data < static_cast<uint8>(TileType::CabinetCorner) + 4) {
					type = TileType::CabinetCorner;
					index = data - static_cast<uint8>(TileType::CabinetCorner);
				}
			}

			if (data & static_cast<uint8>(TileType::Counter)) {
				if (data < static_cast<uint8>(TileType::Counter) + 4) {
					type = TileType::Counter;
					index = data - static_cast<uint8>(TileType::Counter);
				}
			}

			if (data & static_cast<uint8>(TileType::Freezer)) {
				type = static_cast<TileType>(data);
			}

			m_map[row][col] = Tile::Create(
				type,
				Vec3{ col * TileScale, 0, (csv.rows() - row) * TileScale },
				index
			);
		}
	}
}

void StageMap::update() {
	for (std::unique_ptr<Tile>& tile : m_map) {
		if (!tile) continue;

		tile->update();
	}
}

void StageMap::draw(const Mat4x4& billboard) const {
	for (const std::unique_ptr<Tile>& tile : m_map) {
		if (!tile) continue;

		tile->draw();

		if (Optional<double> progress = tile->getProgress(); progress.has_value()) {
			const ScopedRenderStates3D state{ BlendState::OpaqueAlphaToCoverage };

			Mat4x4 mat = billboard * Mat4x4::Translate(tile->getAttachmentPos() + Vec3::Up(0.25));

			m_billboard.draw(mat, TextureAsset(U"Texture.UI.Bar.Shadow"));
			m_billboard.draw(Mat4x4::Scale(Vec3{ progress.value(), 1.0, 1.0 }, Vec3::Left(0.5)) * mat, TextureAsset(U"Texture.UI.Bar.Green"));
		}
	}
}

Size StageMap::size() const {
	return m_map.size();
}

Vec3 StageMap::center() const {
	return Vec3{ size().x / 2.0 * TileScale - 0.5, 0.0, size().y / 2.0 * TileScale };
}

const Grid<std::unique_ptr<Tile>>& StageMap::getMap() const {
	return m_map;
}

const std::unique_ptr<Tile>& StageMap::getTile(const Vec3& worldPos) const {
	if (m_map.isEmpty()) return nullptr;

	// 1. ワールド座標をグリッドの浮動小数点座標に変換 (X座標 -> Col, Z座標 -> Row)
	double col = worldPos.x / TileScale;
	double row = static_cast<double>(m_map.height()) - (worldPos.z / TileScale);

	// 2. 整数グリッドインデックスに変換（切り捨て）
	int32 colIndex = static_cast<int32>(Math::Floor(col)) + 1;
	int32 rowIndex = static_cast<int32>(Math::Floor(row));

	// 3. インデックスの有効性チェックとタイルの取得
	if (colIndex < 0 || m_map.width() <= colIndex || rowIndex < 0 || m_map.height() < rowIndex) {
		return nullptr;
	}

	return m_map[rowIndex][colIndex];
}
