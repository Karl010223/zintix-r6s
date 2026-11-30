#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>

namespace game::skeleton {

enum class TransformLayout {
	Unknown,
	Matrix3x4,
	QuaternionTranslationScale
};

enum class MatrixLayout {
	Unknown,
	RowMajor,
	ColumnMajor
};

struct BoneEdge {
	std::uint16_t parent;
	std::uint16_t child;
};

struct BuildConfig {
	// Identity must come from the exact target executable and PE image.
	std::optional<std::string_view> build_id;
	std::optional<std::string_view> module_name;
	std::optional<std::uint32_t> pe_timestamp;
	std::optional<std::uint32_t> module_image_size;

	// camera_matrix_rva is an RVA; the remaining numeric fields are object-field offsets.
	std::optional<std::uint32_t> camera_matrix_rva;
	std::optional<std::uint32_t> skeleton_component_offset;
	std::optional<std::uint32_t> bone_array_offset;
	std::optional<std::uint32_t> bone_count_offset;
	std::optional<std::uint32_t> bone_stride;
	std::optional<std::uint32_t> bone_transform_offset;

	std::optional<TransformLayout> transform_layout;
	std::optional<MatrixLayout> matrix_layout;
	std::optional<bool> right_handed;
	std::optional<bool> z_is_up;
	std::array<std::optional<std::uint16_t>, 4> target_bones{};
	std::optional<std::vector<BoneEdge>> parent_map;
};

// No exact game build, PE identity, camera layout, or skeleton schema was supplied.
// Keep every build-dependent value unset until confirmed against the target build.
inline const BuildConfig active_build{};

inline bool IsConfigured(const BuildConfig& config = active_build) {
	if (!config.build_id || config.build_id->empty() ||
		!config.module_name || config.module_name->empty() ||
		!config.pe_timestamp || !config.module_image_size || *config.module_image_size == 0 ||
		!config.camera_matrix_rva || !config.skeleton_component_offset ||
		!config.bone_array_offset || !config.bone_count_offset ||
		!config.bone_stride || *config.bone_stride == 0 ||
		!config.bone_transform_offset || !config.transform_layout ||
		*config.transform_layout == TransformLayout::Unknown || !config.matrix_layout ||
		*config.matrix_layout == MatrixLayout::Unknown || !config.right_handed ||
		!config.z_is_up || !config.parent_map || config.parent_map->empty()) {
		return false;
	}

	for (const auto bone : config.target_bones) {
		if (!bone) return false;
	}
	return true;
}

} // namespace game::skeleton
