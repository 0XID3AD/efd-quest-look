const float EFQ_STEP_MOST = 0.034;
const float EFQ_OPEN_LONG = 0.16;
const float EFQ_OPEN_FROM = 14;
const float EFQ_TILE_STEP = 0.035;
const float EFQ_DIMMED    = 0.82;
const int   EFQ_COVER     = 250;

class EFQ_Move
{
	Widget What;
	Widget Holder;
	float Wait;
	float Lasts;
	float Ran;
	bool Slides;
	float FromX;
	float FromY;
	float ToX;
	float ToY;
	bool Fades;
	float FromA;
	float ToA;
}

class EFQ_Motion
{
	protected ref array<ref EFQ_Move> m_Moves;

	void EFQ_Motion()
	{
		m_Moves = new array<ref EFQ_Move>();
	}

	static float Capped(float timeslice)
	{
		if (timeslice > EFQ_STEP_MOST)
			return EFQ_STEP_MOST;
		return timeslice;
	}

	void Clear()
	{
		m_Moves.Clear();
	}

	protected EFQ_Move Add(Widget w, float wait, float lasts)
	{
		EFQ_Move move = new EFQ_Move();
		move.What = w;
		move.Wait = wait;
		move.Lasts = lasts;
		m_Moves.Insert(move);
		return move;
	}

	void Fade(Widget w, float from, float to, float lasts)
	{
		if (!w)
			return;
		EFQ_Move move = Add(w, 0, lasts);
		move.Fades = true;
		move.FromA = from;
		move.ToA = to;
		w.SetAlpha(from);
	}

	void Slide(Widget w, float fromX, float fromY, float toX, float toY, float lasts)
	{
		if (!w)
			return;
		EFQ_Move move = Add(w, 0, lasts);
		move.Slides = true;
		move.FromX = fromX;
		move.FromY = fromY;
		move.ToX = toX;
		move.ToY = toY;
		w.SetPos(fromX, fromY);
	}

	void Pop(Widget w, float wait, Widget holder = null)
	{
		if (!w)
			return;
		EFQ_Move move = Add(w, wait, 0);
		move.Holder = holder;
		w.Show(false);
	}

	void OpenWindow(Widget root, string mover)
	{
		Clear();
		Fade(root.FindAnyWidget("DimBack"), 0, EFQ_DIMMED, EFQ_OPEN_LONG);
		Slide(root.FindAnyWidget(mover), 0, EFQ_OPEN_FROM / 1080, 0, 0, EFQ_OPEN_LONG);
	}

	void Update(float timeslice)
	{
		float each = Capped(timeslice);
		for (int i = m_Moves.Count() - 1; i >= 0; i--)
		{
			EFQ_Move m = m_Moves[i];
			m.Ran = m.Ran + each;
			if (!m.What)
			{
				m_Moves.Remove(i);
				continue;
			}
			if (m.Ran < m.Wait)
				continue;
			float part = 1;
			if (m.Lasts > 0)
				part = Math.Clamp((m.Ran - m.Wait) / m.Lasts, 0, 1);
			Draw(m, Ease(part));
			if (part >= 1)
				m_Moves.Remove(i);
		}
	}

	static float Ease(float part)
	{
		float rest = 1 - part;
		return 1 - rest * rest * rest;
	}

	protected void Draw(EFQ_Move m, float part)
	{
		if (m.Slides)
			m.What.SetPos(m.FromX + (m.ToX - m.FromX) * part, m.FromY + (m.ToY - m.FromY) * part);
		if (m.Fades)
			m.What.SetAlpha(m.FromA + (m.ToA - m.FromA) * part);
		if (m.Slides || m.Fades)
			return;
		m.What.Show(true);
		if (m.Holder)
			m.Holder.Update();
	}
}

class EFQ_Ghost
{
	protected Widget m_Parent;
	protected Widget m_Root;
	protected ref array<Widget> m_Glows;
	protected float m_Ran;

	void EFQ_Ghost(Widget parent = null)
	{
		m_Parent = parent;
		m_Glows = new array<Widget>();
	}

	void LetGo()
	{
		m_Parent = null;
		m_Root = null;
		m_Glows.Clear();
	}

	protected bool Make()
	{
		if (m_Root)
			return true;
		if (!m_Parent)
			return false;
		m_Root = EFQ_Ui.Make("ghost", m_Parent);
		if (!m_Root)
		{
			m_Parent = null;
			return false;
		}
		m_Root.SetSort(EFQ_COVER);
		m_Glows.Insert(m_Root.FindAnyWidget("GhListGlow"));
		m_Glows.Insert(m_Root.FindAnyWidget("GhBodyGlow"));
		m_Glows.Insert(m_Root.FindAnyWidget("GhItemsGlow"));
		return true;
	}

	void Show(bool list, bool head, bool body, bool items)
	{
		if (!list && !head && !body && !items)
		{
			if (m_Root)
				m_Root.Show(false);
			return;
		}
		if (!Make())
			return;
		m_Root.Show(true);
		EFQ_Ui.Vis(m_Root, "GhList", list);
		EFQ_Ui.Vis(m_Root, "GhHead", head);
		EFQ_Ui.Vis(m_Root, "GhBody", body);
		EFQ_Ui.Vis(m_Root, "GhItems", items);
	}

	void Update(float timeslice)
	{
		if (!m_Root || !m_Root.IsVisible())
			return;
		m_Ran = m_Ran + EFQ_Motion.Capped(timeslice);
		if (m_Ran > 1.2)
			m_Ran = m_Ran - 1.2;
		foreach (Widget glow : m_Glows)
		{
			if (glow)
				glow.SetPos(m_Ran * 1.25 - 0.5, 0);
		}
	}
}
