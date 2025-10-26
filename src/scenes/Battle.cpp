# include "Battle.hpp"
#include "../Util/NineSlice.hpp"
using namespace s3d;

Battle::Battle(const InitData& init)
	: IScene{ init }
{
	Window::Resize(1280, 720);
	Scene::SetBackground(Theme::Bg);

	// 左侧 4 槽（按虚拟画布像素）
	{
		double x = 56, y = 140;
		for (int i = 0; i < 4; ++i) {
			m_cmdSlots << RectF{ x, y + i * 110, 230, 78 };
		}
	}
}

// 计算缩放与偏移，启用变换（含鼠标坐标），并调用传入绘制逻辑
void Battle::applyVirtualCanvas(const std::function<void()>& drawAll) const {
	constexpr double VW = 1280.0, VH = 720.0;         // 虚拟画布
	const Size  sw = Scene::Size();
	const double sx = sw.x / VW, sy = sw.y / VH;
	const double scale = Min(sx, sy);
	const Vec2   offset{ (sw.x - VW * scale) * 0.5, (sw.y - VH * scale) * 0.5 };

	// （可选）letterbox：两侧/上下留边画成背景或黑色
	// 这里用 Scene 背景色即可

	const Transformer2D _t{ Mat3x2::Scale(scale).translated(offset),
							TransformCursor::Yes };   // ✅ 鼠标命中同步缩放
	drawAll();
}

void Battle::update() {
	applyVirtualCanvas([&]() {
		// ===== 外框 =====
		drawPixelFrame(kFrame);

		// ===== 顶部“コスト N / 100”（文本）=====
		{
			RoundRect rr{ kCostBar, 14 };
			rr.draw(Theme::SlotFill).drawFrame(5, 0, Theme::Line);

			const int ci = static_cast<int>(m_cost);
			const String text = U"コスト  {} / {}"_fmt(ci, static_cast<int>(m_costMax));
			drawCostBox(kCostBar, (int)m_cost, (int)m_costMax, m_ui);

		}

		// ===== 左侧 4 槽 =====
		for (const auto& r : m_cmdSlots) {
			drawCommandPanel(r);
		}

		// ===== 左下：头像 + Guard =====
		drawAvatarBox(kAvatarBox);
		drawGuardBox(kGuardBox, m_guardOn, m_small);
		if (kGuardBox.leftClicked()) {
			m_guardOn = !m_guardOn;
		}

		// 费用随时间增加（Guard 开时不增长）
		if (!m_guardOn) {
			m_cost = Min(m_costMax, m_cost + 10.0 * Scene::DeltaTime());
		}

		// ===== 角色（按虚拟像素绘制；缩放由变换统一处理）=====
		// 主角阴影
		Ellipse{ kPPos.movedBy(0, 8), 72, 14 }.draw(ColorF{ 0,0,0,0.10 });
		// 主角身体
		RoundRect{ kPPos.x - 52, kPPos.y - 150, 104, 128, 8 }
		.draw(ColorF{ 0.88,0.83,0.96 }).drawFrame(4, 0, Theme::Line);
		Circle{ kPPos.movedBy(0,-120), 36 }
		.draw(ColorF{ 0.88,0.83,0.96 }).drawFrame(4, 0, Theme::Line);

		// 敌人（略小/更靠右上）
		Ellipse{ kEPos.movedBy(0, 6), 56, 10 }.draw(ColorF{ 0,0,0,0.10 });
		RoundRect{ kEPos.x - 42, kEPos.y - 120, 84, 100, 7 }
		.draw(ColorF{ 0.50,0.40,0.70 }).drawFrame(4, 0, Theme::Line);
		Circle{ kEPos.movedBy(0,-95), 28 }
		.draw(ColorF{ 0.50,0.40,0.70 }).drawFrame(4, 0, Theme::Line);

		// ===== HP 条 =====
		drawHPBar(m_ui, kPHPBarLT, m_hpL);
		drawHPBar(m_ui, kEHPBarLT, m_hpR);

		// ===== 对话气泡 =====
		drawBubble(kBubble, true);
		const String dots = (Periodic::Square0_1(1.0, m_blink.sF()) ? U"…" : U"");
		m_ui(dots).drawAt(kBubble.center(), Theme::Line);

		// 演示热键（放在虚拟坐标系内，命中正确）
		if (KeyH.down()) m_hpL = Max(0.0, m_hpL - 0.05);
		if (KeyJ.down()) m_hpR = Max(0.0, m_hpR - 0.05);
		if (KeyG.down()) m_guardOn = !m_guardOn;
	});
}
