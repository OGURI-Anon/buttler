# include "BattleUI.hpp"
#include "../Util/NineSlice.hpp"
#include <cmath>
using namespace s3d;

namespace {
	NineSliceSkin& OuterSkin() {
		static NineSliceSkin skin;                 // 先是空壳
		if (!skin.atlas) {                         // 第一次使用才真正加载纹理
			skin = NineSliceSkin(U"assets/ui/battle_frame.png", 20, 20, 20, 20);
		}
		return skin;
	}
	NineSliceSkin& BaseSkin() {
		static NineSliceSkin skin;
		if (!skin.atlas) {
			skin = NineSliceSkin(U"assets/ui/battle_base.png", 20, 20, 20, 20);
		}
		return skin;
	}
}

// 只在首次调用时加载贴图（避免 W100）
void drawPixelFrame(const s3d::RectF& rf) {
	OuterSkin().draw(rf);
}

void drawHPBar(const Font& font, const Vec2& leftTop, double ratio) {
	font(U"HP").draw(18, leftTop.movedBy(-30, -10), Theme::Accent);

	const double W = 220, H = 10;             // 按虚拟画布像素
	const RectF back{ leftTop, W, H };
	back.rounded(6).draw(Theme::HPBack).drawFrame(2, 0, Theme::Line);

	const double fw = W * Clamp(ratio, 0.0, 1.0);
	RectF{ leftTop, fw, H }.rounded(6).draw(Theme::HPFill);

	const Circle star{ leftTop.movedBy(fw, H * 0.5), 8 };
	star.draw(ColorF{ 1.0, 0.90, 0.25 });
	star.drawFrame(3, 0, ColorF{ 0.50, 0.95, 1.0 });
}

void drawSlot(const RectF& r, bool fill) {
	if (fill) r.draw(Theme::SlotFill);
	r.drawFrame(4, 0, Theme::Line);
}

void drawAvatarBox(const RectF& box) {
	drawSlot(box);
	const Vec2 c = box.center();
	RoundRect{ c.x - 20, c.y - 16, 40, 28, 6 }
	.draw(ColorF{ 0.90,0.85,0.97 }).drawFrame(3, 0, Theme::Line);
	Circle{ c.movedBy(0,-18), 12 }
	.draw(ColorF{ 0.90,0.85,0.97 }).drawFrame(3, 0, Theme::Line);
	RoundRect{ c.x - 18, c.y - 36, 10, 14, 3 }
	.draw(ColorF{ 0.90,0.85,0.97 }).drawFrame(3, 0, Theme::Line);
	RoundRect{ c.x + 8,  c.y - 36, 10, 14, 3 }
	.draw(ColorF{ 0.90,0.85,0.97 }).drawFrame(3, 0, Theme::Line);
}

void drawGuardBox(const RectF& box, bool on, const Font& font) {
	drawSlot(box);
	if (on) {
		box.stretched(-6).draw(Theme::GuardOn);
		font(U"ON").drawAt(box.center(), Palette::White);
	}
	else {
		font(U"OFF").drawAt(box.center(), Theme::Line);
	}
}

void drawBubble(const RectF& r, bool leftTail) {
	r.draw(ColorF{ 1,1,1 }).drawFrame(3, 0, Theme::Line);
	if (leftTail) {
		Triangle{ r.bl().movedBy(-20,-18), r.bl().movedBy(0,-28), r.bl().movedBy(-2,-6) }
		.draw(ColorF{ 1,1,1 }).drawFrame(3, 0, Theme::Line);
	}
	else {
		Triangle{ r.br().movedBy(20,-18), r.br().movedBy(0,-28), r.br().movedBy(2,-6) }
		.draw(ColorF{ 1,1,1 }).drawFrame(3, 0, Theme::Line);
	}
}

void drawCommandPanel(const RectF& r) {
	r.draw(Theme::SlotFill);     // 面板底色（可按需调整）
	BaseSkin().draw(r);
	
}


void drawCostBox(const RectF& r, int cost, int costMax, const Font& font)
{
	r.draw(ColorF{ 1,1,1 });           // 底色
	BaseSkin().draw(r);               // 你的九宫格皮肤

	const double padL = 12;           // 左右内边距
	const double padR = 12;
	const double y = std::floor(r.centerY() - font.height() / 2.0 + 0.5);

	const String left = U"コスト";                                // 左侧日文
	const String right = U"{} / {}"_fmt(cost, costMax);            // 右侧数字

	const s3d::ScopedRenderStates2D _nearest{ s3d::SamplerState::ClampNearest }; // 像素风

	// 左：左对齐
	font(left).draw(s3d::Round(r.x + padL), y, Palette::Black);

	// 右：右对齐（先求宽度，再从右往左画）
	const double rw = font(right).region().w;
	font(right).draw(s3d::Round(r.x + r.w - padR - rw), y, Palette::Black);
}
