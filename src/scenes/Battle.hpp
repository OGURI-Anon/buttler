# pragma once
# include "../Common.hpp"
# include "../ui/PauseTheme.hpp"
# include "../ui/BattleUI.hpp"

class Battle : public App::Scene {
public:
	Battle(const InitData& init);
	void update() override;

private:
	// 字体 / 计时
	s3d::Font      m_ui{ 24 }, m_small{ 18 };
	s3d::Stopwatch m_blink{ s3d::StartImmediately::Yes };

	// 状态
	double m_cost = 0.0, m_costMax = 100.0;
	bool   m_guardOn = false;
	double m_hpL = 0.85, m_hpR = 1.0;

	// ======= 下面这些坐标都按“虚拟画布 1280×720”定义 =======
	// 外框与顶栏
	const s3d::RectF kFrame{ 20, 20, 1240, 680 };
	const s3d::RectF kCostBar{ 70, 56, 370, 60 };

	// 左侧 4 槽
	s3d::Array<s3d::RectF> m_cmdSlots;

	// 左下：左头像 / 右 Guard
	const s3d::RectF kAvatarBox{ 56, 598, 80, 80 };
	const s3d::RectF kGuardBox{ 156, 598,170, 80 };

	// 角色脚底（宝可梦式）
	const s3d::Vec2  kPPos{ 520, 580 };
	const s3d::Vec2  kEPos{ 980, 420 };

	// HP 条左上
	const s3d::Vec2  kPHPBarLT{ kPPos.x - 130, kPPos.y - 260 };
	const s3d::Vec2  kEHPBarLT{ kEPos.x - 130, kEPos.y - 280 };

	// 对话气泡
	const s3d::RectF kBubble{ 720, 360, 150, 70 };

	// ======= 变换工具：把 1280×720 居中缩放到实际窗口 =======
	void applyVirtualCanvas(const std::function<void()>& drawAll) const;
};




