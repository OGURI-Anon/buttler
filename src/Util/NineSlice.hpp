#pragma once
#include <Siv3D.hpp>

// 通用九宫格皮肤：一张 atlas，四边距（单位：贴图像素）
struct NineSliceSkin {
	s3d::Texture atlas;
	int left = 0, right = 0, top = 0, bottom = 0;
	bool tileCenter = false;   // 中央是否平铺（默认不画/透明）

	NineSliceSkin() = default;
	NineSliceSkin(const s3d::FilePath& path, int l, int r, int t, int b,
				  bool tileCenter_ = false);

	// 在 dst 处绘制（可给 tint 颜色）
	void draw(const s3d::RectF& dst, const s3d::ColorF& tint = s3d::Palette::White) const;
};
