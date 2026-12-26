class EFQ_SortBox
{
	ref EFQ_Motion Motion;
	protected Widget m_Parent;
	protected Widget m_Root;

	void EFQ_SortBox(Widget parent = null, EFQ_Motion motion = null)
	{
		m_Parent = parent;
		Motion = motion;
	}

	bool IsOpen()
	{
		return m_Root != null;
	}

	void LetGo()
	{
		m_Root = null;
		m_Parent = null;
	}

	void Shut()
	{
		if (Motion)
			Motion.Clear();
		if (m_Root)
			m_Root.Unlink();
		m_Root = null;
	}

	void Open(int col, bool backwards)
	{
		Shut();
		if (!m_Parent)
			return;
		m_Root = EFQ_Ui.Make("sort", m_Parent);
		if (!m_Root)
			return;
		m_Root.SetSort(EFQ_ABOVE);
		EFQ_Ui.Spread(m_Root, "SortDim");
		for (int i = EFTK_SORT_TRADER; i <= EFTK_SORT_PIN; i++)
		{
			string name = "SortBy" + i.ToString();
			bool on = i == col;
			EFQ_Ui.Vis(m_Root, name + "Caret", on);
			EFQ_Ui.Turn(m_Root, name + "Caret", backwards);
			if (on)
				EFQ_Ui.Tint(m_Root, name + "Label", EFQ_GOLD2);
		}
		if (Motion)
			Motion.OpenWindow(m_Root, "SortMove");
	}

	int OnClick(Widget w)
	{
		if (!m_Root || !w)
			return 0;
		string name = w.GetName();
		if (name == "SortBack")
			return 0;
		if (name.IndexOf("SortBy") != 0)
			return -1;
		string number = name.Substring(6, 1);
		return number.ToInt();
	}
}

class EFQ_Confirm extends EFTK_ConfirmModal
{
	ref EFQ_Motion Motion;

	void EFQ_Confirm(Widget parent = null)
	{
	}

	override void CloseModal()
	{
		if (Motion)
			Motion.Clear();
		super.CloseModal();
	}

	override void OpenModal(string title, string text, string costIcon, string costText, int action, int taskId, int arg)
	{
		CloseModal();
		if (!m_Parent)
			return;
		string piece = "confirm";
		if (costText == "" && EFQ_Ui.Lines(text, 18, 570, EFQ_F_BODY) <= 2)
			piece = "confirm2";
		m_Root = EFQ_Ui.Make(piece, m_Parent);
		if (!m_Root)
		{
			super.OpenModal(title, text, costIcon, costText, action, taskId, arg);
			return;
		}
		m_Root.SetSort(EFQ_ABOVE);
		EFQ_Ui.Spread(m_Root, "DimBack");
		EFQ_Ui.Spread(m_Root, "ConfirmDim");
		m_BtnConfirm = m_Root.FindAnyWidget("BtnConfirm");
		m_BtnCancel = m_Root.FindAnyWidget("BtnCancel");
		EFQ_Ui.Paint(m_BtnConfirm, EFQ_GO);
		EFQ_Ui.Paint(m_BtnCancel, EFQ_REST);
		EFQ_Ui.Say(m_Root, "ConfirmTitle", EFQ_Ui.Cut(EFTK_UiFmt.Upper(title), 25, 576, EFQ_F_BOLD));
		TextWidget words = TextWidget.Cast(m_Root.FindAnyWidget("ConfirmText"));
		if (words)
		{
			EFQ_Ui.SetSizeOf(words, EFQ_Ui.FitSize(text, 18, 570, 136, EFQ_F_BODY), EFQ_Ui.TextScale());
			words.SetText(text);
		}
		EFQ_Ui.Say(m_Root, "ConfirmCost", costText);
		Widget cost = m_Root.FindAnyWidget("ConfirmCost");
		if (cost && costText != "" && costIcon != "")
		{
			EFQ_Ui.Pic(m_Root, "ConfirmIcon", costIcon, EFQ_GOLD);
			cost.SetPos(62.0 / 640, 214.0 / 330);
		}
		ConfirmAction = action;
		ConfirmTask = taskId;
		ConfirmArg = arg;
		if (Motion)
			Motion.OpenWindow(m_Root, "ConfirmMove");
	}

	override int OnClick(Widget w)
	{
		if (m_Root && w && w.GetName() == "ConfirmDim")
			return 2;
		return super.OnClick(w);
	}
}

class EFQ_Complete extends EFTK_CompleteOverlay
{
	ref EFQ_Motion Motion;

	void EFQ_Complete(Widget parent = null)
	{
	}

	override void CloseOverlay()
	{
		if (Motion)
			Motion.Clear();
		super.CloseOverlay();
	}

	override void OpenOverlay(EFTK_ViewTask d, int before, int after)
	{
		CloseOverlay();
		if (!m_Parent || !d)
			return;
		array<ref EFTK_ViewReward> got = new array<ref EFTK_ViewReward>();
		EFQ_Rewards.Paid(d, got);
		string piece = "complete1";
		int fits = 3;
		float high = 446;
		if (got.Count() > 6)
		{
			piece = "complete4";
			fits = 12;
			high = 710;
		}
		else if (got.Count() > 3)
		{
			piece = "complete2";
			fits = 6;
			high = 534;
		}
		m_Root = EFQ_Ui.Make(piece, m_Parent);
		if (!m_Root)
		{
			super.OpenOverlay(d, before, after);
			return;
		}
		m_Root.SetSort(EFQ_ABOVE);
		EFQ_Ui.Spread(m_Root, "DimBack");
		EFQ_Ui.Spread(m_Root, "CompleteClick");
		if (Motion)
			Motion.OpenWindow(m_Root, "CompleteMove");
		FollowUpId = d.FollowUpId;
		ImageWidget face = ImageWidget.Cast(m_Root.FindAnyWidget("CompletePortrait"));
		TextWidget mono = TextWidget.Cast(m_Root.FindAnyWidget("CompleteMono"));
		bool drawn = EFTK_UiFmt.SetPortrait(face, mono, d.Trader);
		if (face)
			face.Show(drawn);
		string who = d.TraderName;
		if (who == "")
			who = EFTK_UiFmt.TraderName(d.Trader);
		EFQ_Ui.Say(m_Root, "CompleteEyebrow", EFQ_Ui.Fill("#STR_EFQ_complete", EFTK_UiFmt.Upper(who)));
		EFQ_Ui.Say(m_Root, "CompleteTitle", EFQ_Ui.Cut(EFTK_UiFmt.Upper(d.Title), 32, 624, EFQ_F_BOLD));
		string standing = "";
		if (before != after)
			standing = EFQ_Ui.Fill("#STR_EFQ_standing", EFTK_UiFmt.TraderName(d.Trader), EFTK_Text.FormatStanding(before), EFTK_Text.FormatStanding(after));
		EFQ_Ui.Say(m_Root, "CompleteStanding", standing);
		if (after < before)
			EFQ_Ui.Tint(m_Root, "CompleteStanding", EFQ_RUST2);
		string line = d.Success;
		if (line == "")
			line = d.Briefing;
		line = EFQ_Ui.CutLines(EFTK_UiFmt.Keys(line), 18, 680, EFQ_F_BODY, 4);
		EFQ_Ui.Say(m_Root, "CompleteText", line);
		float tall = EFQ_LINEH * 18 * EFQ_Ui.Lines(line, 18, 680, EFQ_F_BODY);
		Widget bar = m_Root.FindAnyWidget("CompleteBar");
		if (bar)
		{
			bar.Show(line != "");
			bar.SetPos(36.0 / 788, (204 - tall / 2) / high);
			bar.SetSize(EFQ_Ui.LinePx(2, EFQ_Ui.TextScale()), EFQ_Ui.Px(tall));
		}
		Widget wrap = m_Root.FindAnyWidget("CompleteWrap");
		if (!wrap)
			return;
		if (got.Count() == 0)
			EFQ_Ui.Vis(m_Root, "CompleteGot", false);
		int most = got.Count();
		if (most > fits)
			most = fits - 1;
		for (int i = 0; i < most; i++)
		{
			EFTK_TileHandle tile = EFQ_Ui.Reward(wrap, got[i], d.Trader, true, m_Previews, true);
			if (tile && Motion)
				Motion.Pop(tile.TileRoot, EFQ_OPEN_LONG + i * EFQ_TILE_STEP, wrap);
		}
		EFQ_Ui.More(wrap, got.Count() - most, 88);
		wrap.Update();
	}
}
