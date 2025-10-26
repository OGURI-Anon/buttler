#include "NineSlice.hpp"
using namespace s3d;

NineSliceSkin::NineSliceSkin(const FilePath& path, int l, int r, int t, int b, bool tileCenter_)
	: atlas{ path, TextureDesc::Unmipped }, left(l), right(r), top(t), bottom(b), tileCenter(tileCenter_) {
}

void NineSliceSkin::draw(const RectF& dst, const ColorF& tint) const {
	if (!atlas) return;

	const ScopedRenderStates2D _sampler{ SamplerState::ClampNearest }; // 像素风
	const int W = atlas.width(), H = atlas.height();

	// 源区域（贴图像素坐标）
	const Rect srcTL{ 0, 0, left, top };
	const Rect srcT{ left, 0, W - left - right, top };
	const Rect srcTR{ W - right, 0, right, top };

	const Rect srcL{ 0, top, left, H - top - bottom };
	const Rect srcC{ left, top, W - left - right, H - top - bottom };
	const Rect srcR{ W - right, top, right, H - top - bottom };

	const Rect srcBL{ 0, H - bottom, left, bottom };
	const Rect srcB{ left, H - bottom, W - left - right, bottom };
	const Rect srcBR{ W - right, H - bottom, right, bottom };

	// 目标区域（虚拟画布像素）
	const double L = dst.x, T = dst.y, R = dst.x + dst.w, B = dst.y + dst.h;
	const double lw = left, rw = right, th = top, bh = bottom;

	const RectF dstTL{ L, T, lw, th };
	const RectF dstT{ L + lw, T, dst.w - lw - rw, th };
	const RectF dstTR{ R - rw, T, rw, th };

	const RectF dstL{ L, T + th, lw, dst.h - th - bh };
	const RectF dstC{ L + lw, T + th, dst.w - lw - rw, dst.h - th - bh };
	const RectF dstR{ R - rw, T + th, rw, dst.h - th - bh };

	const RectF dstBL{ L, B - bh, lw, bh };
	const RectF dstB{ L + lw, B - bh, dst.w - lw - rw, bh };
	const RectF dstBR{ R - rw, B - bh, rw, bh };

	// 角
	atlas(srcTL).resized(dstTL.size).draw(dstTL.pos, tint);
	atlas(srcTR).resized(dstTR.size).draw(dstTR.pos, tint);
	atlas(srcBL).resized(dstBL.size).draw(dstBL.pos, tint);
	atlas(srcBR).resized(dstBR.size).draw(dstBR.pos, tint);

	// 边（拉伸；若你要平铺，可改成 for 循环 tile）
	if (dstT.w > 0) atlas(srcT).resized(dstT.size).draw(dstT.pos, tint);
	if (dstB.w > 0) atlas(srcB).resized(dstB.size).draw(dstB.pos, tint);
	if (dstL.h > 0) atlas(srcL).resized(dstL.size).draw(dstL.pos, tint);
	if (dstR.h > 0) atlas(srcR).resized(dstR.size).draw(dstR.pos, tint);

	// 中心（默认透明；若有纹理且希望平铺，可打开 tileCenter）
	if (tileCenter && (dstC.w > 0 && dstC.h > 0)) {
		const int tile = 16; // 以 16×16 为例
		for (double y = dstC.y; y < dstC.y + dstC.h; y += tile) {
			for (double x = dstC.x; x < dstC.x + dstC.w; x += tile) {
				const RectF cell{ x, y, Min<double>(tile, dstC.x + dstC.w - x),
										Min<double>(tile, dstC.y + dstC.h - y) };
				atlas(srcC).resized(cell.size).draw(cell.pos, tint);
			}
		}
	}
}
