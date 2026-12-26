const int EFQ_T_WAIT = 0;
const int EFQ_T_WORK = 1;
const int EFQ_T_DONE = 2;
const int EFQ_T_FAIL = 3;

const float EFQ_HW_X     = 540;
const float EFQ_HW_WIDE  = 840;
const float EFQ_HW_HEAD  = 134;
const float EFQ_HW_FOOT  = 96;
const float EFQ_HW_MOST  = 730;
const float EFQ_HW_ROW   = 62;
const float EFQ_HW_LIST  = 776;
const float EFQ_HW_INNER = 730;
const float EFQ_HW_TITLE = 52;
const float EFQ_HW_NAME  = 40;
const float EFQ_HW_ITEM  = 68;
const float EFQ_HW_PAY   = 88;
const int   EFQ_HW_TILES = 12;

const float EFQ_HA_PAUSE = 0.1;
const float EFQ_HA_SLOW  = 0.35;
const float EFQ_HA_BUSY  = 0.6;
const float EFQ_HA_LOST  = 3.0;

class EFQ_Give
{
	string ClassName;
	int Amount;
	bool UpTo;
}

class EFQ_Take
{
	int TaskId;
	string Title;
	string Trader;
	bool Ready;
	bool On = true;
	bool Open;
	bool Read;
	bool Finishes;
	bool Shares;
	bool Shuts;
	bool Elsewhere;
	int Picks;
	int Mask;
	bool Shown;
	string Why;
	int Items;
	int Coins;
	ref array<ref EFQ_Give> Gives;
	ref array<ref EFTK_ViewReward> Gets;
	ref array<ref EFTK_ViewReward> Choices;

	int State;
	int Serial;
	bool Handed;
	bool Finished;
	string Note;
	string Before;

	Widget Root;
	ref array<Widget> Tiles;
	ref array<ref EFTK_TileHandle> PickTiles;
	string RowSig;
	string TileSig;

	void EFQ_Take()
	{
		Gives = new array<ref EFQ_Give>();
		Gets = new array<ref EFTK_ViewReward>();
		Choices = new array<ref EFTK_ViewReward>();
		Tiles = new array<Widget>();
		PickTiles = new array<ref EFTK_TileHandle>();
	}

	bool CanGo()
	{
		return Why == "";
	}

	bool LeftOut()
	{
		return Read && !Ready && Why == "" && Items == 0;
	}

	bool NeedsPick()
	{
		return Ready && Picks > 0 && Mask == 0 && Why == "";
	}

	bool CanTick()
	{
		return Why == "" && !LeftOut() && !NeedsPick();
	}

	bool Ticked()
	{
		return On && CanTick();
	}

	bool Goes()
	{
		return Ticked() && (Ready || Items > 0);
	}

	bool Pays()
	{
		return Ready || (Finishes && Picks == 0 && !Shuts);
	}

	int CountPicked()
	{
		int n = 0;
		for (int i = 0; i < 31; i++)
		{
			if ((Mask & (1 << i)) != 0)
				n++;
		}
		return n;
	}

	int PickArg()
	{
		if (!Ready || Picks == 0)
			return 0;
		if (Picks > 1)
			return Mask;
		for (int i = 0; i < 31; i++)
		{
			if ((Mask & (1 << i)) != 0)
				return i;
		}
		return 0;
	}

	static int Lines(int tiles)
	{
		return (tiles + 2) / 3;
	}

	float DropTall()
	{
		float tall = Lines(Gives.Count()) * EFQ_HW_ITEM + Lines(Gets.Count()) * EFQ_HW_PAY;
		if (Gives.Count() > 0 && Gets.Count() > 0)
			tall = tall + EFQ_HW_NAME;
		if (Choices.Count() > 0)
			tall = tall + EFQ_HW_NAME + Lines(Choices.Count()) * EFQ_HW_PAY;
		if (tall > 0)
			tall = tall + 14;
		return tall;
	}

	float Tall()
	{
		if (!Open)
			return EFQ_HW_ROW;
		return EFQ_HW_ROW + DropTall();
	}
}

class EFQ_HandAll
{
	protected EFQ_Panel m_Owner;
	protected Widget m_Parent;
	protected Widget m_Root;
	protected Widget m_Scroll;
	protected Widget m_Wrap;
	protected Widget m_BtnGo;
	protected Widget m_BtnClose;
	protected Widget m_BtnAll;
	protected EFTK_PreviewCache m_Previews;
	protected ref EFQ_Motion m_Motion;
	protected bool m_Collect;
	protected ref array<ref EFQ_Take> m_Takes;
	protected bool m_Again;
	protected float m_Top;
	protected bool m_Settles;
	protected float m_HeardAt;
	protected float m_AskAt;
	protected ref TStringArray m_Short;
	protected bool m_Loose;

	protected bool m_Built;
	protected Widget m_PayHead;
	protected Widget m_Tray;
	protected Widget m_ReadyHead;
	protected Widget m_GiveHead;
	protected Widget m_BtnMore;
	protected ref array<Widget> m_TrayTiles;
	protected string m_TraySig;
	protected float m_TrayTall;
	protected bool m_AllTiles;

	protected ref TIntArray m_Queue;
	protected bool m_Running;
	protected bool m_Over;
	protected bool m_Stop;
	protected int m_At;
	protected int m_WholeAt = -1;
	protected int m_Total;
	protected int m_Serial;
	protected int m_Heard;
	protected float m_SentAt;
	protected float m_NextAt;
	protected float m_Pause;
	protected int m_Tries;
	protected int m_Repeats;
	protected bool m_Lost;
	protected string m_Words;

	void EFQ_HandAll(EFQ_Panel owner = null, Widget parent = null, EFTK_PreviewCache previews = null)
	{
		m_Owner = owner;
		m_Parent = parent;
		m_Previews = previews;
		m_Motion = new EFQ_Motion();
		m_Takes = new array<ref EFQ_Take>();
		m_TrayTiles = new array<Widget>();
		m_Short = new TStringArray();
		m_Queue = new TIntArray();
	}

	bool IsOpen()
	{
		return m_Root != null;
	}

	bool IsRunning()
	{
		return m_Running;
	}

	void LetGo()
	{
		m_Motion.Clear();
		m_Root = null;
		m_Scroll = null;
		m_Wrap = null;
		m_Running = false;
		m_Built = false;
		m_PayHead = null;
		m_Tray = null;
		m_ReadyHead = null;
		m_GiveHead = null;
		m_BtnMore = null;
		m_TrayTiles.Clear();
		m_Takes.Clear();
	}

	void Shut()
	{
		if (m_Root)
		{
			m_Root.Unlink();
			if (m_Parent)
				SetFocus(m_Parent);
		}
		LetGo();
		m_BtnGo = null;
		m_BtnClose = null;
		m_BtnAll = null;
	}

	void Start(bool collect)
	{
		Shut();
		if (!m_Parent || !m_Owner)
			return;
		m_Root = EFQ_Ui.Make("hand", m_Parent);
		if (!m_Root)
			return;
		m_Collect = collect;
		m_Root.SetSort(EFQ_ABOVE);
		EFQ_Ui.Spread(m_Root, "DimBack");
		EFQ_Ui.Spread(m_Root, "HandDim");
		m_Scroll = m_Root.FindAnyWidget("HandScroll");
		m_Wrap = m_Root.FindAnyWidget("HandWrap");
		m_BtnGo = m_Root.FindAnyWidget("BtnHandGo");
		m_BtnClose = m_Root.FindAnyWidget("BtnHandClose");
		m_BtnAll = m_Root.FindAnyWidget("HdAll");
		m_Top = -1;
		m_Settles = true;
		m_AllTiles = false;
		m_Over = false;
		m_Stop = false;
		m_Again = false;
		m_Words = "";
		m_HeardAt = EFTK_ClientStore.Now();
		m_AskAt = m_HeardAt + 1.5;
		if (!Sync())
			return;
		Plan();
		DrawAll();
		m_Motion.OpenWindow(m_Root, "HandMove");
		SetFocus(m_Root);
	}

	void Touch()
	{
		m_Again = true;
		m_HeardAt = EFTK_ClientStore.Now();
	}

	void Update(float timeslice)
	{
		if (!m_Root)
			return;
		m_Motion.Update(timeslice);
		EFQ_Ui.TrimLine(m_PayHead, m_Scroll);
		EFQ_Ui.TrimLine(m_ReadyHead, m_Scroll);
		EFQ_Ui.TrimLine(m_GiveHead, m_Scroll);
		float now = EFTK_ClientStore.Now();
		if (m_Running)
		{
			Work(now);
			return;
		}
		if (m_Over)
		{
			if (m_Again)
				DrawAll();
			m_Again = false;
			return;
		}
		int unread = Unread();
		if (unread > 0 && now > m_AskAt)
		{
			m_AskAt = now + 1.5;
			m_Owner.QueuePages();
			if (now - m_HeardAt > EFQ_HA_LOST)
				m_Again = true;
		}
		if (!m_Again)
			return;
		m_Again = false;
		if (!Sync())
			return;
		Plan();
		DrawAll();
	}

	void WantPages(notnull TIntArray ids)
	{
		if (!m_Root || !m_Over)
			return;
		foreach (EFQ_Take t : m_Takes)
		{
			if (t.State == EFQ_T_DONE && t.Finished && !PaidPage(t))
				ids.Insert(t.TaskId);
		}
	}

	protected EFTK_ViewTask PaidPage(EFQ_Take t)
	{
		EFTK_ViewTask d = EFTK_ClientStore.CachedDetail(t.TaskId);
		if (!d || d.Serial < t.Serial)
			return null;
		return d;
	}

	protected EFQ_Take FindTake(int taskId)
	{
		foreach (EFQ_Take t : m_Takes)
		{
			if (t.TaskId == taskId)
				return t;
		}
		return null;
	}

	protected bool Sync()
	{
		array<EFTK_ViewRow> rows = new array<EFTK_ViewRow>();
		m_Owner.HandRows(rows, m_Collect);
		if (rows.Count() == 0)
		{
			Shut();
			return false;
		}
		bool same = rows.Count() == m_Takes.Count();
		for (int i = 0; i < rows.Count(); i++)
		{
			if (!same)
				break;
			bool ready = rows[i].Status == EFTK_READY;
			same = m_Takes[i].TaskId == rows[i].Id && m_Takes[i].Ready == ready;
		}
		if (same)
			return true;
		array<ref EFQ_Take> fresh = new array<ref EFQ_Take>();
		foreach (EFTK_ViewRow r : rows)
		{
			EFQ_Take t = new EFQ_Take();
			t.TaskId = r.Id;
			t.Title = EFTK_UiFmt.Tr(r.Title);
			t.Trader = r.Trader;
			t.Ready = r.Status == EFTK_READY;
			EFQ_Take was = FindTake(r.Id);
			if (was)
			{
				t.On = was.On;
				t.Open = was.Open;
				t.Mask = was.Mask;
				t.Shown = was.Shown;
			}
			fresh.Insert(t);
		}
		DropRows();
		m_Takes = fresh;
		return true;
	}

	protected int Unread()
	{
		int n = 0;
		foreach (EFQ_Take t : m_Takes)
		{
			if (!t.Read)
				n++;
		}
		return n;
	}

	protected bool NoneHere()
	{
		foreach (EFQ_Take t : m_Takes)
		{
			if (!t.Elsewhere)
				return false;
		}
		return m_Takes.Count() > 0;
	}

	protected string WhyNot(EFQ_Take t, EFTK_ViewTask d)
	{
		int needs = EFTK_AB_HANDIN;
		if (t.Ready)
			needs = EFTK_AB_COMPLETE;
		if ((d.Actions & needs) != 0)
		{
			if (t.Ready && t.Shuts)
				return EFTK_UiFmt.Tr("#STR_EFQ_all_shuts");
			return "";
		}
		t.Elsewhere = true;
		TStringArray at = d.TurnInNames;
		if (at.Count() == 0)
			at = d.GiverNames;
		if (at.Count() == 0 || at[0] == "")
			return EFTK_UiFmt.Tr("#STR_EFTK_msg_not_at_board");
		return EFQ_Ui.Fill("#STR_EFTK_hint_hand_in_where", at[0]);
	}

	protected void Plan()
	{
		m_Short.Clear();
		TStringArray given = new TStringArray();
		TIntArray amounts = new TIntArray();
		bool late = EFTK_ClientStore.Now() - m_HeardAt > EFQ_HA_LOST;
		foreach (EFQ_Take t : m_Takes)
		{
			t.Gives.Clear();
			t.Gets.Clear();
			t.Choices.Clear();
			t.Items = 0;
			t.Coins = 0;
			t.Finishes = false;
			t.Elsewhere = false;
			t.Why = "";
			EFTK_ViewTask d = EFTK_ClientStore.CachedDetail(t.TaskId);
			EFTK_ViewRow row = m_Owner.RowOf(t.TaskId);
			bool read = d && row && m_Owner.IsPageFresh(row);
			t.Read = read;
			if (!t.Read && late)
			{
				t.Read = true;
				t.Why = EFTK_UiFmt.Tr("#STR_EFQ_all_unread");
				continue;
			}
			if (!d || (row && d.Status != row.Status))
				continue;
			t.Picks = d.ChoicePick;
			bool shuts = d.Rivals.Count() > 0 || (row && (row.RowBits & EFTK_RB_EXCLUSIVE) != 0);
			t.Shuts = shuts;
			if (t.Read)
				t.Why = WhyNot(t, d);
			if (!t.Ready)
				PlanTake(t, d, given, amounts);
			if (t.Pays())
				EFQ_Rewards.Promised(d, t.Gets);
			if (t.Ready && t.Picks > 0)
				PlanPicks(t, d);
			if (t.Ready || !t.On || t.Why != "")
				continue;
			foreach (EFQ_Give g : t.Gives)
			{
				given.Insert(g.ClassName);
				amounts.Insert(g.Amount);
			}
		}
		MarkShared();
	}

	protected void PlanPicks(EFQ_Take t, EFTK_ViewTask d)
	{
		EFQ_Rewards.Choices(d, t.Choices);
		if (t.Shown || t.Why != "")
			return;
		t.Shown = true;
		t.Open = true;
	}

	protected void PlanTake(EFQ_Take t, EFTK_ViewTask d, TStringArray given, TIntArray amounts)
	{
		EFQ_Bag bag = m_Owner.Bag();
		TStringArray mine = new TStringArray();
		TIntArray taken = new TIntArray();
		bool all = true;
		foreach (EFTK_ViewObjective o : d.Objectives)
		{
			if (!o || o.Done)
				continue;
			int left = o.Need - o.Have;
			if (o.Failed || o.Hidden || !o.CanHandIn)
			{
				if (!o.IsOptional)
					all = false;
				continue;
			}
			bool pool = EFTK_Draw.IsPool(o);
			TIntArray free = new TIntArray();
			int sum = 0;
			foreach (EFTK_ViewLine line : o.Lines)
			{
				int n = 0;
				if (line && !line.Blocked && line.Owned > 0)
				{
					int wants = line.Need - line.Have;
					if (pool)
						wants = left;
					int before = Promised(bag, line.ClassName, given, amounts);
					int spare = line.Owned - before - Promised(bag, line.ClassName, mine, taken);
					n = Math.Max(0, Math.Min(wants, spare));
					if (n < wants && n < line.Owned && before > 0)
						m_Short.Insert(line.ClassName);
				}
				free.Insert(n);
				sum = sum + n;
			}
			bool either = pool && sum > left;
			int still = left;
			for (int i = 0; i < o.Lines.Count(); i++)
			{
				int amount = Math.Min(free[i], still);
				if (either)
					amount = free[i];
				if (amount <= 0)
					continue;
				if (!either)
					still = still - amount;
				string cls = o.Lines[i].ClassName;
				AddGive(t, bag.Shown(cls), amount, either);
				mine.Insert(cls);
				taken.Insert(amount);
				if (either)
					continue;
				t.Items = t.Items + Pieces(cls, amount);
				if (EFTK_ClientStore.IsCurrency(cls))
					t.Coins = t.Coins + 1;
			}
			if (either)
			{
				t.Items = t.Items + left;
				still = 0;
			}
			if (still > 0 && !o.IsOptional)
				all = false;
		}
		bool finishes = all && t.Items > 0;
		t.Finishes = finishes;
	}

	protected void MarkShared()
	{
		m_Loose = false;
		EFQ_Bag bag = m_Owner.Bag();
		foreach (EFQ_Take t : m_Takes)
		{
			t.Shares = false;
			foreach (EFQ_Give g : t.Gives)
			{
				if (!IsShort(bag, g.ClassName))
					continue;
				t.Shares = true;
				if (g.UpTo)
					m_Loose = true;
			}
		}
	}

	protected bool IsShort(EFQ_Bag bag, string className)
	{
		foreach (string other : m_Short)
		{
			if (SameKind(bag, className, other))
				return true;
		}
		return false;
	}

	protected int Pieces(string className, int amount)
	{
		if (amount > 99 || EFTK_ClientStore.IsCurrency(className))
			return 1;
		return amount;
	}

	protected void AddSum(string className, int amount, TStringArray classes, TIntArray sums)
	{
		int at = classes.Find(className);
		if (at < 0)
		{
			classes.Insert(className);
			sums.Insert(amount);
			return;
		}
		int sum = sums[at] + amount;
		sums.Set(at, sum);
	}

	protected void AddMoney(EFQ_Take t, TStringArray classes, TIntArray sums)
	{
		foreach (EFQ_Give g : t.Gives)
		{
			if (EFTK_ClientStore.IsCurrency(g.ClassName))
				AddSum(g.ClassName, g.Amount, classes, sums);
		}
	}

	protected string Money(TStringArray classes, TIntArray sums, bool upper)
	{
		string text = "";
		for (int i = 0; i < classes.Count(); i++)
		{
			string name = EFQ_Ui.NameOf(classes[i]);
			if (upper)
				name = EFTK_UiFmt.Upper(name);
			if (text != "")
				text = text + " + ";
			text = text + EFQ_Ui.Num(sums[i]) + " " + name;
		}
		return text;
	}

	protected string SideOf(EFQ_Take t)
	{
		TStringArray classes = new TStringArray();
		TIntArray sums = new TIntArray();
		AddMoney(t, classes, sums);
		string text = Money(classes, sums, true);
		int things = t.Items - t.Coins;
		string rest = EFTK_UiFmt.Tr("#STR_EFQ_all_item");
		if (things != 1)
			rest = EFQ_Ui.Fill("#STR_EFQ_all_items", things.ToString());
		if (text == "")
			return rest;
		if (things > 0)
			text = text + " + " + rest;
		return EFQ_Ui.Cut(text, 14, 212, EFQ_F_BOLD);
	}

	protected string PaySide(EFQ_Take t, out bool money)
	{
		TStringArray classes = new TStringArray();
		TIntArray sums = new TIntArray();
		int rest = t.CountPicked();
		foreach (EFTK_ViewReward r : t.Gets)
		{
			if (EFQ_Rewards.IsMoney(r))
				AddSum(r.ClassName, r.Amount, classes, sums);
			else
				rest++;
		}
		string text = Money(classes, sums, true);
		money = text != "";
		if (money && rest > 0)
			text = text + " " + EFQ_Ui.Fill("#STR_EFQ_more", rest.ToString());
		if (money)
			return EFQ_Ui.Cut(text, 14, 212, EFQ_F_BOLD);
		if (rest == 0)
			return "";
		return EFTK_UiFmt.Upper(Rewards(rest));
	}

	protected void AddGive(EFQ_Take t, string className, int amount, bool upTo)
	{
		foreach (EFQ_Give g : t.Gives)
		{
			if (g.ClassName == className && g.UpTo == upTo)
			{
				g.Amount = g.Amount + amount;
				return;
			}
		}
		EFQ_Give add = new EFQ_Give();
		add.ClassName = className;
		add.Amount = amount;
		add.UpTo = upTo;
		t.Gives.Insert(add);
	}

	protected bool SameKind(EFQ_Bag bag, string a, string b)
	{
		string left = EFQ_Ui.Low(a);
		string right = EFQ_Ui.Low(b);
		if (left == right)
			return true;
		TStringArray mine = bag.KindsOf(a);
		if (mine.Find(right) >= 0)
			return true;
		TStringArray theirs = bag.KindsOf(b);
		return theirs.Find(left) >= 0;
	}

	protected int Promised(EFQ_Bag bag, string className, TStringArray classes, TIntArray amounts)
	{
		int sum = 0;
		for (int i = 0; i < classes.Count(); i++)
		{
			if (SameKind(bag, className, classes[i]))
				sum = sum + amounts[i];
		}
		return sum;
	}

	protected Widget AddHeading(string label)
	{
		Widget head = EFQ_Ui.Make("section", m_Wrap);
		if (!head)
			return null;
		EFQ_Ui.Say(head, "SecName", EFTK_UiFmt.Upper(EFTK_UiFmt.Tr(label)));
		EFQ_Ui.Vis(head, "SecLine", false);
		head.SetSize(1, EFQ_Ui.Px(EFQ_HW_TITLE));
		return head;
	}

	protected void DropRows()
	{
		m_TrayTiles.Clear();
		m_BtnMore = null;
		array<Widget> heads = new array<Widget>();
		heads.Insert(m_PayHead);
		heads.Insert(m_Tray);
		heads.Insert(m_ReadyHead);
		heads.Insert(m_GiveHead);
		foreach (Widget head : heads)
		{
			if (head)
				head.Unlink();
		}
		foreach (EFQ_Take t : m_Takes)
		{
			if (t.Root)
				t.Root.Unlink();
		}
		m_PayHead = null;
		m_Tray = null;
		m_ReadyHead = null;
		m_GiveHead = null;
		m_Built = false;
	}

	protected int CountReady()
	{
		int n = 0;
		foreach (EFQ_Take t : m_Takes)
		{
			if (t.Ready)
				n++;
		}
		return n;
	}

	protected void Build()
	{
		if (m_Built || !m_Wrap)
			return;
		m_Built = true;
		m_TraySig = "-";
		m_PayHead = AddHeading("#STR_EFQ_get");
		m_Tray = EFQ_Ui.Make("tray", m_Wrap);
		int ready = CountReady();
		foreach (EFQ_Take t : m_Takes)
		{
			if (t.Ready && !m_ReadyHead && !m_Collect)
				m_ReadyHead = AddHeading("#STR_EFQ_g_ready");
			else if (t.Ready && !m_ReadyHead)
				m_ReadyHead = AddHeading("#STR_EFQ_title");
			if (!t.Ready && !m_GiveHead && ready > 0)
				m_GiveHead = AddHeading("#STR_EFQ_all_give");
			t.Root = EFQ_Ui.Make("take", m_Wrap);
			t.RowSig = "";
			t.TileSig = "";
			if (t.Root)
				EFQ_Ui.Say(t.Root, "TkName", EFQ_Ui.Cut(t.Title, 17, 454, EFQ_F_BOLD));
		}
	}

	protected void DrawAll()
	{
		if (!m_Root)
			return;
		Build();
		int can = 0;
		int on = 0;
		int go = 0;
		int items = 0;
		int finished = 0;
		TStringArray classes = new TStringArray();
		TIntArray sums = new TIntArray();
		foreach (EFQ_Take t : m_Takes)
		{
			DrawTake(t);
			if (t.CanTick())
				can++;
			if (t.Ticked())
				on++;
			if (!t.Goes())
				continue;
			go++;
			items = items + t.Items - t.Coins;
			AddMoney(t, classes, sums);
			if (t.Pays())
				finished++;
		}
		bool every = can > 0 && on == can;
		int boxState = 0;
		if (every)
			boxState = 1;
		bool choosing = !m_Running && !m_Over;
		EFQ_Ui.Box(m_BtnAll, boxState);
		EFQ_Ui.Vis(m_Root, "HdAllTick", every);
		EFQ_Ui.Vis(m_Root, "HdAll", can > 1 && choosing);
		EFQ_Ui.Say(m_Root, "HdAllLabel", EFTK_UiFmt.Tr("#STR_EFQ_all_pick"));
		string picked = EFQ_Ui.Fill("#STR_EFQ_all_sum", on.ToString(), m_Takes.Count().ToString());
		if (m_Over)
			picked = EFQ_Ui.Fill("#STR_EFQ_all_run", CountOf(EFQ_T_DONE).ToString(), m_Takes.Count().ToString());
		EFQ_Ui.Say(m_Root, "HdSum", picked);
		int gets = DrawTray();
		DrawHead();

		int unread = Unread();
		string money = Money(classes, sums, false);
		string below = Total(money, items, finished);
		if (money != "" && EFQ_Ui.TextW(below, 15, EFQ_F_HEAD) > 366)
			below = Total(money, items, 0);
		if (m_Collect)
			below = EFQ_Ui.Fill("#STR_EFQ_col_sum", Rewards(gets), Quests(go));
		if (choosing && unread > 0)
			below = EFQ_Ui.Fill("#STR_EFQ_all_unread_n", Quests(unread));
		else if (choosing && go == 0)
			below = EFTK_UiFmt.Tr("#STR_EFQ_all_nothing");
		if (m_Running)
			below = EFQ_Ui.Fill("#STR_EFQ_all_run", CountPast().ToString(), m_Total.ToString());
		else if (m_Over)
			below = Outcome();
		EFQ_Ui.Say(m_Root, "HdResult", EFQ_Ui.Cut(below, 15, 366, EFQ_F_HEAD));
		DrawButtons(go);
		Place();
	}

	protected void DrawHead()
	{
		string title = "#STR_EFQ_all_title";
		string info = "#STR_EFQ_all_text";
		if (m_Collect)
		{
			title = "#STR_EFQ_col_title";
			info = "#STR_EFQ_col_text";
		}
		if (m_Over)
		{
			title = "#STR_EFQ_all_over_t";
			if (m_Collect)
				title = "#STR_EFQ_col_done";
			info = "#STR_EFQ_got_text";
			if (CountPaid() == 0)
				info = "";
			if (HasOwed())
				info = "#STR_EFQ_col_owed";
		}
		else if (NoneHere())
		{
			info = "#STR_EFQ_all_away";
		}
		EFQ_Ui.Say(m_Root, "HdTitle", EFTK_UiFmt.Tr(title));
		EFQ_Ui.Say(m_Root, "HdInfo", EFQ_Ui.Cut(EFTK_UiFmt.Tr(info), 16, 770, EFQ_F_BODY));
	}

	protected void DrawButtons(int go)
	{
		string word = EFQ_Ui.Fill("#STR_EFQ_all_go", go.ToString());
		if (m_Collect)
			word = EFQ_Ui.Fill("#STR_EFQ_col_go", go.ToString());
		int look = EFQ_GO;
		string close = "#STR_EFQ_close";
		if (m_Running)
		{
			word = EFTK_UiFmt.Tr("#STR_EFQ_all_s_work");
			close = "#STR_EFQ_all_stop";
		}
		if (m_Over)
			word = EFTK_UiFmt.Tr(close);
		else if (!CanStart())
			look = EFQ_GREY;
		EFQ_Ui.Say(m_Root, "BtnHandGoLabel", word);
		EFQ_Ui.Paint(m_BtnGo, look);
		if (m_BtnClose)
			m_BtnClose.Show(!m_Over);
		EFQ_Ui.Say(m_Root, "BtnHandCloseLabel", EFTK_UiFmt.Tr(close));
		EFQ_Ui.Paint(m_BtnClose, EFQ_REST);
		EFQ_Ui.Vis(m_Root, "HdTrack", m_Running);
		if (!m_Running || m_Total == 0)
			return;
		float part = CountPast();
		EFQ_Ui.Bar(m_Root, "HdFill", part / m_Total);
	}

	protected string Quests(int n)
	{
		if (n == 1)
			return EFTK_UiFmt.Tr("#STR_EFQ_n_quest");
		return EFQ_Ui.Fill("#STR_EFQ_n_quests", n.ToString());
	}

	protected string Rewards(int n)
	{
		if (n == 1)
			return EFTK_UiFmt.Tr("#STR_EFQ_n_reward");
		return EFQ_Ui.Fill("#STR_EFQ_n_rewards", n.ToString());
	}

	protected string Total(string money, int items, int finished)
	{
		string gives = EFTK_UiFmt.Tr("#STR_EFQ_n_item");
		if (items != 1)
			gives = EFQ_Ui.Fill("#STR_EFQ_n_items", items.ToString());
		if (money != "" && items == 0)
			gives = money;
		else if (money != "")
			gives = money + " + " + gives;
		if (finished == 0)
			return EFQ_Ui.Fill("#STR_EFQ_all_gives", gives);
		if (items == 0 && money == "")
			return EFQ_Ui.Fill("#STR_EFQ_all_ends", Quests(finished));
		return EFQ_Ui.Fill("#STR_EFQ_all_total", gives, Quests(finished));
	}

	protected string Outcome()
	{
		int done = CountOf(EFQ_T_DONE);
		int failed = CountOf(EFQ_T_FAIL);
		if (failed > 0)
			return EFQ_Ui.Fill("#STR_EFQ_all_over", done.ToString(), failed.ToString());
		if (m_Collect)
			return EFQ_Ui.Fill("#STR_EFQ_col_result", Quests(done));
		return EFQ_Ui.Fill("#STR_EFQ_all_result", Quests(done), CountPaid().ToString());
	}

	protected int CountOf(int state)
	{
		int n = 0;
		foreach (EFQ_Take t : m_Takes)
		{
			if (t.State == state)
				n++;
		}
		return n;
	}

	protected int CountPast()
	{
		return CountOf(EFQ_T_DONE) + CountOf(EFQ_T_FAIL);
	}

	protected int CountPaid()
	{
		int n = 0;
		foreach (EFQ_Take t : m_Takes)
		{
			if (t.State == EFQ_T_DONE && t.Finished)
				n++;
		}
		return n;
	}

	protected bool HasOwed()
	{
		foreach (EFQ_Take t : m_Takes)
		{
			if (t.State != EFQ_T_DONE || !t.Finished)
				continue;
			EFTK_ViewTask d = PaidPage(t);
			if (d && (d.Actions & EFTK_AB_CLAIM) != 0)
				return true;
		}
		return false;
	}

	protected bool CanStart()
	{
		if (m_Running || m_Over || Unread() > 0)
			return false;
		foreach (EFQ_Take t : m_Takes)
		{
			if (t.Goes())
				return true;
		}
		return false;
	}

	protected void AddPay(EFQ_Rewards sum, EFQ_Take t)
	{
		if (m_Over)
		{
			if (t.State != EFQ_T_DONE || !t.Finished)
				return;
			EFTK_ViewTask d = PaidPage(t);
			if (d)
			{
				array<ref EFTK_ViewReward> got = new array<ref EFTK_ViewReward>();
				EFQ_Rewards.Paid(d, got);
				foreach (EFTK_ViewReward paid : got)
					sum.Add(paid, t.Trader, true);
				return;
			}
		}
		else if (!t.Goes() || !t.Pays())
		{
			return;
		}
		foreach (EFTK_ViewReward r : t.Gets)
			sum.Add(r, t.Trader, false);
		for (int i = 0; i < t.Choices.Count(); i++)
		{
			int index = EFQ_Rewards.ChoiceIndex(t.Choices[i], i);
			if ((t.Mask & (1 << index)) != 0)
				sum.Add(t.Choices[i], t.Trader, false);
		}
	}

	protected int DrawTray()
	{
		if (!m_Tray || !m_PayHead)
			return 0;
		bool shown = m_Collect && !NoneHere();
		if (m_Over)
			shown = CountPaid() > 0;
		m_PayHead.Show(shown);
		m_Tray.Show(shown);
		m_TrayTall = 0;
		if (!shown)
		{
			m_PayHead.SetSize(1, 1);
			m_Tray.SetSize(1, 1);
			return 0;
		}
		EFQ_Rewards sum = new EFQ_Rewards();
		foreach (EFQ_Take t : m_Takes)
			AddPay(sum, t);
		int count = sum.Rows.Count();
		string label = "#STR_EFQ_get";
		string info = "";
		if (m_Over)
			label = "#STR_EFQ_got";
		else if (count == 0 && Unread() == 0)
			info = EFTK_UiFmt.Tr("#STR_EFQ_col_none");
		EFQ_Ui.Say(m_PayHead, "SecName", EFTK_UiFmt.Tr(label));
		EFQ_Ui.Say(m_PayHead, "SecInfo", info);
		m_PayHead.SetSize(1, EFQ_Ui.Px(EFQ_HW_TITLE));
		int most = count;
		if (count > EFQ_HW_TILES && !m_AllTiles)
			most = EFQ_HW_TILES - 1;
		int places = most;
		if (most < count)
			places = EFQ_HW_TILES;
		m_TrayTall = EFQ_HW_TITLE + EFQ_Take.Lines(places) * EFQ_HW_PAY;
		float tall = m_TrayTall - EFQ_HW_TITLE;
		m_Tray.SetSize(1, Math.Max(1, EFQ_Ui.Px(tall)));
		string sig = sum.Sign() + most.ToString() + m_Over.ToString();
		if (sig == m_TraySig)
			return count;
		m_TraySig = sig;
		foreach (Widget old : m_TrayTiles)
		{
			if (old)
				old.Unlink();
		}
		m_TrayTiles.Clear();
		m_BtnMore = null;
		for (int i = 0; i < most; i++)
		{
			EFTK_TileHandle h = EFQ_Ui.Reward(m_Tray, sum.Rows[i], "", false, m_Previews, true);
			if (h)
				PutTile(h.TileRoot, i, 0, 0, EFQ_HW_PAY, EFQ_HW_LIST, tall, m_TrayTiles);
		}
		Widget more = EFQ_Ui.More(m_Tray, count - most, EFQ_HW_PAY);
		if (more)
		{
			PutTile(more, most, 0, 0, EFQ_HW_PAY, EFQ_HW_LIST, tall, m_TrayTiles);
			m_BtnMore = more.FindAnyWidget("EfqMoreBtn");
		}
		return count;
	}

	protected void PutTile(Widget tile, int i, float left, float top, float high, float wide, float tall, array<Widget> tiles)
	{
		int line = i / 3;
		int column = i - line * 3;
		tile.SetPos((left + column * EFQ_TILE) / wide, (top + line * high) / tall);
		tiles.Insert(tile);
	}

	protected void DrawTake(EFQ_Take t)
	{
		if (!t.Root)
			return;
		string sub = "";
		string side = "";
		int sideInk = EFQ_TEXT2;
		int subInk = EFQ_DIM;
		bool list = t.DropTall() > 0;
		if (!t.Read)
		{
			sub = "#STR_EFQ_all_reading";
		}
		else if (t.Why != "")
		{
			sub = t.Why;
			side = "#STR_EFQ_all_open";
			sideInk = EFQ_GOLD;
		}
		else if (t.NeedsPick())
		{
			sub = "#STR_EFQ_all_choose";
			side = "#STR_EFTK_sim_pick";
			sideInk = EFQ_GOLD;
		}
		else if (t.Ready)
		{
			bool money;
			sub = "#STR_EFQ_all_done";
			side = PaySide(t, money);
			if (money)
				sideInk = EFQ_GOLD;
		}
		else
		{
			side = SideOf(t);
			if (t.Coins > 0)
				sideInk = EFQ_GOLD;
			sub = "#STR_EFQ_all_rest";
			if (t.Items == 0)
				sub = "#STR_EFQ_all_left";
			else if (t.Finishes && t.Picks > 0)
				sub = "#STR_EFQ_all_pickone";
			else if (t.Finishes)
				sub = "#STR_EFQ_all_fin";
		}
		if (m_Running || m_Over)
		{
			side = "";
			if (t.State == EFQ_T_WORK)
			{
				side = "#STR_EFQ_all_s_work";
				sideInk = EFQ_GOLD;
			}
			else if (t.State == EFQ_T_DONE)
			{
				side = "#STR_EFQ_g_done";
				sideInk = EFQ_OLIVE2;
				sub = "#STR_EFQ_all_s_in";
				if (t.Finished)
					side = "#STR_EFQ_col_done";
				if (t.Finished)
					sub = "#STR_EFQ_all_s_fin";
			}
			else if (t.State == EFQ_T_FAIL)
			{
				side = "#STR_EFQ_all_s_fail";
				sideInk = EFQ_RUST2;
				sub = t.Note;
				subInk = EFQ_RUST2;
			}
		}
		string words = EFTK_UiFmt.TraderName(t.Trader) + "  /  " + EFTK_UiFmt.Tr(sub);
		bool ticked = t.Ticked();
		if (m_Running || m_Over)
			list = false;
		string sig = words + "|" + side + "|" + ticked.ToString() + list.ToString() + t.State.ToString() + "." + t.Tall().ToString();
		if (sig != t.RowSig)
		{
			t.RowSig = sig;
			EFQ_Ui.Say(t.Root, "TkSub", EFQ_Ui.Cut(words, 14, 546, EFQ_F_HEAD));
			EFQ_Ui.Tint(t.Root, "TkSub", subInk);
			EFQ_Ui.Say(t.Root, "TkSide", EFTK_UiFmt.Tr(side));
			EFQ_Ui.Tint(t.Root, "TkSide", sideInk);
			DrawBox(t, ticked);
			string arrow = "chevron";
			if (t.Open)
				arrow = "caret";
			EFQ_Ui.Pic(t.Root, "TkArrow", arrow, EFQ_GOLD);
			EFQ_Ui.Vis(t.Root, "TkArrow", list);
			PlaceTake(t);
		}
		DrawTiles(t);
	}

	protected void DrawBox(EFQ_Take t, bool ticked)
	{
		int nameInk = EFQ_DIM;
		int state = 0;
		if (ticked)
		{
			nameInk = EFQ_TEXT;
			state = 1;
		}
		else if (t.NeedsPick())
		{
			nameInk = EFQ_TEXT;
		}
		else if (!t.CanTick())
		{
			state = 2;
		}
		EFQ_Ui.Vis(t.Root, "TkTick", ticked);
		if (!t.CanGo())
			EFQ_Ui.Pic(t.Root, "TkTick", "lock", EFQ_OFF);
		else if (ticked)
			EFQ_Ui.Pic(t.Root, "TkTick", "check", EFQ_GOLD);
		EFQ_Ui.Tint(t.Root, "TkName", nameInk);
		EFQ_Ui.Box(t.Root.FindAnyWidget("TkBox"), state);
	}

	protected void PlaceTake(EFQ_Take t)
	{
		float tall = Math.Round(EFQ_Ui.Px(t.Tall()));
		float row = Math.Round(EFQ_Ui.Px(EFQ_HW_ROW));
		float thin = EFQ_Ui.LinePx(1, EFQ_Ui.TextScale());
		t.Root.SetSize(1, tall);
		Widget core = t.Root.FindAnyWidget("TkCore");
		if (core)
			core.SetSize(1, row);
		Widget drop = t.Root.FindAnyWidget("TkDrop");
		if (drop)
		{
			drop.SetPos(1 - EFQ_HW_INNER / EFQ_HW_LIST, row);
			drop.SetSize(EFQ_HW_INNER / EFQ_HW_LIST, Math.Max(1, tall - row - thin));
			drop.Show(tall > row);
		}
		Widget line = t.Root.FindAnyWidget("TkLine");
		if (line)
			line.SetPos(0, tall - thin);
	}

	protected string TileSign(EFQ_Take t)
	{
		if (!t.Open)
			return "";
		string sig = "";
		foreach (EFQ_Give g : t.Gives)
			sig += g.ClassName + "." + g.Amount.ToString() + g.UpTo.ToString() + ";";
		foreach (EFTK_ViewReward r : t.Gets)
			sig += r.RewardKind + r.ClassName + r.Unlock + r.Trader + "." + r.Amount.ToString() + ";";
		return sig + t.Choices.Count().ToString();
	}

	protected void DrawTiles(EFQ_Take t)
	{
		string sig = TileSign(t);
		if (sig != t.TileSig)
		{
			t.TileSig = sig;
			foreach (Widget old : t.Tiles)
			{
				if (old)
					old.Unlink();
			}
			t.Tiles.Clear();
			t.PickTiles.Clear();
			Widget drop = t.Root.FindAnyWidget("TkDrop");
			if (t.Open && drop)
				FillDrop(t, drop);
		}
		foreach (EFTK_TileHandle h : t.PickTiles)
		{
			if (h.SelPanel)
				h.SelPanel.Show((t.Mask & (1 << h.ChoiceIndex)) != 0);
		}
	}

	protected void FillDrop(EFQ_Take t, Widget drop)
	{
		float tall = t.DropTall();
		float top = 2;
		for (int i = 0; i < t.Gives.Count(); i++)
		{
			Widget item = AddItemTile(drop, t.Gives[i]);
			if (item)
				PutTile(item, i, 14, top, EFQ_HW_ITEM, EFQ_HW_INNER, tall, t.Tiles);
		}
		top = top + EFQ_Take.Lines(t.Gives.Count()) * EFQ_HW_ITEM;
		if (t.Gives.Count() > 0 && t.Gets.Count() > 0)
			top = AddDropName(t, drop, "#STR_EFQ_get", top, tall);
		for (int k = 0; k < t.Gets.Count(); k++)
		{
			EFTK_TileHandle pay = EFQ_Ui.Reward(drop, t.Gets[k], t.Trader, false, m_Previews, true);
			if (pay)
				PutTile(pay.TileRoot, k, 14, top, EFQ_HW_PAY, EFQ_HW_INNER, tall, t.Tiles);
		}
		if (t.Choices.Count() == 0)
			return;
		top = top + EFQ_Take.Lines(t.Gets.Count()) * EFQ_HW_PAY;
		top = AddDropName(t, drop, "#STR_EFTK_sim_pick", top, tall);
		for (int c = 0; c < t.Choices.Count(); c++)
		{
			EFTK_TileHandle pick = EFQ_Ui.Reward(drop, t.Choices[c], t.Trader, false, m_Previews, true);
			if (!pick)
				continue;
			pick.ChoiceIndex = EFQ_Rewards.ChoiceIndex(t.Choices[c], c);
			t.PickTiles.Insert(pick);
			PutTile(pick.TileRoot, c, 14, top, EFQ_HW_PAY, EFQ_HW_INNER, tall, t.Tiles);
		}
	}

	protected Widget AddItemTile(Widget drop, EFQ_Give g)
	{
		Widget tile = EFQ_Ui.Make("item", drop);
		if (!tile)
			return null;
		tile.SetSize(EFQ_Ui.Px(EFQ_TILE), EFQ_Ui.Px(EFQ_HW_ITEM));
		EFQ_Ui.ItemOrIcon(tile, "ItPic", "ItIcon", g.ClassName, m_Previews, true);
		EFQ_Ui.Say(tile, "ItName", EFQ_Ui.CutLines(EFQ_Ui.NameOf(g.ClassName), 14, 152, EFQ_F_BODY, 2));
		string count = "x" + EFQ_Ui.Num(g.Amount);
		if (g.UpTo)
			count = EFQ_Ui.Fill("#STR_EFQ_all_upto", EFQ_Ui.Num(g.Amount));
		EFQ_Ui.Say(tile, "ItCount", count);
		EFQ_Ui.Tint(tile, "ItCount", EFQ_GOLD);
		return tile;
	}

	protected float AddDropName(EFQ_Take t, Widget drop, string label, float top, float tall)
	{
		Widget head = EFQ_Ui.Make("group", drop);
		if (head)
		{
			EFQ_Ui.Heading(head, EFTK_UiFmt.Upper(EFTK_UiFmt.Tr(label)), "", EFQ_GOLD, 700);
			head.SetPos(14.0 / EFQ_HW_INNER, EFQ_Ui.Px(top));
			head.SetSize(700.0 / EFQ_HW_INNER, EFQ_Ui.Px(EFQ_HEAD_HIGH));
			t.Tiles.Insert(head);
		}
		return top + EFQ_HW_NAME;
	}

	protected void Place()
	{
		float rows = m_TrayTall;
		if (m_ReadyHead)
			rows = rows + EFQ_HW_TITLE;
		if (m_GiveHead)
			rows = rows + EFQ_HW_TITLE;
		foreach (EFQ_Take t : m_Takes)
			rows = rows + t.Tall();
		float mid = Math.Min(rows, EFQ_HW_MOST);
		float all = EFQ_HW_HEAD + mid + EFQ_HW_FOOT;
		if (m_Top < 0 || m_Settles)
			m_Top = (1080 - all) / 2;
		if (m_Top + all > 1020)
			m_Top = 1020 - all;
		if (Unread() == 0)
			m_Settles = false;
		float k = EFQ_Ui.TextScale();
		float y1 = Math.Round(m_Top * k) / k;
		float y2 = Math.Round((m_Top + EFQ_HW_HEAD) * k) / k;
		float y3 = Math.Round((m_Top + EFQ_HW_HEAD + mid) * k) / k;
		float y4 = Math.Round((m_Top + all) * k) / k;
		PutPart("HdTop", y1, y2);
		PutPart("HdMid", y2, y3);
		PutPart("HdLow", y3, y4);
		PutPart("HandBack", y1, y4);
		if (m_Wrap)
			m_Wrap.Update();
	}

	protected void PutPart(string name, float from, float to)
	{
		Widget w = m_Root.FindAnyWidget(name);
		if (!w)
			return;
		w.SetPos(EFQ_HW_X / 1920, from / 1080);
		w.SetSize(EFQ_HW_WIDE / 1920, (to - from) / 1080);
	}

	void OnClick(Widget w)
	{
		if (!m_Root || !w)
			return;
		if (w == m_BtnClose || (m_Over && w == m_BtnGo))
		{
			EFTK_Sound.Click();
			Leave();
			return;
		}
		if (w == m_BtnMore)
		{
			EFTK_Sound.Click();
			m_AllTiles = true;
			DrawAll();
			return;
		}
		if (m_Running)
			return;
		if (w.GetName() == "HandDim")
		{
			EFTK_Sound.Click();
			Shut();
			return;
		}
		if (m_Over)
			return;
		m_Settles = false;
		if (w == m_BtnGo)
		{
			Begin();
			return;
		}
		if (w == m_BtnAll)
		{
			TickAll();
			return;
		}
		foreach (EFQ_Take t : m_Takes)
		{
			if (t.Root && ClickTake(t, w))
				return;
		}
	}

	protected bool ClickTake(EFQ_Take t, Widget w)
	{
		foreach (EFTK_TileHandle h : t.PickTiles)
		{
			if (w != h.TileRoot)
				continue;
			PickReward(t, h.ChoiceIndex);
			return true;
		}
		if (w == t.Root.FindAnyWidget("TkBox"))
		{
			if (t.NeedsPick())
				OpenDrop(t, true);
			else
				Tick(t);
			return true;
		}
		if (w != t.Root.FindAnyWidget("TkRow"))
			return false;
		if (t.Read && !t.CanGo())
		{
			int id = t.TaskId;
			Shut();
			m_Owner.WantOpen(id);
			EFTK_Sound.Click();
		}
		else if (t.DropTall() > 0)
		{
			OpenDrop(t, !t.Open);
		}
		else
		{
			Tick(t);
		}
		return true;
	}

	protected void OpenDrop(EFQ_Take t, bool open)
	{
		t.Open = open;
		DrawAll();
		EFTK_Sound.Click();
	}

	protected void PickReward(EFQ_Take t, int index)
	{
		int bit = 1 << index;
		if (t.Picks <= 1)
		{
			if (t.Mask == bit)
				t.Mask = 0;
			else
				t.Mask = bit;
		}
		else if ((t.Mask & bit) != 0)
		{
			t.Mask = t.Mask & ~bit;
		}
		else if (t.CountPicked() < t.Picks)
		{
			t.Mask = t.Mask | bit;
		}
		if (t.Mask != 0)
			t.On = true;
		DrawAll();
		EFTK_Sound.Click();
	}

	protected void Tick(EFQ_Take t)
	{
		if (!t.CanTick())
			return;
		t.On = !t.On;
		Plan();
		DrawAll();
		EFTK_Sound.Click();
	}

	protected void TickAll()
	{
		bool on = false;
		foreach (EFQ_Take t : m_Takes)
		{
			if (t.CanTick() && !t.On)
				on = true;
		}
		foreach (EFQ_Take each : m_Takes)
			each.On = on;
		Plan();
		DrawAll();
		EFTK_Sound.Click();
	}

	void Leave()
	{
		if (!m_Running)
		{
			Shut();
			return;
		}
		m_Stop = true;
		int keep = m_At;
		if (m_Serial > 0)
			keep = m_At + 1;
		if (m_Serial > 0 && m_At == m_WholeAt)
			keep = m_Queue.Count();
		while (m_Queue.Count() > keep)
		{
			int last = m_Queue.Count() - 1;
			EFQ_Take t = m_Takes[m_Queue[last]];
			t.State = EFQ_T_WAIT;
			if (t.Handed)
				t.State = EFQ_T_DONE;
			m_Queue.RemoveOrdered(last);
		}
		if (m_Serial == 0)
			Finish();
	}

	protected void FillQueue()
	{
		m_Queue.Clear();
		TIntArray rest = new TIntArray();
		bool whole = !m_Collect && !m_Loose;
		for (int i = 0; i < m_Takes.Count(); i++)
		{
			EFQ_Take t = m_Takes[i];
			t.State = EFQ_T_WAIT;
			t.Handed = false;
			t.Finished = false;
			bool picked = t.Ready && t.Picks > 0;
			if (!t.Goes())
			{
				if (!t.LeftOut() && !t.Elsewhere && !picked)
					whole = false;
				continue;
			}
			if (t.Shuts)
				whole = false;
			if (t.Shares || picked)
				m_Queue.Insert(i);
			else
				rest.Insert(i);
		}
		m_WholeAt = -1;
		if (whole && rest.Count() > 1)
			m_WholeAt = m_Queue.Count();
		foreach (int at : rest)
			m_Queue.Insert(at);
	}

	protected void Begin()
	{
		if (!CanStart())
			return;
		foreach (EFQ_Take t : m_Takes)
			t.Open = false;
		FillQueue();
		m_Total = m_Queue.Count();
		m_Running = true;
		m_Stop = false;
		m_At = 0;
		m_Serial = 0;
		m_Tries = 0;
		m_Repeats = 0;
		m_Lost = false;
		m_NextAt = 0;
		m_Pause = EFQ_HA_PAUSE;
		m_Words = "";
		EFTK_Sound.Click();
		DrawAll();
	}

	protected string RowSign(int taskId)
	{
		EFTK_ViewRow row = m_Owner.RowOf(taskId);
		if (!row)
			return "";
		int hand = row.RowBits & EFTK_RB_HANDNOW;
		return row.Status.ToString() + "." + row.Done.ToString() + "." + row.Pct.ToString() + "." + hand.ToString();
	}

	protected void Work(float now)
	{
		if (m_Serial > 0)
		{
			if (now - m_SentAt < EFQ_HA_LOST)
				return;
			if (m_Lost)
			{
				m_Serial = 0;
				RefuseRest(EFTK_UiFmt.Tr("#STR_EFQ_all_silent"));
				Finish();
				return;
			}
			m_Lost = true;
			Ask(EFTK_ACT_LIST, 0, 0, now);
			return;
		}
		if (now < m_NextAt || m_Owner.IsWaiting())
			return;
		if (m_At >= m_Queue.Count())
		{
			Finish();
			return;
		}
		int last = m_At;
		if (m_At == m_WholeAt)
			last = m_Queue.Count() - 1;
		for (int i = m_At; i <= last; i++)
		{
			EFQ_Take each = m_Takes[m_Queue[i]];
			each.State = EFQ_T_WORK;
			each.Before = RowSign(each.TaskId);
		}
		EFQ_Take t = m_Takes[m_Queue[m_At]];
		if (m_At == m_WholeAt)
			Ask(EFTK_ACT_HANDALL, 0, 0, now);
		else if (t.Ready)
			Ask(EFTK_ACT_COMPLETE, t.TaskId, t.PickArg(), now);
		else
			Ask(EFTK_ACT_HANDIN, t.TaskId, -1, now);
		DrawAll();
	}

	protected void Ask(int action, int taskId, int arg, float now)
	{
		m_Serial = m_Owner.Ask(action, taskId, arg);
		m_SentAt = now;
		if (m_Serial > 0)
			return;
		RefuseRest(EFTK_UiFmt.Tr("#STR_EFQ_all_silent"));
		Finish();
	}

	protected void RefuseRest(string why)
	{
		for (int i = m_At; i < m_Queue.Count(); i++)
		{
			EFQ_Take t = m_Takes[m_Queue[i]];
			if (t.State == EFQ_T_DONE)
				continue;
			t.State = EFQ_T_FAIL;
			t.Note = why;
		}
	}

	protected bool IsUntouched()
	{
		int last = m_At;
		if (m_At == m_WholeAt)
			last = m_Queue.Count() - 1;
		for (int i = m_At; i <= last; i++)
		{
			EFQ_Take t = m_Takes[m_Queue[i]];
			if (RowSign(t.TaskId) != t.Before)
				return false;
		}
		return true;
	}

	void OnList(EFTK_ViewList list)
	{
		if (!m_Root)
			return;
		if (!m_Running)
		{
			Touch();
			return;
		}
		if (m_Serial == 0 || list.Serial < m_Serial)
			return;
		bool answer = list.Serial == m_Serial && !m_Lost;
		m_Heard = list.Serial;
		m_Serial = 0;
		m_Lost = false;
		string words = "";
		string key = EFQ_Ui.Low(list.MessageKey);
		if (key != "")
			words = EFTK_UiFmt.Message(EFTK_UiFmt.MessageKey(list.MessageKey), list.MessageArgs);
		else
			words = list.Message;
		float now = EFTK_ClientStore.Now();
		if (answer && (list.Tone == 3 || key.IndexOf("busy") >= 0))
		{
			m_Tries++;
			m_Pause = EFQ_HA_SLOW;
			m_NextAt = now + EFQ_HA_BUSY;
			if (m_Stop)
			{
				Leave();
				return;
			}
			if (m_Tries < 8)
				return;
			RefuseRest(words);
			Finish();
			return;
		}
		if (!answer && m_Repeats == 0 && !m_Stop && IsUntouched())
		{
			m_Repeats = 1;
			m_Pause = EFQ_HA_SLOW;
			m_NextAt = now + EFQ_HA_BUSY;
			return;
		}
		m_Tries = 0;
		m_Repeats = 0;
		m_NextAt = now + m_Pause;
		bool refused = answer && list.Tone >= 2;
		if (m_At == m_WholeAt)
			JudgeWhole(refused, answer, words);
		else
			JudgeOne(refused, answer, words);
		if (m_At >= m_Queue.Count())
			Finish();
		else
			DrawAll();
	}

	protected bool IsUnpaid(EFQ_Take t)
	{
		if (t.State != EFQ_T_DONE || t.Ready || t.Picks > 0 || t.Shuts)
			return false;
		EFTK_ViewRow row = m_Owner.RowOf(t.TaskId);
		return row && row.Status == EFTK_READY;
	}

	protected void PayNext(EFQ_Take t)
	{
		t.Handed = true;
		t.Ready = true;
		t.State = EFQ_T_WORK;
	}

	protected void JudgeOne(bool refused, bool answer, string words)
	{
		EFQ_Take t = m_Takes[m_Queue[m_At]];
		Judge(t, refused, answer, words, !answer);
		if (IsUnpaid(t))
		{
			PayNext(t);
			return;
		}
		m_At++;
		if (t.State == EFQ_T_FAIL)
			m_WholeAt = -1;
	}

	protected void JudgeWhole(bool refused, bool answer, string words)
	{
		m_Words = words;
		TIntArray unpaid = new TIntArray();
		while (m_At < m_Queue.Count())
		{
			int at = m_Queue[m_At];
			EFQ_Take t = m_Takes[at];
			Judge(t, refused, answer, words, true);
			if (IsUnpaid(t))
				unpaid.Insert(at);
			m_At++;
		}
		m_WholeAt = -1;
		if (m_Stop)
			return;
		foreach (int left : unpaid)
		{
			PayNext(m_Takes[left]);
			m_Queue.Insert(left);
		}
	}

	protected void Judge(EFQ_Take t, bool refused, bool answer, string words, bool byRow)
	{
		EFTK_ViewRow row = m_Owner.RowOf(t.TaskId);
		bool ok = !refused;
		if (t.Ready)
			ok = !row || row.Status != EFTK_READY;
		else if (byRow)
			ok = RowSign(t.TaskId) != t.Before;
		bool over = !row || (row.Status != EFTK_ACTIVE && row.Status != EFTK_READY);
		t.Finished = over;
		t.Serial = m_Heard;
		if (ok)
		{
			t.State = EFQ_T_DONE;
			return;
		}
		t.State = EFQ_T_FAIL;
		t.Note = words;
		if (!answer)
			t.Note = EFTK_UiFmt.Tr("#STR_EFQ_all_silent");
		else if (words == "" || !refused)
			t.Note = EFTK_UiFmt.Tr("#STR_EFQ_all_refused");
	}

	protected void Finish()
	{
		m_Running = false;
		m_Serial = 0;
		m_WholeAt = -1;
		int done = CountOf(EFQ_T_DONE);
		int paid = CountPaid();
		bool failed = CountOf(EFQ_T_FAIL) > 0;
		string text = "";
		if (failed || paid > 0)
		{
			m_Over = true;
			m_Again = false;
			m_AllTiles = false;
			CloseDrops();
			DrawAll();
			ToTop();
			m_Owner.QueuePages();
		}
		else
		{
			if (done > 0)
				text = m_Words;
			if (done > 0 && text == "")
				text = Outcome();
			Shut();
		}
		m_Owner.AfterHandAll(text, paid > 0);
	}

	protected void CloseDrops()
	{
		foreach (EFQ_Take t : m_Takes)
			t.Open = false;
	}

	protected void ToTop()
	{
		ScrollWidget area = ScrollWidget.Cast(m_Scroll);
		if (area)
			area.VScrollToPos(0);
	}
}
