class EFQ_Bag
{
	ref TStringArray Classes;
	ref TIntArray Amounts;
	protected ref TIntArray m_States;
	protected ref map<string, string> m_Signs;
	protected string m_Sig = "-";
	protected ref map<string, ref TStringArray> m_Kinds;

	void EFQ_Bag()
	{
		Classes = new TStringArray();
		Amounts = new TIntArray();
		m_States = new TIntArray();
		m_Signs = new map<string, string>();
		m_Kinds = new map<string, ref TStringArray>();
	}

	bool Look()
	{
		Classes.Clear();
		Amounts.Clear();
		m_States.Clear();
		Man player = GetGame().GetPlayer();
		if (player && player.GetInventory())
		{
			map<string, int> places = new map<string, int>();
			array<EntityAI> all = new array<EntityAI>();
			player.GetInventory().EnumerateInventory(InventoryTraversalType.PREORDER, all);
			foreach (EntityAI thing : all)
			{
				if (!thing || thing == player)
					continue;
				string cls = thing.GetType();
				int at = -1;
				if (!places.Find(cls, at))
				{
					at = Classes.Insert(cls);
					Amounts.Insert(0);
					m_States.Insert(0);
					places.Set(cls, at);
				}
				Amounts[at] = Amounts[at] + AmountOf(thing);
				m_States[at] = m_States[at] + StateOf(thing);
			}
		}
		string sig = "";
		for (int i = 0; i < Classes.Count(); i++)
			sig += Classes[i] + "." + Amounts[i].ToString() + "." + m_States[i].ToString() + ";";
		if (sig == m_Sig)
			return false;
		m_Sig = sig;
		m_Signs.Clear();
		return true;
	}

	protected int StateOf(EntityAI thing)
	{
		int state = thing.GetHealthLevel();
		if (thing.GetInventory())
			state = state + 100 * thing.GetInventory().AttachmentCount();
		return state;
	}

	string SignOf(string wanted)
	{
		string low = EFQ_Ui.Low(wanted);
		string sign;
		if (m_Signs.Find(low, sign))
			return sign;
		int amount = 0;
		int state = 0;
		for (int i = 0; i < Classes.Count(); i++)
		{
			TStringArray kinds = KindsOf(Classes[i]);
			if (kinds.Find(low) < 0)
				continue;
			amount = amount + Amounts[i];
			state = state + m_States[i];
		}
		sign = amount.ToString() + "." + state.ToString() + ";";
		m_Signs.Set(low, sign);
		return sign;
	}

	protected int AmountOf(EntityAI thing)
	{
		if (thing.IsAmmoPile())
		{
			Magazine rounds = Magazine.Cast(thing);
			if (rounds)
				return rounds.GetAmmoCount();
			return 1;
		}
		if (!thing.IsSplitable() || !thing.HasQuantity() || thing.GetQuantityMax() < 2)
			return 1;
		if (Edible_Base.Cast(thing) || thing.IsKindOf("EFD_HideoutFuel"))
			return 1;
		int n = Math.Round(thing.GetQuantity());
		if (n < 1)
			n = 1;
		return n;
	}

	TStringArray KindsOf(string className)
	{
		TStringArray kinds;
		if (m_Kinds.Find(className, kinds))
			return kinds;
		kinds = new TStringArray();
		m_Kinds.Set(className, kinds);
		TStringArray path = new TStringArray();
		GetGame().ConfigGetFullPath("CfgVehicles " + className, path);
		if (path.Count() == 0)
			GetGame().ConfigGetFullPath("CfgMagazines " + className, path);
		if (path.Count() == 0)
			GetGame().ConfigGetFullPath("CfgWeapons " + className, path);
		kinds.Insert(EFQ_Ui.Low(className));
		foreach (string each : path)
		{
			string low = EFQ_Ui.Low(each);
			if (kinds.Find(low) < 0)
				kinds.Insert(low);
		}
		return kinds;
	}

	string Shown(string wanted)
	{
		string low = EFQ_Ui.Low(wanted);
		string found = "";
		foreach (string cls : Classes)
		{
			TStringArray kinds = KindsOf(cls);
			int at = kinds.Find(low);
			if (at == 0)
				return cls;
			if (at > 0 && found == "")
				found = cls;
		}
		if (found != "")
			return found;
		return wanted;
	}
}

class EFQ_Want
{
	int TaskId;
	string ClassName;
	string Kind;
	int Need;
	int Pool = -1;
	bool Unsure;
	bool Blocked;
	bool FromPage;
	int Own;
	int Owned = -1;
	int Kinds;

	int Carried()
	{
		if (Owned >= 0)
			return Owned;
		return Own;
	}
}

class EFQ_Carried
{
	int TaskId;
	string ClassName;
	string Title;
	string Kind;
	int Have;
	int Need;
	bool Enough;
	bool Blocked;
	bool Refused;
	EFQ_Want Want;
	Widget Root;

	string Sign()
	{
		return TaskId.ToString() + "." + ClassName + "." + Kind + "." + Have.ToString() + "." + Need.ToString() + "." + Enough.ToString() + Blocked.ToString() + Refused.ToString() + Title + ";";
	}
}

class EFQ_Items
{
	protected static ref EFQ_Bag s_Bag;
	EFQ_Bag Bag;
	protected EFQ_Panel m_Owner;
	protected Widget m_Panel;
	protected Widget m_Wrap;
	protected EFTK_PreviewCache m_Previews;
	protected ref array<ref EFQ_Want> m_Wants;
	protected ref map<string, ref TIntArray> m_ByClass;
	protected ref array<ref EFQ_Carried> m_Rows;
	protected string m_Sig = "-";
	protected float m_Acc = 1;
	protected bool m_Again = true;
	protected int m_SeenTrack = -1;

	void EFQ_Items(EFQ_Panel owner = null, Widget panel = null, EFTK_PreviewCache previews = null)
	{
		m_Owner = owner;
		m_Panel = panel;
		m_Previews = previews;
		if (!s_Bag)
			s_Bag = new EFQ_Bag();
		Bag = s_Bag;
		m_Wants = new array<ref EFQ_Want>();
		m_ByClass = new map<string, ref TIntArray>();
		m_Rows = new array<ref EFQ_Carried>();
		if (panel)
			m_Wrap = panel.FindAnyWidget("CarriedWrap");
	}

	void LetGo()
	{
		m_Rows.Clear();
		m_Panel = null;
		m_Wrap = null;
	}

	void Touch()
	{
		m_Again = true;
	}

	bool IsKnown()
	{
		return m_Rows.Count() > 0 || m_Owner.CurrentList() != null;
	}

	void Update(float timeslice)
	{
		m_Acc += timeslice;
		if (!m_Wrap || m_Acc < 0.25)
			return;
		if (m_Acc < 1.0 && !m_Again && m_SeenTrack == EFTK_ClientStore.s_TrackRev)
			return;
		m_Acc = 0;
		bool other = m_Again || m_SeenTrack != EFTK_ClientStore.s_TrackRev;
		m_Again = false;
		m_SeenTrack = EFTK_ClientStore.s_TrackRev;
		if (Bag.Look())
			other = true;
		if (!other)
			return;
		Collect();
		if (m_Owner)
			m_Owner.QueuePages();
	}

	protected EFQ_Want FindWant(int taskId, string low)
	{
		TIntArray here;
		if (!m_ByClass.Find(low, here))
			return null;
		foreach (int at : here)
		{
			if (m_Wants[at].TaskId == taskId)
				return m_Wants[at];
		}
		return null;
	}

	protected EFQ_Want AddWant(int taskId, string className, string kind, int need, int pool)
	{
		string low = EFQ_Ui.Low(className);
		EFQ_Want w = FindWant(taskId, low);
		if (w)
		{
			w.Need = w.Need + need;
			return w;
		}
		w = new EFQ_Want();
		w.TaskId = taskId;
		w.ClassName = low;
		w.Kind = kind;
		w.Need = need;
		w.Pool = pool;
		int at = m_Wants.Insert(w);
		TIntArray here;
		if (!m_ByClass.Find(low, here))
		{
			here = new TIntArray();
			m_ByClass.Set(low, here);
		}
		here.Insert(at);
		return w;
	}

	protected bool IsOpenQuest(int taskId)
	{
		EFTK_ViewRow row = m_Owner.RowOf(taskId);
		return !row || row.Status == EFTK_ACTIVE;
	}

	protected void ReadTracker()
	{
		EFTK_ViewTrack track = EFTK_ClientStore.Track();
		if (!track)
			return;
		if (track.Needs)
		{
			foreach (EFTK_ViewNeed n : track.Needs)
			{
				if (n && n.Need > 0 && n.ClassName != "" && IsOpenQuest(n.TaskId))
					AddWant(n.TaskId, n.ClassName, n.Kind, n.Need, -1);
			}
		}
		if (!track.Spots)
			return;
		TStringArray seen = new TStringArray();
		foreach (EFTK_ViewSpot spot : track.Spots)
		{
			if (!spot || spot.Kind != EFTK_OBJ_PLACE || spot.FromTaskItems || !IsOpenQuest(spot.TaskId))
				continue;
			string key = spot.TaskId.ToString() + "." + spot.Index.ToString();
			if (!spot.ClassNames || seen.Find(key) >= 0)
				continue;
			seen.Insert(key);
			int pool = -1;
			if (spot.ClassNames.Count() > 1)
				pool = spot.Index;
			int missing = LeftToPlace(track, spot);
			foreach (string cls : spot.ClassNames)
			{
				if (cls != "")
					AddWant(spot.TaskId, cls, spot.Kind, missing, pool);
			}
		}
	}

	protected int LeftToPlace(EFTK_ViewTrack track, EFTK_ViewSpot spot)
	{
		int left = LeftIn(track.Rows, spot);
		if (left <= 0)
			left = LeftIn(track.MapRows, spot);
		if (left <= 0)
			left = 1;
		return left;
	}

	protected int LeftIn(array<ref EFTK_ViewTrackRow> rows, EFTK_ViewSpot spot)
	{
		if (!rows)
			return 0;
		foreach (EFTK_ViewTrackRow r : rows)
		{
			if (!r || r.TaskId != spot.TaskId || !r.Objs)
				continue;
			foreach (EFTK_ViewTrackObj o : r.Objs)
			{
				if (o && o.Index == spot.Index)
					return o.Need - o.Have;
			}
		}
		return 0;
	}

	protected void ReadPages(notnull array<EFTK_ViewTask> pages)
	{
		foreach (EFTK_ViewTask d : pages)
		{
			EFTK_ViewRow row = m_Owner.RowOf(d.Id);
			bool fresh = row && m_Owner.IsPageKnown(row);
			foreach (EFTK_ViewObjective o : d.Objectives)
			{
				if (!o || o.Done || o.Failed || o.Hidden)
					continue;
				int pool = -1;
				if (EFTK_Draw.IsPool(o))
					pool = o.Index;
				foreach (EFTK_ViewLine line : o.Lines)
				{
					if (!line || line.Have >= line.Need || line.ClassName == "")
						continue;
					int missing = line.Need - line.Have;
					if (pool >= 0)
						missing = o.Need - o.Have;
					EFQ_Want w = FindWant(d.Id, EFQ_Ui.Low(line.ClassName));
					if (!w)
					{
						w = AddWant(d.Id, line.ClassName, o.Kind, missing, pool);
						w.FromPage = true;
					}
					else if (w.FromPage && pool < 0)
					{
						w.Need = w.Need + missing;
					}
					if (!fresh)
						continue;
					if (pool >= 0)
					{
						w.Pool = pool;
						w.Need = missing;
					}
					w.Owned = line.Owned;
					w.Blocked = line.Blocked;
					bool unsure = o.Kind == EFTK_OBJ_BUILD && !o.CanHandIn;
					w.Unsure = unsure;
				}
			}
		}
	}

	protected bool HasRow(array<ref EFQ_Carried> rows, int taskId, string className)
	{
		foreach (EFQ_Carried c : rows)
		{
			if (c.TaskId == taskId && c.ClassName == className)
				return true;
		}
		return false;
	}

	protected EFQ_Carried NewRow(int taskId, string className, string kind, int have, int need)
	{
		EFQ_Carried c = new EFQ_Carried();
		c.TaskId = taskId;
		c.ClassName = className;
		c.Kind = kind;
		c.Have = have;
		c.Need = need;
		c.Title = EFTK_UiFmt.Tr(TitleOf(taskId));
		return c;
	}

	protected string TitleOf(int taskId)
	{
		EFTK_ViewRow row = m_Owner.RowOf(taskId);
		if (row)
			return row.Title;
		EFTK_ViewTrack track = EFTK_ClientStore.Track();
		if (!track)
			return "";
		string title = TitleIn(track.Rows, taskId);
		if (title == "")
			title = TitleIn(track.MapRows, taskId);
		if (title != "" || !track.Needs)
			return title;
		foreach (EFTK_ViewNeed n : track.Needs)
		{
			if (n && n.TaskId == taskId)
				return n.Title;
		}
		return title;
	}

	protected string TitleIn(array<ref EFTK_ViewTrackRow> rows, int taskId)
	{
		if (!rows)
			return "";
		foreach (EFTK_ViewTrackRow r : rows)
		{
			if (r && r.TaskId == taskId)
				return r.Title;
		}
		return "";
	}

	protected int InPool(EFQ_Want w)
	{
		if (w.Pool < 0)
			return w.Carried();
		int sum = 0;
		foreach (EFQ_Want other : m_Wants)
		{
			if (other.TaskId == w.TaskId && other.Pool == w.Pool)
				sum = sum + other.Carried();
		}
		return sum;
	}

	protected void Collect()
	{
		m_Wants.Clear();
		m_ByClass.Clear();
		array<EFTK_ViewTask> pages = new array<EFTK_ViewTask>();
		m_Owner.OpenPages(pages);
		ReadTracker();
		ReadPages(pages);

		array<ref EFQ_Carried> rows = new array<ref EFQ_Carried>();
		for (int i = 0; i < Bag.Classes.Count(); i++)
		{
			string cls = Bag.Classes[i];
			TStringArray kinds = Bag.KindsOf(cls);
			foreach (string kind : kinds)
			{
				TIntArray here;
				if (!m_ByClass.Find(kind, here))
					continue;
				foreach (int at : here)
				{
					EFQ_Want w = m_Wants[at];
					if (HasRow(rows, w.TaskId, cls))
						continue;
					w.Own = w.Own + Bag.Amounts[i];
					w.Kinds = w.Kinds + 1;
					EFQ_Carried c = NewRow(w.TaskId, cls, w.Kind, Bag.Amounts[i], w.Need);
					c.Want = w;
					rows.Insert(c);
				}
			}
		}
		foreach (EFQ_Carried mine : rows)
		{
			EFQ_Want want = mine.Want;
			if (want.Kinds == 1)
				mine.Have = want.Carried();
			mine.Blocked = want.Blocked;
			mine.Refused = want.Owned == 0;
			bool enough = !want.Unsure && !want.Blocked && InPool(want) >= want.Need;
			mine.Enough = enough;
			mine.Want = null;
		}
		foreach (EFTK_ViewTask d : pages)
		{
			foreach (EFTK_ViewLine q : d.QuestItems)
			{
				if (!q || q.Owned <= 0 || HasRow(rows, d.Id, q.ClassName))
					continue;
				EFQ_Carried given = NewRow(d.Id, q.ClassName, EFTK_OBJ_QUESTITEM, q.Owned, q.Need);
				given.Enough = q.Owned >= q.Need;
				rows.Insert(given);
			}
		}
		Sort(rows);
		Draw(rows);
	}

	protected int Compare(EFQ_Carried a, EFQ_Carried b)
	{
		int res = EFQ_Ui.CompareText(a.Title, b.Title);
		if (res != 0)
			return res;
		res = a.TaskId - b.TaskId;
		if (res != 0)
			return res;
		if (a.Enough != b.Enough)
		{
			if (a.Enough)
				return -1;
			return 1;
		}
		return EFQ_Ui.CompareText(EFQ_Ui.NameOf(a.ClassName), EFQ_Ui.NameOf(b.ClassName));
	}

	protected void Sort(array<ref EFQ_Carried> rows)
	{
		array<ref EFQ_Carried> sorted = new array<ref EFQ_Carried>();
		foreach (EFQ_Carried c : rows)
		{
			int at = sorted.Count();
			while (at > 0 && Compare(c, sorted[at - 1]) < 0)
				at--;
			sorted.InsertAt(c, at);
		}
		rows.Clear();
		foreach (EFQ_Carried s : sorted)
			rows.Insert(s);
	}

	protected void Draw(array<ref EFQ_Carried> rows)
	{
		if (!m_Panel || !m_Wrap)
			return;
		EFQ_Ui.Vis(m_Panel, "CaEmpty", rows.Count() == 0 && m_Owner.CurrentList() != null);
		string sig = "";
		foreach (EFQ_Carried c : rows)
			sig += c.Sign();
		if (sig == m_Sig)
			return;
		m_Sig = sig;
		foreach (EFQ_Carried old : m_Rows)
		{
			if (old.Root)
				old.Root.Unlink();
		}
		m_Rows = rows;
		TStringArray kinds = new TStringArray();
		bool given = false;
		foreach (EFQ_Carried r : m_Rows)
		{
			DrawRow(r);
			if (kinds.Find(r.ClassName) < 0)
				kinds.Insert(r.ClassName);
			if (r.Kind == EFTK_OBJ_QUESTITEM)
				given = true;
		}
		EFQ_Ui.Vis(m_Panel, "CaHeadWarn", given);
		string count = "";
		if (kinds.Count() > 0)
			count = kinds.Count().ToString();
		EFQ_Ui.Say(m_Panel, "CaCount", count);
		m_Wrap.Update();
		Mark(m_Owner.Selected());
	}

	protected void DrawRow(EFQ_Carried r)
	{
		Widget root = EFQ_Ui.Make("carried", m_Wrap);
		if (!root)
			return;
		r.Root = root;
		root.SetSize(1, EFQ_Ui.Px(76));
		EFQ_Ui.ItemOrIcon(root, "CaPic", "CaIcon", r.ClassName, m_Previews);

		string count = EFQ_Ui.Num(r.Have) + " / " + EFQ_Ui.Num(r.Need);
		if (EFQ_Ui.TextW(count, 13, EFQ_F_BOLD) > 58)
			count = EFQ_Ui.Num(r.Have) + "/" + EFQ_Ui.Num(r.Need);
		if (EFQ_Ui.TextW(count, 13, EFQ_F_BOLD) > 58)
			count = EFQ_Ui.Num(r.Have);
		int ink = EFQ_GOLD;
		int line = EFQ_LINE2;
		bool blocked = r.Refused || r.Blocked;
		if (blocked)
		{
			ink = EFQ_RUST2;
			line = EFQ_RUST;
		}
		else if (r.Enough)
		{
			ink = EFQ_OLIVE2;
			line = EFQ_OLIVELN;
		}
		EFQ_Ui.Say(root, "CaNum", count);
		EFQ_Ui.Tint(root, "CaNum", ink);
		EFQ_Ui.Edge(root, "CaEdge", line);
		EFQ_Ui.Vis(root, "CaWarn", blocked);
		Widget pic = root.FindAnyWidget("CaPic");
		if (pic && blocked)
			pic.SetSize(42.0 / 276, 42.0 / 76);

		EFQ_Ui.Say(root, "CaName", EFQ_Ui.CutLines(EFQ_Ui.NameOf(r.ClassName), 14, 186, EFQ_F_BODY, 2));
		EFQ_Ui.Pic(root, "CaKind", EFTK_UiFmt.KindIcon(r.Kind), EFQ_KHAKI);
		string title = r.Title;
		if (r.Kind == EFTK_OBJ_PLACE)
			title = EFQ_Ui.Fill("#STR_EFQ_for_place", title);
		else if (r.Kind == EFTK_OBJ_BUILD)
			title = EFQ_Ui.Fill("#STR_EFQ_for_build", title);
		EFQ_Ui.Say(root, "CaQuest", EFQ_Ui.Cut(title, 13, 166, EFQ_F_HEAD));
	}

	void Mark(int taskId)
	{
		foreach (EFQ_Carried r : m_Rows)
		{
			if (!r.Root)
				continue;
			bool on = r.TaskId == taskId;
			EFQ_Ui.Vis(r.Root, "CaSel", on);
			EFQ_Ui.Vis(r.Root, "CaMark", on);
		}
	}

	int TaskOf(Widget w)
	{
		foreach (EFQ_Carried r : m_Rows)
		{
			if (w && r.Root == w)
				return r.TaskId;
		}
		return 0;
	}

	bool Has(int taskId)
	{
		foreach (EFQ_Carried r : m_Rows)
		{
			if (r.TaskId == taskId)
				return true;
		}
		return false;
	}
}
