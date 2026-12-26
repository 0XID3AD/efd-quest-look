const float EFQ_BULK_ROOM = 337;

modded class EFTK_Menu
{
	protected bool m_EFQ_On;
	protected int m_EFQ_Kind;
	protected ref array<Widget> m_EFQ_Kinds;
	protected Widget m_EFQ_TabAll;
	protected Widget m_EFQ_Collect;
	protected int m_EFQ_PagesRead;

	override Widget Init()
	{
		m_EFQ_On = false;
		if (EFQ_Ui.s_Broken)
			return super.Init();
		TStringArray needed = {"TraderStrip", "PanelHost", "BtnBack", "SearchEdit", "BtnHandAll", "BtnTabStory", "BtnTabSide", "BtnTabOps"};
		Widget made = EFQ_Ui.Whole("menu", needed);
		if (!made)
		{
			Print("[EFD_QuestLook] the new quest screen did not load, opening the original one");
			return super.Init();
		}
		m_EFQ_On = true;
		layoutRoot = made;
		EFQ_Ui.Stage(made.FindAnyWidget("EfqStage"));
		EFQ_Ui.SpreadStrip(made, "TopBg", 0, 84.0 / 1080);
		EFQ_Ui.SpreadStrip(made, "TopLine", 84.0 / 1080, EFQ_Ui.LinePx(1, EFQ_Ui.TextScale()));
		m_BackInput = GetUApi().GetInputByID(UAUIBack).GetPersistentWrapper();
		m_SearchEdit = EditBoxWidget.Cast(made.FindAnyWidget("SearchEdit"));
		m_SearchEdit.SetTextColor(EFQ_TEXT);
		m_SearchHint = made.FindAnyWidget("SearchHint");
		m_KappaIcon = made.FindAnyWidget("KappaIcon");
		m_KappaText = TextWidget.Cast(made.FindAnyWidget("KappaText"));
		m_BtnBack = ButtonWidget.Cast(made.FindAnyWidget("BtnBack"));
		m_BtnTracker = made.FindAnyWidget("BtnTracker");
		m_Strip = made.FindAnyWidget("TraderStrip");
		m_RepCaption = TextWidget.Cast(made.FindAnyWidget("RepCaption"));
		m_RepValue = TextWidget.Cast(made.FindAnyWidget("RepValue"));
		m_XpBarTrack = made.FindAnyWidget("XpBarTrack");
		m_XpBarFill = made.FindAnyWidget("XpBarFill");
		m_ActiveText = TextWidget.Cast(made.FindAnyWidget("ActiveText"));
		m_PanelHostFrame = made.FindAnyWidget("PanelHost");
		m_BtnSimpleView = made.FindAnyWidget("BtnSimpleView");
		m_BtnAcceptAll = made.FindAnyWidget("BtnAcceptAll");
		m_LblAcceptAll = TextWidget.Cast(made.FindAnyWidget("BtnAcceptAllLabel"));
		m_EFQ_Collect = made.FindAnyWidget("BtnCollectAll");
		m_BtnHandAll = made.FindAnyWidget("BtnHandAll");
		m_LblHandAll = TextWidget.Cast(made.FindAnyWidget("BtnHandAllLabel"));
		m_PlayerName = TextWidget.Cast(made.FindAnyWidget("PlayerName"));
		if (m_PlayerName)
			m_PlayerName.SetText(EFQ_Ui.Cut(LocalName(), 14, 424, EFQ_F_HEAD));
		EFQ_Ui.Say(made, "BuildTag", "EFD_Tasks " + EFTK_BUILD);
		m_EFQ_TabAll = made.FindAnyWidget("BtnTabAll");
		m_TabStory = ButtonWidget.Cast(made.FindAnyWidget("BtnTabStory"));
		m_TabSide = ButtonWidget.Cast(made.FindAnyWidget("BtnTabSide"));
		m_TabOps = ButtonWidget.Cast(made.FindAnyWidget("BtnTabOps"));
		m_EFQ_Kinds = new array<Widget>();
		for (int i = 0; i < 5; i++)
			m_EFQ_Kinds.Insert(made.FindAnyWidget("ChipK" + i.ToString()));
		int tab = m_Tab;
		bool chosen = m_TabChosen;
		m_Tab = -1;
		m_TabChosen = true;
		m_Host = new EFTK_MenuHost(this);
		BuildPanel();
		EFQ_Panel ours = EFQ_Panel.Cast(m_Panel);
		if (!ours || !ours.EFQ_IsOurs())
		{
			Print("[EFD_QuestLook] the panel is not the new one, opening the original screen");
			m_Panel.Cleanup();
			m_Panel = null;
			m_EFQ_On = false;
			m_Tab = tab;
			m_TabChosen = chosen;
			layoutRoot = null;
			made.Unlink();
			return super.Init();
		}
		EFQ_ShowKinds();
		RenderTabs();
		RenderStrip(true);
		RenderTop();
		RenderBulk();
		RenderTrackerBox();
		return layoutRoot;
	}

	override protected void BuildPanel()
	{
		if (!m_EFQ_On)
		{
			super.BuildPanel();
			return;
		}
		if (m_Panel)
			m_Panel.Cleanup();
		EFQ_Ui.s_NewPanel = true;
		m_Panel = new EFQ_Panel(m_PanelHostFrame, m_Host);
		EFQ_Ui.s_NewPanel = false;
		m_Panel.SetKindGroup(m_EFQ_Kind);
		m_Panel.SetTab(m_Tab);
		m_Panel.SetTraderFilter(m_Trader);
		m_Panel.SetContext(m_Context);
	}

	override void OnHide()
	{
		bool wish = m_Leaving && m_WantSimple;
		bool failed = m_LoadFailed;
		super.OnHide();
		if (!wish || (failed && !m_EFQ_On))
			return;
		m_WantSimple = false;
		if (failed)
			EFQ_Ui.s_Broken = true;
		EFTK_ClientStore.WantOpen(m_Context);
	}

	override void Update(float timeslice)
	{
		EFQ_Panel panel = EFQ_Panel.Cast(m_Panel);
		if (m_EFQ_On && panel && !m_Gone && !m_Leaving && panel.IsAsking())
		{
			if (m_BackInput && m_BackInput.InputP().LocalPress())
			{
				panel.CloseBox();
				return;
			}
		}
		super.Update(timeslice);
		if (!m_EFQ_On || !panel || m_Gone || m_Leaving || panel.PagesRead() == m_EFQ_PagesRead)
			return;
		m_EFQ_PagesRead = panel.PagesRead();
		RenderBulk();
	}

	protected EFTK_ViewList EFQ_List()
	{
		if (m_Panel)
			return m_Panel.CurrentList();
		return null;
	}

	protected void EFQ_SetKind(int kind)
	{
		m_EFQ_Kind = kind;
		if (m_Panel)
			m_Panel.SetKindGroup(kind);
		EFQ_ShowKinds();
	}

	protected void EFQ_ShowKinds()
	{
		for (int i = 0; i < m_EFQ_Kinds.Count(); i++)
		{
			int state = EFQ_CHIP;
			if (i == m_EFQ_Kind)
				state = EFQ_LIT;
			EFQ_Ui.Paint(m_EFQ_Kinds[i], state);
		}
	}

	override protected void RenderTabs()
	{
		if (!m_EFQ_On)
		{
			super.RenderTabs();
			return;
		}
		EFTK_ViewList list = EFQ_List();
		bool story = list == null || m_Panel.TabHasRows(0);
		if (list && !story && m_Tab == 0)
		{
			m_Tab = -1;
			m_Panel.SetTab(-1);
		}
		TIntArray finished = {0, 0, 0, 0};
		TIntArray all = {0, 0, 0, 0};
		if (list)
		{
			foreach (EFTK_ViewRow r : list.Rows)
			{
				if (!r)
					continue;
				if (m_Trader != "" && r.Trader != m_Trader)
					continue;
				int type = EFTK_UiFmt.TabOf(r.TaskType) + 1;
				all[0] = all[0] + 1;
				all[type] = all[type] + 1;
				if (r.Status != EFTK_DONE)
					continue;
				finished[0] = finished[0] + 1;
				finished[type] = finished[type] + 1;
			}
		}
		array<Widget> tabs = new array<Widget>();
		tabs.Insert(m_EFQ_TabAll);
		tabs.Insert(m_TabStory);
		tabs.Insert(m_TabSide);
		tabs.Insert(m_TabOps);
		TStringArray words = {"#STR_EFQ_t_all", "#STR_EFTK_tab_story", "#STR_EFTK_tab_side", "#STR_EFTK_tab_operational"};
		TStringArray counts = new TStringArray();
		float sum = 0;
		int n = 0;
		for (int i = 0; i < tabs.Count(); i++)
		{
			string count = "";
			if (list)
				count = finished[i].ToString() + "/" + all[i].ToString();
			counts.Insert(count);
			bool shown = i != 1 || story;
			if (tabs[i])
				tabs[i].Show(shown);
			if (!shown)
				continue;
			sum += EFQ_TabWords(EFTK_UiFmt.Tr(words[i]), count, i > 0);
			n++;
		}
		float spare = (500 - sum) / n;
		float x = 288;
		for (int k = 0; k < tabs.Count(); k++)
		{
			if (k == 1 && !story)
				continue;
			int state = EFQ_REST;
			if (k == m_Tab + 1)
				state = EFQ_LIT;
			x = EFQ_PlaceTab(tabs[k], x, spare, EFTK_UiFmt.Tr(words[k]), counts[k]);
			EFQ_Ui.Paint(tabs[k], state);
		}
	}

	protected float EFQ_TabWords(string word, string count, bool icon)
	{
		float wide = EFQ_Ui.TextW(word, 13, EFQ_F_BOLD) + 6 + EFQ_Ui.TextW(count, 12, EFQ_F_HEAD);
		if (icon)
			wide += 21;
		return wide;
	}

	protected float EFQ_PlaceTab(Widget tab, float x, float spare, string word, string count)
	{
		if (!tab)
			return x;
		string name = tab.GetName();
		Widget icon = tab.FindAnyWidget(name + "Icon");
		Widget label = tab.FindAnyWidget(name + "Label");
		Widget number = tab.FindAnyWidget(name + "Count");
		bool drawn = icon != null;
		float wide = EFQ_TabWords(word, count, drawn) + spare;
		tab.SetPos(x / 1920, 156.0 / 1080);
		tab.SetSize(wide / 1920, 36.0 / 1080);
		float at = spare / 2;
		if (icon)
		{
			icon.SetPos(at / wide, 10.0 / 36);
			icon.SetSize(16 / wide, 16.0 / 36);
			at += 21;
		}
		if (label)
		{
			label.SetPos(at / wide, 0);
			label.SetSize(1 - at / wide, 1);
		}
		at += EFQ_Ui.TextW(word, 13, EFQ_F_BOLD) + 6;
		if (number)
		{
			number.SetPos(at / wide, 0);
			number.SetSize(1 - at / wide, 1);
		}
		EFQ_Ui.Say(tab, name + "Count", count);
		return x + wide;
	}

	override protected void OnNewList()
	{
		if (!m_EFQ_On)
		{
			super.OnNewList();
			return;
		}
		RenderTabs();
		RenderBulk();
		RenderStrip(false);
		RenderTop();
	}

	override protected void RenderTop()
	{
		super.RenderTop();
		EFTK_ViewList list = EFQ_List();
		if (!m_EFQ_On || !list)
			return;
		if (m_KappaText)
			m_KappaText.SetText(list.KappaHave.ToString() + " / " + list.KappaNeed.ToString());
		EFQ_Ui.Vis(layoutRoot, "KappaMark", list.KappaNeed > 0);
		int all = 0;
		int finished = 0;
		foreach (EFTK_ViewRow r : list.Rows)
		{
			if (!r || EFTK_UiFmt.TabOf(r.TaskType) == 2)
				continue;
			all++;
			if (r.Status == EFTK_DONE)
				finished++;
		}
		EFQ_Ui.Say(layoutRoot, "DoneText", finished.ToString() + " / " + all.ToString());
		EFQ_Ui.Vis(layoutRoot, "DoneLabel", all > 0);
		EFQ_Ui.Vis(layoutRoot, "DoneText", all > 0);
		string active = list.ActiveCount.ToString();
		if (list.MaxActive > 0)
			active = active + " / " + list.MaxActive.ToString();
		if (m_ActiveText)
			m_ActiveText.SetText(EFQ_Ui.Fill("#STR_EFQ_active_n", active));
	}

	override protected void RenderResets()
	{
		if (!m_EFQ_On)
		{
			super.RenderResets();
			return;
		}
		EFTK_ViewList list = EFQ_List();
		if (list)
		{
			float listAge = m_Panel.ListAge();
			EFQ_Reset("Daily", list.NextDaily, listAge);
			EFQ_Reset("Weekly", list.NextWeekly, listAge);
			return;
		}
		int daily = 0;
		int weekly = 0;
		float age = EFTK_ClientStore.Now() - EFTK_ClientStore.s_SessionAt;
		if (EFTK_ClientStore.Session())
		{
			weekly = EFTK_ClientStore.Session().NextWeekly;
			daily = EFTK_ClientStore.Session().NextDaily;
		}
		EFQ_Reset("Weekly", weekly, age);
		EFQ_Reset("Daily", daily, age);
	}

	protected void EFQ_Reset(string name, int seconds, float age)
	{
		EFQ_Ui.Vis(layoutRoot, name + "Label", seconds > 0);
		EFQ_Ui.Vis(layoutRoot, name + "Text", seconds > 0);
		float exact = seconds - age;
		int left = exact;
		if (seconds > 0)
			EFQ_Ui.Say(layoutRoot, name + "Text", EFTK_UiFmt.Countdown(left));
	}

	override protected void RenderTrackerBox()
	{
		if (m_EFQ_On)
			EFQ_Ui.Vis(layoutRoot, "TrackerOn", EFTK_TrackerPref.IsOn());
		else
			super.RenderTrackerBox();
	}

	override protected void RenderBulk()
	{
		super.RenderBulk();
		if (!m_EFQ_On)
			return;
		int ready = 0;
		int hand = 0;
		int accept = 0;
		bool readyHere = false;
		bool handHere = false;
		EFQ_Panel panel = EFQ_Panel.Cast(m_Panel);
		EFTK_ViewList list = EFQ_List();
		if (list && panel)
		{
			foreach (EFTK_ViewRow r : list.Rows)
			{
				if (EFTK_Draw.AcceptAllTakes(r))
					accept++;
				if (!EFTK_Draw.HandAllTakes(r))
					continue;
				bool here = panel.GoesHere(r);
				hand++;
				if (here)
					handHere = true;
				if (r.Status != EFTK_READY)
					continue;
				ready++;
				if (here)
					readyHere = true;
			}
		}
		int handState = EFQ_BulkState(hand, handHere);
		int collectState = EFQ_BulkState(ready, readyHere);
		int acceptState = EFQ_BulkState(accept, false);
		EFQ_Ui.Say(layoutRoot, "BtnCollectAllLabel", EFQ_Ui.Fill("#STR_EFQ_col_btn", ready.ToString()));
		EFQ_Ui.Paint(m_EFQ_Collect, collectState);
		EFQ_Ui.Paint(m_BtnHandAll, handState);
		EFQ_Ui.Paint(m_BtnAcceptAll, acceptState);
		TStringArray words = new TStringArray();
		words.Insert(EFQ_Ui.Fill("#STR_EFQ_col_btn", ready.ToString()));
		words.Insert(EFQ_Ui.Fill("#STR_EFTK_sim_handall", hand.ToString()));
		words.Insert(EFQ_Ui.Fill("#STR_EFTK_sim_acceptall", accept.ToString()));
		EFQ_PlaceBulk(words);
	}

	protected int EFQ_BulkState(int quests, bool lit)
	{
		if (quests == 0)
			return EFQ_GREY;
		if (lit)
			return EFQ_LIT;
		return EFQ_REST;
	}

	protected void EFQ_PlaceBulk(TStringArray words)
	{
		array<Widget> buttons = new array<Widget>();
		buttons.Insert(m_EFQ_Collect);
		buttons.Insert(m_BtnHandAll);
		buttons.Insert(m_BtnAcceptAll);
		float size = 14;
		float sum = EFQ_BULK_ROOM;
		while (sum > EFQ_BULK_ROOM - 48 && size > 9)
		{
			size = size - 1;
			sum = 0;
			foreach (string word : words)
				sum += EFQ_Ui.TextW(word, size, EFQ_F_BOLD);
		}
		float spare = (EFQ_BULK_ROOM - sum) / 3;
		float x = 288;
		for (int i = 0; i < buttons.Count(); i++)
		{
			Widget button = buttons[i];
			if (!button)
				continue;
			float wide = EFQ_Ui.TextW(words[i], size, EFQ_F_BOLD) + spare;
			button.SetPos(x / 1920, 1006.0 / 1080);
			button.SetSize(wide / 1920, 42.0 / 1080);
			x = x + wide + 6;
			TextWidget label = TextWidget.Cast(button.FindAnyWidget(button.GetName() + "Label"));
			if (label)
				EFQ_Ui.SetSizeOf(label, size, EFQ_Ui.TextScale());
		}
	}

	protected string EFQ_ReadyNames(EFTK_ViewList list)
	{
		if (!list)
			return "";
		TStringArray names = new TStringArray();
		int rest = 0;
		foreach (EFTK_ViewRow r : list.Rows)
		{
			if (!r || r.Status != EFTK_READY)
				continue;
			if (names.Count() < 6)
				names.Insert(EFTK_UiFmt.Tr(r.Title));
			else
				rest++;
		}
		if (names.Count() == 0)
			return "";
		string text = EFTK_UiFmt.JoinWith(names, ", ");
		if (rest > 0)
			text = text + ", " + EFQ_Ui.Fill("#STR_EFQ_more", rest.ToString());
		return EFQ_Ui.Fill("#STR_EFQ_col_names", text);
	}

	override protected void RenderStrip(bool rebuild)
	{
		super.RenderStrip(rebuild);
		if (!m_EFQ_On || m_Chips.Count() == 0)
			return;
		float each = Math.Min(66, 830.0 / m_Chips.Count());
		foreach (EFTK_TraderChipHandle h : m_Chips)
		{
			if (h && h.ChipRoot)
				h.ChipRoot.SetSize(1, EFQ_Ui.Px(each));
		}
		if (m_Strip)
			m_Strip.Update();
	}

	override protected void AddChip(string traderId)
	{
		if (!m_EFQ_On)
		{
			super.AddChip(traderId);
			return;
		}
		Widget made = EFQ_Ui.Make("trader", m_Strip);
		if (!made)
			return;
		EFTK_TraderChipHandle h = new EFTK_TraderChipHandle();
		h.ChipRoot = made;
		h.TraderId = traderId;
		m_Chips.Insert(h);
	}

	override protected void FillChip(EFTK_TraderChipHandle h)
	{
		if (!m_EFQ_On)
		{
			super.FillChip(h);
			return;
		}
		Widget root = h.ChipRoot;
		if (!root)
			return;
		string name = EFTK_UiFmt.Tr("#STR_EFQ_all_traders");
		if (h.TraderId == "")
		{
			EFQ_Ui.Say(root, "TrMono", EFTK_UiFmt.Tr("#STR_EFTK_all"));
			EFQ_Ui.Say(root, "TrSub", EFTK_UiFmt.Tr("#STR_EFQ_every"));
		}
		else
		{
			name = EFTK_UiFmt.TraderName(h.TraderId);
			EFQ_FillTrader(root, h.TraderId);
		}
		int ink = EFQ_TEXT2;
		int line = EFQ_LINE2;
		bool on = h.TraderId == m_Trader;
		if (on)
		{
			ink = EFQ_GOLD2;
			line = EFQ_GOLD;
		}
		EFQ_Ui.Say(root, "TrName", EFQ_Ui.Cut(EFTK_UiFmt.Upper(name), 17, 158, EFQ_F_BOLD));
		EFQ_Ui.Tint(root, "TrName", ink);
		EFQ_Ui.Edge(root, "TrBoxEdge", line);
		EFQ_Ui.Vis(root, "TrSel", on);
		EFQ_Ui.Vis(root, "TrMark", on);
		EFQ_FillBadges(root, h.TraderId);
	}

	protected void EFQ_FillTrader(Widget root, string traderId)
	{
		TextWidget mono = TextWidget.Cast(root.FindAnyWidget("TrMono"));
		ImageWidget face = ImageWidget.Cast(root.FindAnyWidget("TrPortrait"));
		bool drawn = EFTK_UiFmt.SetPortrait(face, mono, traderId);
		if (face)
			face.Show(drawn);
		string loyalty = "";
		string standing = "";
		int ink = EFQ_TEXT2;
		EFTK_ViewTraderInfo info = EFTK_ClientStore.CachedTraderInfo(traderId);
		if (info)
		{
			standing = EFTK_UiFmt.SignedStanding(info.Standing);
			if (info.Standing < 0)
				ink = EFQ_RUST2;
			if (info.Loyalty > 0)
				loyalty = EFQ_Ui.Fill("#STR_EFTK_loyalty_short", info.Loyalty.ToString());
		}
		EFQ_Ui.Say(root, "TrSub", loyalty);
		EFQ_Ui.Say(root, "TrStand", standing);
		EFQ_Ui.Tint(root, "TrStand", ink);
		float x = 67;
		if (loyalty != "")
			x = 77 + EFQ_Ui.TextW(loyalty, 14, EFQ_F_HEAD);
		Widget stand = root.FindAnyWidget("TrStand");
		if (stand)
			stand.SetPos(x / 232, 35.0 / 66);
	}

	protected void EFQ_FillBadges(Widget root, string traderId)
	{
		int ready = 0;
		int active = 0;
		int fresh = 0;
		bool hand = false;
		EFTK_ViewList list = EFQ_List();
		if (list)
		{
			foreach (EFTK_ViewTraderInfo info : list.TraderInfo)
			{
				if (!info || (traderId != "" && info.Id != traderId))
					continue;
				fresh += info.Available;
				active += info.Active;
				ready += info.Ready;
				if (info.HandOverNow)
					hand = true;
			}
		}
		if (list && traderId == "")
		{
			ready = EFQ_CountRows(list, EFTK_READY, ready);
			active = EFQ_CountRows(list, EFTK_ACTIVE, active);
			fresh = EFQ_CountRows(list, EFTK_AVAILABLE, fresh);
			foreach (EFTK_ViewRow r : list.Rows)
			{
				if (r && (r.RowBits & EFTK_RB_HANDNOW) != 0)
					hand = true;
			}
		}
		EFQ_Badge(root, "TrReady", ready);
		EFQ_Badge(root, "TrActive", active);
		EFQ_Badge(root, "TrNew", fresh);
		EFQ_Ui.Vis(root, "TrHandBg", hand);
		EFQ_Ui.Vis(root, "TrHand", hand);
	}

	protected int EFQ_CountRows(EFTK_ViewList list, int status, int atLeast)
	{
		int n = 0;
		foreach (EFTK_ViewRow r : list.Rows)
		{
			if (r && r.Status == status)
				n++;
		}
		if (n < atLeast)
			return atLeast;
		return n;
	}

	protected void EFQ_Badge(Widget root, string name, int n)
	{
		EFQ_Ui.Vis(root, name + "Bg", n > 0);
		EFQ_Ui.Vis(root, name, n > 0);
		EFQ_Ui.Say(root, name, n.ToString());
	}

	override bool OnClick(Widget w, int x, int y, int button)
	{
		if (!m_EFQ_On)
			return super.OnClick(w, x, y, button);
		if (!w || m_Gone || button != MouseState.LEFT)
			return false;
		EFQ_Panel panel = EFQ_Panel.Cast(m_Panel);
		if (!panel)
			return super.OnClick(w, x, y, button);
		if (panel.IsAsking())
		{
			panel.OnClick(w, x, y, button);
			EFQ_OpenWanted(panel);
			return true;
		}
		if (w.GetName() == "SearchBox")
		{
			SetFocus(m_SearchEdit);
			return true;
		}
		int kind = m_EFQ_Kinds.Find(w);
		if (kind >= 0)
		{
			EFQ_SetKind(kind);
			EFTK_Sound.Click();
			return true;
		}
		if (w == m_EFQ_TabAll)
		{
			SetTab(-1);
			EFTK_Sound.Click();
			return true;
		}
		if (w == m_BtnHandAll || w == m_EFQ_Collect)
		{
			panel.AskHandAll(w == m_EFQ_Collect);
			return true;
		}
		bool took = super.OnClick(w, x, y, button);
		if (!m_Gone && !m_Leaving)
			EFQ_OpenWanted(panel);
		return took;
	}

	protected void EFQ_OpenWanted(EFQ_Panel panel)
	{
		int id = panel.TakeWanted();
		if (id <= 0 || !panel.RowOf(id))
			return;
		int by = panel.HiddenBy(id);
		if ((by & EFQ_BY_SEARCH) != 0)
		{
			if (m_SearchEdit)
				m_SearchEdit.SetText("");
			if (m_SearchHint)
				m_SearchHint.Show(true);
			panel.SetSearch("");
		}
		if ((by & EFQ_BY_KIND) != 0)
			EFQ_SetKind(0);
		if ((by & EFQ_BY_TAB) != 0)
			SetTab(-1);
		if ((by & EFQ_BY_TRADER) != 0)
			SelectTrader("");
		panel.OpenQuest(id);
	}

	override bool OnMouseEnter(Widget w, int x, int y)
	{
		if (!m_EFQ_On)
			return super.OnMouseEnter(w, x, y);
		EFQ_Ui.Hover(w, true);
		if (w && w == m_BtnHandAll && m_Panel)
			m_Panel.Hint(EFTK_Draw.HandAllNames(m_Panel.CurrentList()));
		if (w && w == m_EFQ_Collect && m_Panel)
			m_Panel.Hint(EFQ_ReadyNames(EFQ_List()));
		return false;
	}

	override bool OnMouseLeave(Widget w, Widget enterW, int x, int y)
	{
		if (!m_EFQ_On)
			return super.OnMouseLeave(w, enterW, x, y);
		EFQ_Ui.Hover(w, false);
		return false;
	}
}

modded class EFTK_SimpleMenu
{
	override void OnHide()
	{
		bool wish = m_WantFull;
		super.OnHide();
		if (!wish)
			return;
		m_WantFull = false;
		EFTK_ClientStore.WantOpen(m_Context);
	}
}

modded class EFTK_ChooserMenu
{
	override void OnHide()
	{
		bool wish = m_Picked;
		super.OnHide();
		if (!wish)
			return;
		m_Picked = false;
		EFTK_ClientStore.WantOpen(m_Context);
	}
}
