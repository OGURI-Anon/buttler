#pragma once
#include "../Common.hpp"
#include "../Util/NineSlice.hpp"


// 主题色
namespace Theme {
	inline const s3d::ColorF Line = s3d::ColorF{ 0.36, 0.28, 0.55 };
	inline const s3d::ColorF Accent = s3d::ColorF{ 0.78, 0.61, 0.89 };
	inline const s3d::ColorF Bg = s3d::ColorF{ 0.98, 0.98, 1.00 };
	inline const s3d::ColorF SlotFill = s3d::ColorF{ 1.00, 1.00, 1.00 };
	inline const s3d::ColorF HPFill = s3d::ColorF{ 0.35, 0.85, 0.35 };
	inline const s3d::ColorF HPBack = s3d::ColorF{ 0.92, 0.92, 0.98 };
	inline const s3d::ColorF GuardOn = s3d::ColorF{ 0.62, 0.52, 0.90 };
}

// 外框（像素味双框）
void drawPixelFrame(const s3d::RectF& rf);

// HP 条（粉“HP”+绿条+黄星青边）——以 1280×720 的像素尺寸绘制
void drawHPBar(const s3d::Font& font, const s3d::Vec2& leftTop, double ratio);

// 通用槽框
void drawSlot(const s3d::RectF& r, bool fill = true);

// 左下小头像（像素风简图）
void drawAvatarBox(const s3d::RectF& box);

// 右下 Guard 框 + 开关显示（复用外部字体，避免每帧创建资产）
void drawGuardBox(const s3d::RectF& box, bool on, const s3d::Font& font);

// 对话气泡
void drawBubble(const s3d::RectF& r, bool leftTail);

void drawCommandPanel(const s3d::RectF& r);

void drawCostBox(const s3d::RectF& r, int cost, int costMax, const s3d::Font& font);
