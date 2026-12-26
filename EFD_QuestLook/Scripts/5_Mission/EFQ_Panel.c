const int EFQ_G_READY  = 0;
const int EFQ_G_ACTIVE = 1;
const int EFQ_G_FAILED = 2;
const int EFQ_G_NEW    = 3;
const int EFQ_G_SOON   = 4;
const int EFQ_G_LOCKED = 5;
const int EFQ_G_DONE   = 6;

const int EFQ_BY_SEARCH = 1;
const int EFQ_BY_KIND   = 2;
const int EFQ_BY_TAB    = 4;
const int EFQ_BY_TRADER = 8;

const int EFQ_ITEMS_MAX = 12;
const int EFQ_DRAWS_MAX = 8;

const int EFQ_PAGES_MAX = 24;
const int EFQ_PAGES_LOST = 6;
const float EFQ_PAGE_LOST  = 1.5;
const float EFQ_PAGE_OLD   = 300;
const float EFQ_PAGE_NEAR  = 2;

const float EFQ_PACE_QUICK = 0.2;
const float EFQ_PACE_CALM  = 0.6;
const float EFQ_PACE_SLOW  = 1.2;

const float EFQ_LIST_WIDE  = 0.996016;
const float EFQ_LIST_HIGH  = 758;
const float EFQ_LIST_SPARE = 140;
const float EFQ_HEAD_HIGH  = 42;
const float EFQ_ROW_HIGH   = 65;

const int   EFQ_BOX_AFTER   = 2500;
const float EFQ_GHOST_AFTER = 0.5;
const float EFQ_LINE_AFTER  = 0.25;
const float EFQ_PIECE_GAP   = 0.1;

class EFQ_Line
{
	ref EFTK_ViewRow Quest;
	string Heading;
	int HeadColor;
	int Quests;
	float Top;
	float Tall;
	ref EFTK_RowHandle Drawn;
}

class EFQ_PageNote
{
	int Serial;
	float At;
	string Progress;
	string Carried;
	string Where;
	vector Spot;
}

class EFQ_Grow
{
	Widget Root;
	TextWidget Body;
	Widget Core;
	Widget Low;
	Widget Rule;
	Widget Side;
	float TextX;
	float TextWide;
	float LineHigh;
	float Pad;
	float LowH;
	float Least;
	float TextH;

	void Place(float tall)
	{
		TextH = tall;
		float inner = tall + LowH;
		float h = Math.Round(Math.Max(Least, inner + Pad * 2));
		float top = Math.Round((h - inner) / 2);
		Root.SetSize(1, h);
		Body.SetPos(TextX, top);
		Body.SetSize(TextWide, tall + LineHigh / 2);
		if (Core)
			Core.SetPos(0, Math.Round((h - Least) / 2));
		if (Low)
			Low.SetPos(TextX, top + tall);
		if (Rule)
			Rule.SetPos(0, h - EFQ_Ui.LinePx(1, EFQ_Ui.TextScale()));
		if (Side)
		{
			Side.SetPos(0, top);
			Side.SetSize(EFQ_Ui.LinePx(2, EFQ_Ui.TextScale()), tall);
		}
	}
}

class EFQ_Panel extends EFTK_TaskPanel
{
	protected bool m_Anywhere;
	protected Widget m_Top;
	protected ref array<ref EFQ_Grow> m_Grows;
	protected ref array<Widget> m_Heads;
	protected int m_GrowPasses;
	protected ref array<Widget> m_MoreBtns;
	protected bool m_AllItems;
	protected ref array<Widget> m_Pills;
	protected ref array<ref EFQ_Line> m_Lines;
	protected ref array<ref EFTK_RowHandle> m_SpareRows;
	protected ref array<ref EFTK_RowHandle> m_SpareHeads;
	protected int m_FirstLine;
	protected int m_LastLine = -1;
	protected float m_LinesTall;
	protected float m_LinesAt;
	protected string m_PageSig = "";
	protected int m_DrawnId;
	protected ref EFQ_Items m_Items;
	protected ref EFQ_HandAll m_HandAll;
	protected static ref map<int, ref EFQ_PageNote> s_Notes;
	protected ref map<int, EFTK_ViewRow> m_ById;
	protected int m_PageAsked;
	protected int m_PageSerial;
	protected float m_PageAskedAt;
	protected int m_PagesRead;
	protected int m_PagesLost;
	protected float m_Pace = EFQ_PACE_QUICK;
	protected float m_AskedAt;
	protected bool m_Refused;
	protected bool m_ListOld;
	protected bool m_ListPart;
	protected int m_PiecesIn;
	protected float m_PiecesAt;
	protected int m_WantOpen;
	protected int m_ShowPasses;
	protected Widget m_BtnSort;
	protected ref EFQ_SortBox m_SortBox;
	protected ref TIntArray m_WorkMasks;
	protected string m_ListView = "";
	protected ref EFQ_Motion m_Motion;
	protected ref EFQ_Ghost m_Ghost;
	protected Widget m_BusyLine;
	protected Widget m_BusyRun;
	protected float m_BusyFor;
	protected float m_LoadsFor;
	protected float m_BlankFor;

	bool EFQ_IsOurs()
	{
		return !m_Root || m_BtnSort != null;
	}

	void EFQ_Panel(Widget parent = null, EFTK_PanelHost host = null)
	{
		if (!m_Root)
			return;
		EFQ_Ui.Fit(m_Root, EFQ_Ui.TextScale());
		m_Top = m_Root;
		Widget up = m_Root.GetParent();
		while (up)
		{
			if (up.GetName() == "EfqStage")
				m_Top = up;
			up = up.GetParent();
		}
		m_Motion = new EFQ_Motion();
		EFQ_Confirm confirm = new EFQ_Confirm(m_Top);
		confirm.Motion = m_Motion;
		m_Confirm = confirm;
		EFQ_Complete complete = new EFQ_Complete(m_Top);
		complete.Motion = m_Motion;
		m_Complete = complete;
		m_Ghost = new EFQ_Ghost(m_Root);
		m_BusyLine = m_Root.FindAnyWidget("ListBusy");
		m_BusyRun = m_Root.FindAnyWidget("ListBusyRun");
		if (!s_Notes)
			s_Notes = new map<int, ref EFQ_PageNote>();
		m_ById = new map<int, EFTK_ViewRow>();
		m_Items = new EFQ_Items(this, m_Root, m_Previews);
		m_HandAll = new EFQ_HandAll(this, m_Top, m_Previews);
		m_SortBox = new EFQ_SortBox(m_Top, m_Motion);
		m_BtnSort = m_Root.FindAnyWidget("BtnSort");
		m_BtnHandAll = ButtonWidget.Cast(m_Root.FindAnyWidget("BtnHandRest"));
		m_SortCol = EFTK_SORT_PIN;
		m_SortDesc = false;
		RenderToggles();
		RenderTitleBand();
		RenderActions();
	}

	override void LetGo()
	{
		if (m_Grows)
			m_Grows.Clear();
		if (m_Heads)
			m_Heads.Clear();
		if (m_MoreBtns)
			m_MoreBtns.Clear();
		if (m_Pills)
			m_Pills.Clear();
		ForgetLines();
		ForgetMotion();
		if (m_Items)
			m_Items.LetGo();
		if (m_HandAll)
			m_HandAll.LetGo();
		if (m_SortBox)
			m_SortBox.LetGo();
		m_BtnSort = null;
		m_Top = null;
		super.LetGo();
	}

	override void Cleanup()
	{
		ForgetMotion();
		if (m_HandAll)
			m_HandAll.Shut();
		if (m_SortBox)
			m_SortBox.Shut();
		if (m_Items)
			m_Items.LetGo();
		super.Cleanup();
	}

	protected void ForgetMotion()
	{
		if (m_Motion)
			m_Motion.Clear();
		if (m_Ghost)
			m_Ghost.LetGo();
		m_BusyLine = null;
		m_BusyRun = null;
	}

	override void SetContext(string context)
	{
		super.SetContext(context);
		if (!m_List)
			ShowLastList();
	}

	protected void ShowLastList()
	{
		EFTK_ViewList last = EFTK_ClientStore.LastList();
		if (!m_Root || !last || !HasTrader(last))
			return;
		m_ListOld = true;
		m_List = last;
		m_ListAt = EFTK_ClientStore.s_ListAt;
		m_ListRev++;
		m_LoadList.FirstLoad = false;
		NoteRows();
		RebuildVisible();
		EnsureSelection();
		RenderAll();
		AskDetail(true);
	}

	protected bool HasTrader(EFTK_ViewList list)
	{
		string trader = EffectiveTrader();
		foreach (EFTK_ViewRow r : list.Rows)
		{
			if (r && (trader == "" || r.Trader == trader))
				return true;
		}
		return false;
	}

	override EFTK_ViewList CurrentList()
	{
		if (m_ListPart)
			return null;
		return super.CurrentList();
	}

	protected void ReadPieces()
	{
		float now = EFTK_ClientStore.Now();
		int pieces = EFTK_ClientStore.EFQ_PiecesFor(m_Route);
		if (pieces == m_PiecesIn || now - m_PiecesAt < EFQ_PIECE_GAP)
			return;
		m_PiecesIn = pieces;
		if (pieces == 0)
			return;
		m_PiecesAt = now;
		m_LastListAsk = now;
		m_LoadList.WaitSince = GetGame().GetTime();
		if (CurrentList())
			return;
		EFTK_ViewList part = EFTK_ClientStore.EFQ_ListSoFar(m_Route);
		if (!part)
			return;
		m_ListPart = true;
		m_ListOld = true;
		m_List = part;
		m_ListAt = now;
		NoteRows();
		RebuildVisible();
		RenderList();
	}

	protected void AskListAgain()
	{
		float now = EFTK_ClientStore.Now();
		if (!m_ListOld || !m_Shown || m_ListRetries >= 4 || now - m_LastListAsk < 2.0)
			return;
		if (!MaySend())
			return;
		m_ListRetries++;
		m_LastListAsk = now;
		Ask(EFTK_ACT_LIST, 0, 0);
	}

	override protected void ApplyLook()
	{
		m_Anywhere = m_TableLook;
		m_TableLook = false;
		super.ApplyLook();
	}

	override protected void BindLoading()
	{
		Widget box = EFQ_Ui.Make("loading", m_Root);
		if (!box)
		{
			super.BindLoading();
			return;
		}
		box.SetSort(EFQ_ABOVE);
		box.Show(false);
		m_BtnLoadClose = box.FindAnyWidget("BtnLoadClose");
		m_BtnLoadRetry = box.FindAnyWidget("BtnLoadRetry");
		m_LoadFill = box.FindAnyWidget("LoadFill");
		m_LoadFail = box.FindAnyWidget("LoadFail");
		m_LoadBusy = box.FindAnyWidget("LoadBusy");
		m_LoadBox = box.FindAnyWidget("LoadBox");
		m_LoadDim = box.FindAnyWidget("LoadDim");
		m_LoadRoot = box;
	}

	override protected void DumpWidgets()
	{
	}

	protected int LoadWaited()
	{
		int since = m_LoadDetail.WaitSince;
		if (m_LoadShown == 1)
			since = m_LoadList.WaitSince;
		return GetGame().GetTime() - since;
	}

	override protected void UpdateLoading()
	{
		super.UpdateLoading();
		if (!m_LoadRoot || m_LoadShown == 0)
			return;
		bool failed = m_LoadList.GaveUp || m_LoadDetail.GaveUp;
		if (!failed && LoadWaited() < EFQ_BOX_AFTER)
			m_LoadRoot.Show(false);
	}

	protected bool LacksPage()
	{
		if (m_SelectedId == 0)
			return CurrentList() == null;
		if (!m_Detail)
			return true;
		return m_Detail.Id != m_SelectedId;
	}

	protected void UpdateMotion(float timeslice)
	{
		if (!m_Ghost)
			return;
		m_Motion.Update(timeslice);
		m_LoadsFor = m_LoadsFor + timeslice;
		if (CurrentList())
			m_LoadsFor = 0;
		m_BlankFor = m_BlankFor + timeslice;
		if (!LacksPage())
			m_BlankFor = 0;
		bool late = m_LoadsFor > EFQ_GHOST_AFTER;
		bool blank = m_BlankFor > EFQ_GHOST_AFTER;
		m_Ghost.Show(late && !m_List, blank && m_SelectedId == 0, blank, late && !m_Items.IsKnown());
		m_Ghost.Update(timeslice);
		if (m_ListOld)
			m_BusyFor = m_BusyFor + EFQ_Motion.Capped(timeslice);
		else
			m_BusyFor = 0;
		if (!m_BusyLine || !m_BusyRun)
			return;
		m_BusyLine.Show(m_BusyFor > EFQ_LINE_AFTER);
		float at = m_BusyFor - Math.Floor(m_BusyFor);
		m_BusyRun.SetPos(at * 1.32 - 0.32, 0);
	}

	protected int GroupOf(EFTK_ViewRow r)
	{
		if (r.Status == EFTK_READY)
			return EFQ_G_READY;
		if (r.Status == EFTK_ACTIVE)
			return EFQ_G_ACTIVE;
		if (r.Status == EFTK_RESTARTABLE || r.Status == EFTK_FAILED)
			return EFQ_G_FAILED;
		if (r.Status == EFTK_AVAILABLE)
			return EFQ_G_NEW;
		if (r.Status == EFTK_DONE || r.Status == EFTK_EXPIRED)
			return EFQ_G_DONE;
		if (m_Soon && m_Soon.Contains(r.Id))
			return EFQ_G_SOON;
		return EFQ_G_LOCKED;
	}

	protected string GroupName(int g)
	{
		switch (g)
		{
			case EFQ_G_READY: return "#STR_EFQ_g_ready";
			case EFQ_G_ACTIVE: return "#STR_EFQ_g_active";
			case EFQ_G_FAILED: return "#STR_EFQ_g_failed";
			case EFQ_G_NEW: return "#STR_EFQ_g_new";
			case EFQ_G_SOON: return "#STR_EFQ_g_soon";
			case EFQ_G_LOCKED: return "#STR_EFQ_g_locked";
		}
		return "#STR_EFQ_g_done";
	}

	protected int GroupColor(int g)
	{
		switch (g)
		{
			case EFQ_G_READY: return EFQ_GOLD;
			case EFQ_G_ACTIVE: return EFQ_OLIVE;
			case EFQ_G_FAILED: return EFQ_RUST;
			case EFQ_G_NEW: return EFQ_STEEL;
			case EFQ_G_SOON: return EFQ_KHAKI;
		}
		return EFQ_LINE2;
	}

	protected int WeightOf(EFTK_ViewRow r)
	{
		if ((r.RowBits & EFTK_RB_PINNED) != 0)
			return 0;
		if ((r.RowBits & EFTK_RB_HANDNOW) != 0)
			return 1;
		return 2;
	}

	protected int PinOf(EFTK_ViewRow r)
	{
		if ((r.RowBits & EFTK_RB_PINNED) != 0)
			return 0;
		return 1;
	}

	protected int WorkOf(EFTK_ViewRow r)
	{
		if (!m_WorkMasks)
		{
			m_WorkMasks = new TIntArray();
			for (int i = 0; i <= 4; i++)
				m_WorkMasks.Insert(EFTK_KindFilter.Mask(i));
		}
		int work = 0;
		int rest = r.Kinds;
		for (int k = 1; k <= 4; k++)
		{
			int mask = m_WorkMasks[k];
			if ((r.Kinds & mask) == 0)
				continue;
			if (work != 0)
				return 5;
			work = k;
			rest = rest & ~mask;
		}
		if (work == 0)
			return 6;
		if (rest != 0)
			return 5;
		return work;
	}

	protected string SortText(EFTK_ViewRow r)
	{
		if (m_SortCol == EFTK_SORT_LOCATION)
			return r.LocationName;
		if (m_SortCol == EFTK_SORT_TASK)
			return r.Title;
		if (m_SortCol == EFTK_SORT_TRADER)
			return EFTK_UiFmt.TraderName(r.Trader);
		return "";
	}

	protected int SortNumber(EFTK_ViewRow r)
	{
		if (m_SortCol == EFTK_SORT_PROGRESS)
			return r.Pct;
		if (m_SortCol == EFTK_SORT_STATUS)
			return GroupOf(r);
		if (m_SortCol == EFTK_SORT_CLASS)
			return EFTK_UiFmt.TabOf(r.TaskType);
		if (m_SortCol == EFTK_SORT_TYPE)
			return WorkOf(r) * 0x1000000 + r.Kinds;
		if (m_SortCol == 0 || m_SortCol == EFTK_SORT_PIN)
			return PinOf(r);
		return 0;
	}

	override protected int CompareRows(EFTK_ViewRow a, EFTK_ViewRow b)
	{
		int order = SortNumber(a) - SortNumber(b);
		if (order == 0)
			order = EFQ_Ui.CompareText(SortText(a), SortText(b));
		if (m_SortDesc)
			order = -order;
		if (order != 0)
			return order;
		if (PinOf(a) != PinOf(b))
			return PinOf(a) - PinOf(b);
		return CompareUsual(a, b);
	}

	protected int CompareUsual(EFTK_ViewRow a, EFTK_ViewRow b)
	{
		int order = GroupOf(a) - GroupOf(b);
		if (order == 0)
			order = WeightOf(a) - WeightOf(b);
		if (order == 0)
			order = EFTK_UiFmt.StatusRank(a.Status) - EFTK_UiFmt.StatusRank(b.Status);
		if (order == 0)
			order = EFQ_Ui.CompareText(a.Title, b.Title);
		return order;
	}

	override protected void RebuildVisible()
	{
		m_Visible.Clear();
		if (m_List)
		{
			BuildSoon();
			foreach (EFTK_ViewRow r : m_List.Rows)
			{
				if (PassesFilters(r))
					m_Visible.InsertAt(r, PlaceFor(r));
			}
		}
	}

	protected int PlaceFor(EFTK_ViewRow r)
	{
		int from = 0;
		int to = m_Visible.Count();
		while (from < to)
		{
			int half = (from + to) / 2;
			if (CompareRows(r, m_Visible[half]) < 0)
				to = half;
			else
				from = half + 1;
		}
		return from;
	}

	protected bool IsByStatus()
	{
		return m_SortCol == 0 || m_SortCol == EFTK_SORT_PIN || m_SortCol == EFTK_SORT_STATUS;
	}

	protected bool IsUnderPinned(EFTK_ViewRow r)
	{
		return PinOf(r) == 0 && m_SortCol != EFTK_SORT_STATUS && IsByStatus();
	}

	protected string HeadOf(EFTK_ViewRow r)
	{
		string name = "";
		switch (m_SortCol)
		{
			case EFTK_SORT_TRADER:
				name = EFTK_UiFmt.TraderName(r.Trader);
				break;
			case EFTK_SORT_TYPE:
				name = WorkName(WorkOf(r));
				break;
			case EFTK_SORT_CLASS:
				name = ClassName(EFTK_UiFmt.TabOf(r.TaskType));
				break;
			case EFTK_SORT_TASK:
				name = "#STR_EFQ_o_az";
				if (m_SortDesc)
					name = "#STR_EFQ_o_za";
				break;
			case EFTK_SORT_LOCATION:
				name = r.LocationName;
				if (name == "")
					name = "#STR_EFTK_any_location";
				break;
			case EFTK_SORT_PROGRESS:
				name = "#STR_EFQ_o_least";
				if (m_SortDesc)
					name = "#STR_EFQ_o_most";
				break;
			default:
				name = GroupName(GroupOf(r));
				if (IsUnderPinned(r))
					name = "#STR_EFQ_o_pinned";
				break;
		}
		return EFTK_UiFmt.Upper(EFTK_UiFmt.Tr(name));
	}

	protected int HeadInk(EFTK_ViewRow r)
	{
		if (!IsByStatus())
			return EFQ_GOLD;
		if (IsUnderPinned(r))
			return EFQ_GOLD2;
		int ink = GroupColor(GroupOf(r));
		if (ink == EFQ_LINE2)
			ink = EFQ_DIM;
		return ink;
	}

	protected string WorkName(int work)
	{
		switch (work)
		{
			case 1: return "#STR_EFQ_k_kill";
			case 2: return "#STR_EFQ_k_visit";
			case 3: return "#STR_EFQ_k_hand";
			case 4: return "#STR_EFQ_k_stash";
			case 5: return "#STR_EFQ_o_mixed";
		}
		return "#STR_EFQ_o_other";
	}

	protected string ClassName(int tab)
	{
		if (tab == 0)
			return "#STR_EFTK_tab_story";
		if (tab == 1)
			return "#STR_EFTK_tab_side";
		return "#STR_EFTK_tab_operational";
	}

	protected string StatusWord(EFTK_ViewRow r, int g)
	{
		if (r.Status == EFTK_RESTARTABLE)
			return "#STR_EFQ_w_restart";
		if (r.Status == EFTK_EXPIRED)
			return "#STR_EFQ_w_expired";
		if (r.Status == EFTK_TIMED)
			return "#STR_EFQ_w_timed";
		if (IsByStatus() && !IsUnderPinned(r))
			return "";
		switch (g)
		{
			case EFQ_G_READY: return "#STR_EFQ_w_ready";
			case EFQ_G_ACTIVE: return "#STR_EFQ_w_active";
			case EFQ_G_FAILED: return "#STR_EFQ_w_failed";
			case EFQ_G_NEW: return "#STR_EFQ_w_new";
			case EFQ_G_SOON: return "#STR_EFQ_w_soon";
			case EFQ_G_LOCKED: return "#STR_EFQ_w_locked";
		}
		return "#STR_EFQ_w_done";
	}

	override protected bool PassesFilters(EFTK_ViewRow r)
	{
		if (m_Search == "")
			return super.PassesFilters(r);
		bool lockedWas = m_ShowLocked;
		bool doneWas = m_ShowCompleted;
		m_ShowLocked = true;
		m_ShowCompleted = true;
		bool passes = super.PassesFilters(r);
		m_ShowLocked = lockedWas;
		m_ShowCompleted = doneWas;
		return passes;
	}

	override protected void RenderToggles()
	{
		if (!m_Root)
			return;
		EFQ_Ui.Vis(m_Root, "ShowLockedOn", m_ShowLocked);
		EFQ_Ui.Vis(m_Root, "ShowCompletedOn", m_ShowCompleted);
		if (!m_BtnSort)
			return;
		int col = m_SortCol;
		if (col == 0)
			col = EFTK_SORT_PIN;
		string key = "#STR_EFQ_s_" + col.ToString();
		if (col == EFTK_SORT_PIN && m_SortDesc)
			key = "#STR_EFQ_s_last";
		string word = EFTK_UiFmt.Tr(key);
		EFQ_Ui.Say(m_BtnSort, "BtnSortLabel", word);
		EFQ_Ui.Turn(m_BtnSort, "BtnSortCaret", m_SortDesc);
		float wordW = EFQ_Ui.TextW(word, 13, EFQ_F_BOLD);
		float left = Math.Max(6, (180 - 24 - wordW - 24) / 2);
		Widget icon = m_BtnSort.FindAnyWidget("BtnSortIcon");
		Widget label = m_BtnSort.FindAnyWidget("BtnSortLabel");
		Widget caret = m_BtnSort.FindAnyWidget("BtnSortCaret");
		if (icon)
			icon.SetPos(left / 180, 14.0 / 46);
		if (label)
			label.SetPos((left + 24) / 180, 0);
		if (caret)
			caret.SetPos((left + 24 + wordW + 8) / 180, 15.0 / 46);
	}

	protected string ViewSignature()
	{
		string sig = EffectiveTrader() + "." + m_Tab.ToString() + "." + m_KindGroup.ToString() + "." + m_Search;
		sig += "." + m_SortCol.ToString() + "." + m_SortDesc.ToString();
		return sig;
	}

	override protected void RenderList()
	{
		if (!m_Root || !m_ListWrap)
			return;
		string view = ViewSignature();
		float at = 0;
		if (m_ListScroll && view == m_ListView)
			at = m_ListScroll.GetVScrollPos();
		m_ListView = view;
		BuildLines();
		m_ListWrap.SetSize(EFQ_LIST_WIDE, Math.Max(1, m_LinesTall));
		if (m_ListScroll)
		{
			float most = Math.Max(0, m_LinesTall - EFQ_Ui.Px(EFQ_LIST_HIGH));
			m_ListScroll.VScrollToPos(Math.Min(at, most));
		}
		DrawLines();
		if (m_ListEmpty)
		{
			bool none = CurrentList() != null && m_Visible.Count() == 0;
			m_ListEmpty.Show(none);
			string why = "#STR_EFQ_nothing";
			if (none && OnlyBoxesHide())
				why = "#STR_EFQ_nothing_open";
			EFQ_Ui.Say(m_Root, "ListEmpty", EFTK_UiFmt.Tr(why));
		}
		if (m_Items)
			m_Items.Mark(m_SelectedId);
	}

	protected bool OnlyBoxesHide()
	{
		bool lockedWas = m_ShowLocked;
		bool doneWas = m_ShowCompleted;
		m_ShowLocked = true;
		m_ShowCompleted = true;
		bool some = false;
		foreach (EFTK_ViewRow r : m_List.Rows)
		{
			if (!r || !PassesFilters(r))
				continue;
			some = true;
			break;
		}
		m_ShowLocked = lockedWas;
		m_ShowCompleted = doneWas;
		return some;
	}

	protected void BuildLines()
	{
		if (!m_Lines)
		{
			m_Lines = new array<ref EFQ_Line>();
			m_SpareRows = new array<ref EFTK_RowHandle>();
			m_SpareHeads = new array<ref EFTK_RowHandle>();
		}
		array<ref EFTK_RowHandle> rows = m_SpareRows;
		array<ref EFTK_RowHandle> heads = m_SpareHeads;
		m_SpareRows = new array<ref EFTK_RowHandle>();
		m_SpareHeads = new array<ref EFTK_RowHandle>();
		foreach (EFQ_Line old : m_Lines)
			SpareLine(old);
		foreach (EFTK_RowHandle row : rows)
			m_SpareRows.Insert(row);
		foreach (EFTK_RowHandle top : heads)
			m_SpareHeads.Insert(top);
		m_Lines.Clear();
		m_FirstLine = 0;
		m_LastLine = -1;
		m_LinesTall = 0;
		EFQ_Line head = null;
		foreach (EFTK_ViewRow r : m_Visible)
		{
			string heading = HeadOf(r);
			if (!head || head.Heading != heading)
			{
				head = AddLine(EFQ_HEAD_HIGH);
				head.Heading = heading;
				head.HeadColor = HeadInk(r);
			}
			head.Quests = head.Quests + 1;
			EFQ_Line line = AddLine(EFQ_ROW_HIGH);
			line.Quest = r;
		}
	}

	protected EFQ_Line AddLine(float tall)
	{
		EFQ_Line line = new EFQ_Line();
		line.Top = m_LinesTall;
		line.Tall = Math.Round(EFQ_Ui.Px(tall));
		m_LinesTall = m_LinesTall + line.Tall;
		m_Lines.Insert(line);
		return line;
	}

	protected int LineAt(float y)
	{
		int from = 0;
		int to = m_Lines.Count() - 1;
		while (from < to)
		{
			int half = (from + to + 1) / 2;
			if (m_Lines[half].Top <= y)
				from = half;
			else
				to = half - 1;
		}
		return from;
	}

	protected void DrawLines()
	{
		if (!m_Lines || !m_ListScroll)
			return;
		m_LinesAt = m_ListScroll.GetVScrollPos();
		int first = 0;
		int last = -1;
		if (m_Lines.Count() > 0)
		{
			first = LineAt(m_LinesAt - EFQ_Ui.Px(EFQ_LIST_SPARE));
			last = LineAt(m_LinesAt + EFQ_Ui.Px(EFQ_LIST_HIGH + EFQ_LIST_SPARE));
		}
		for (int i = m_FirstLine; i <= m_LastLine; i++)
		{
			if (i > last || i < first)
				SpareLine(m_Lines[i]);
		}
		m_FirstLine = first;
		m_LastLine = last;
		m_Rows.Clear();
		for (int k = first; k <= last; k++)
		{
			EFQ_Line line = m_Lines[k];
			if (!line.Drawn)
				DrawLine(line);
			if (line.Drawn)
				m_Rows.Insert(line.Drawn);
		}
		HideSpares(m_SpareRows);
		HideSpares(m_SpareHeads);
	}

	protected void HideSpares(array<ref EFTK_RowHandle> spares)
	{
		foreach (EFTK_RowHandle h : spares)
			h.RowRoot.Show(false);
	}

	protected void SpareLine(EFQ_Line line)
	{
		EFTK_RowHandle h = line.Drawn;
		if (!h)
			return;
		h.TaskId = 0;
		h.TimerText = null;
		if (line.Quest)
			m_SpareRows.Insert(h);
		else
			m_SpareHeads.Insert(h);
		line.Drawn = null;
	}

	protected EFTK_RowHandle TakeSpare(array<ref EFTK_RowHandle> spares, string piece)
	{
		EFTK_RowHandle h;
		if (spares.Count() > 0)
		{
			h = spares[0];
			spares.RemoveOrdered(0);
			return h;
		}
		Widget root = EFQ_Ui.Make(piece, m_ListWrap);
		if (!root)
			return null;
		h = new EFTK_RowHandle();
		h.RowRoot = root;
		h.PinBtn = root.FindAnyWidget("RowPinBtn");
		return h;
	}

	protected void DrawLine(EFQ_Line line)
	{
		EFTK_RowHandle h;
		if (line.Quest)
			h = TakeSpare(m_SpareRows, "row");
		else
			h = TakeSpare(m_SpareHeads, "group");
		if (!h)
			return;
		line.Drawn = h;
		h.RowRoot.SetPos(0, line.Top);
		h.RowRoot.SetSize(1, line.Tall);
		h.RowRoot.Show(true);
		if (line.Quest)
			FillRow(h, line.Quest, GroupOf(line.Quest));
		else
			EFQ_Ui.Heading(h.RowRoot, line.Heading, line.Quests.ToString(), line.HeadColor, 500);
		h.RowRoot.SetPos(0, line.Top + 1);
		h.RowRoot.SetPos(0, line.Top);
	}

	protected void FillRow(EFTK_RowHandle h, EFTK_ViewRow r, int g)
	{
		Widget root = h.RowRoot;
		h.TaskId = r.Id;
		h.TimerText = null;
		h.SecondsLeft = r.Seconds;
		Widget under = GetWidgetUnderCursor();
		if (h.PinBtn)
		{
			h.PinBtn.SetUserID(1 - PinOf(r));
			EFQ_Ui.Hover(h.PinBtn, under == h.PinBtn);
		}
		if (under == root)
			EFQ_Ui.Hover(root, true);

		int color = GroupColor(g);
		bool faint = g == EFQ_G_SOON || g == EFQ_G_LOCKED || g == EFQ_G_DONE;
		bool carries = (r.RowBits & EFTK_RB_HANDNOW) != 0;
		bool unseen = (r.RowBits & EFTK_RB_NEW) != 0;
		EFQ_Ui.Tint(root, "RowBar", color);
		int iconInk = color;
		if (iconInk == EFQ_LINE2)
			iconInk = EFQ_OFF;
		EFQ_Ui.Pic(root, "RowKind", EFTK_UiFmt.KindBitsIcon(r.Kinds), iconInk);
		EFQ_Ui.Vis(root, "RowDot", unseen);
		int typeInk = EFQ_OFF;
		if ((r.RowBits & EFTK_RB_KAPPA) != 0)
			typeInk = EFQ_GOLD;
		EFQ_Ui.Pic(root, "RowType", EFTK_UiFmt.TypeIcon(r.TaskType, false), typeInk);

		float titleEnd = 454;
		float subEnd = 454;
		bool going = g == EFQ_G_ACTIVE || g == EFQ_G_FAILED;
		bool timed = r.Seconds > 0;
		string mark = "";
		int markInk = EFQ_OFF;
		if (g == EFQ_G_READY)
		{
			mark = "check";
			markInk = EFQ_GOLD;
		}
		else if (r.Status == EFTK_EXPIRED)
			mark = "cross";
		else if (g == EFQ_G_DONE)
			mark = "check";
		else if (r.Status == EFTK_TIMED)
			mark = "clock";
		else if (faint)
			mark = "lock";
		else if (g == EFQ_G_NEW && !timed && (r.RowBits & EFTK_RB_TIMED) != 0)
		{
			mark = "clock";
			markInk = EFQ_KHAKI;
		}
		if (mark == "")
		{
			EFQ_Ui.Vis(root, "RowEnd", false);
		}
		else
		{
			EFQ_Ui.Pic(root, "RowEnd", mark, markInk);
			titleEnd = 428;
			subEnd = 428;
		}
		EFQ_Ui.Vis(root, "RowTrack", going && !timed);
		EFQ_Ui.Vis(root, "RowCount", going);
		if (going)
		{
			string far = r.Pct.ToString() + "%";
			if (r.Total > 1)
				far = r.Done.ToString() + " / " + r.Total.ToString();
			EFQ_Ui.Say(root, "RowCount", far);
			float part = r.Pct;
			EFQ_Ui.Bar(root, "RowFill", part / 100.0);
			EFQ_Ui.Tint(root, "RowFill", color);
			titleEnd = 448 - EFQ_Ui.TextW(far, 15, EFQ_F_BOLD);
			subEnd = 376;
		}
		TextWidget timer = TextWidget.Cast(root.FindAnyWidget("RowTimer"));
		if (timer)
			timer.Show(timed);
		if (timed && timer)
		{
			h.TimerText = timer;
			float leftF = Math.Max(0, r.Seconds - (EFTK_ClientStore.Now() - m_ListAt));
			int left = leftF;
			string clock = EFTK_UiFmt.Countdown(left);
			timer.SetText(clock);
			float clockEnd = 460;
			if (mark != "")
				clockEnd = 432;
			timer.SetPos((clockEnd - 130) / 500, 34.0 / 65);
			subEnd = clockEnd - EFQ_Ui.TextW(clock, 13, EFQ_F_HEAD) - 10;
		}
		if (carries)
		{
			titleEnd = Math.Min(titleEnd, 338);
			subEnd = Math.Min(subEnd, 338);
		}
		EFQ_Ui.Vis(root, "RowHandBg", carries);
		EFQ_Ui.Vis(root, "RowHand", carries);
		string title = EFTK_UiFmt.Tr(r.Title);
		int titleInk = EFQ_TEXT;
		if (faint)
			titleInk = EFQ_DIM;
		EFQ_Ui.Say(root, "RowTitle", EFQ_Ui.Cut(title, 17, titleEnd - 52, EFQ_F_BOLD));
		EFQ_Ui.Tint(root, "RowTitle", titleInk);
		string place = "";
		if ((g == EFQ_G_SOON || g == EFQ_G_LOCKED) && r.Hint != "" && m_SortCol != EFTK_SORT_LOCATION)
			place = r.LocationName;
		if (place != "" && 52 + EFQ_Ui.TextW(title, 17, EFQ_F_BOLD) + 16 + EFQ_Ui.TextW(place, 13, EFQ_F_HEAD) > titleEnd)
			place = "";
		EFQ_Ui.Say(root, "RowPlace", place);
		EFQ_Ui.Vis(root, "RowPlace", place != "");
		EFQ_Ui.Say(root, "RowSub", RowLine(r, g, subEnd - 72, place != ""));
		MarkRow(root, r.Id == m_SelectedId);
	}

	protected string RowLine(EFTK_ViewRow r, int g, float room, bool placed)
	{
		TStringArray parts = new TStringArray();
		TStringArray more = new TStringArray();
		string word = StatusWord(r, g);
		if (word != "")
			parts.Insert(EFTK_UiFmt.Tr(word));
		if (EffectiveTrader() == "" && m_SortCol != EFTK_SORT_TRADER)
			parts.Insert(EFTK_UiFmt.TraderName(r.Trader));
		bool shut = g == EFQ_G_SOON || g == EFQ_G_LOCKED;
		if (shut && r.Hint != "")
		{
			parts.Insert(EFTK_UiFmt.Tr(r.Hint));
			if (r.LocationName != "" && !placed)
				more.Insert(r.LocationName);
		}
		else if (r.LocationName != "")
		{
			parts.Insert(r.LocationName);
		}
		else
		{
			more.Insert(EFTK_UiFmt.Tr("#STR_EFTK_any_location"));
		}
		string type = r.TaskType;
		type.ToLower();
		if (type == "daily" || type == "weekly" || type == "operational")
			more.Insert(EFTK_UiFmt.Tr("#STR_EFQ_r_" + type));
		if ((r.RowBits & EFTK_RB_TIMED) != 0 && r.Seconds <= 0)
			more.Insert(EFTK_UiFmt.Tr("#STR_EFQ_r_limit"));
		if ((r.RowBits & EFTK_RB_KAPPA) != 0)
			more.Insert(EFTK_UiFmt.Tr("#STR_EFQ_r_collector"));
		string line = EFTK_UiFmt.JoinWith(parts, "  /  ");
		foreach (string extra : more)
		{
			string longer = line;
			if (longer != "")
				longer = longer + "  /  ";
			longer = longer + extra;
			if (EFQ_Ui.TextW(longer, 14, EFQ_F_HEAD) <= room)
				line = longer;
		}
		return EFQ_Ui.Cut(line, 14, room, EFQ_F_HEAD);
	}

	protected void MarkRow(Widget root, bool on)
	{
		if (!root)
			return;
		EFQ_Ui.Vis(root, "RowSel", on);
		EFQ_Ui.Vis(root, "RowSelEdge", on);
		if (on)
			EFQ_Ui.Vis(root, "RowDot", false);
	}

	override protected void MarkSelection()
	{
		foreach (EFTK_RowHandle h : m_Rows)
		{
			if (h && h.TaskId != 0)
				MarkRow(h.RowRoot, h.TaskId == m_SelectedId);
		}
		if (m_Items)
			m_Items.Mark(m_SelectedId);
	}

	override protected void ClearRows()
	{
		super.ClearRows();
		if (!m_Lines)
			return;
		foreach (EFTK_RowHandle r : m_SpareRows)
			r.RowRoot.Unlink();
		foreach (EFTK_RowHandle g : m_SpareHeads)
			g.RowRoot.Unlink();
		ForgetLines();
	}

	protected void ForgetLines()
	{
		if (!m_Lines)
			return;
		m_Lines.Clear();
		m_SpareRows.Clear();
		m_SpareHeads.Clear();
		m_FirstLine = 0;
		m_LastLine = -1;
	}

	override protected void TickTimers()
	{
		super.TickTimers();
		float now = EFTK_ClientStore.Now();
		if (now - m_LastListAsk < 1.5)
			return;
		foreach (EFTK_ViewRow r : m_Visible)
		{
			if (r.Seconds > 0 && r.Seconds <= now - m_ListAt)
			{
				AskList(false);
				return;
			}
		}
	}

	protected void ClearPills()
	{
		if (!m_Pills)
			m_Pills = new array<Widget>();
		foreach (Widget w : m_Pills)
		{
			if (w)
				w.Unlink();
		}
		m_Pills.Clear();
		m_DetailTimer = null;
	}

	protected float AddPill(Widget holder, float at, string text, int ink, int fill, int line)
	{
		if (!holder || text == "")
			return at;
		Widget pill = EFQ_Ui.Make("pill", holder);
		if (!pill)
			return at;
		m_Pills.Insert(pill);
		string label = EFTK_UiFmt.Upper(text);
		float wide = Math.Round(EFQ_Ui.TextW(label, 13, EFQ_F_BOLD) + 22);
		pill.SetPos(at / 630, 0);
		pill.SetSize(EFQ_Ui.Px(wide), EFQ_Ui.Px(26));
		EFQ_Ui.Say(pill, "PiText", label);
		EFQ_Ui.Tint(pill, "PiText", ink);
		EFQ_Ui.Tint(pill, "PiBg", fill);
		EFQ_Ui.Edge(pill, "PiEdge", line);
		return at + wide + 8;
	}

	override protected void RenderTitleBand()
	{
		if (!m_Root)
			return;
		ClearPills();
		EFTK_ViewTask d = m_Detail;
		EFTK_ViewRow row = FindRow(m_SelectedId);
		bool any = d != null || row != null;
		EFQ_Ui.Vis(m_Root, "PgBack", any);
		EFQ_Ui.Vis(m_Root, "PgFrame", any);
		EFQ_Ui.Vis(m_Root, "PgDash", any);
		EFQ_Ui.Vis(m_Root, "PgMono", any);
		EFQ_Ui.Vis(m_Root, "PgPortrait", false);
		if (!any)
		{
			EFQ_Ui.Say(m_Root, "PgEyebrow", "");
			EFQ_Ui.Say(m_Root, "PgTitle", "");
			return;
		}
		string title;
		string trader;
		string type;
		string place;
		int status;
		bool kappa;
		int seconds = 0;
		if (d)
		{
			title = d.Title;
			trader = d.Trader;
			type = d.TaskType;
			place = d.LocationName;
			status = d.Status;
			kappa = d.Kappa;
			seconds = d.Seconds;
		}
		else
		{
			title = row.Title;
			trader = row.Trader;
			type = row.TaskType;
			place = row.LocationName;
			status = row.Status;
			kappa = (row.RowBits & EFTK_RB_KAPPA) != 0;
		}
		ImageWidget face = ImageWidget.Cast(m_Root.FindAnyWidget("PgPortrait"));
		TextWidget mono = TextWidget.Cast(m_Root.FindAnyWidget("PgMono"));
		bool drawn = EFTK_UiFmt.SetPortrait(face, mono, trader);
		if (face)
			face.Show(drawn);

		type.ToLower();
		string kind = "side";
		if (type == "story" || type == "daily" || type == "weekly" || type == "operational")
			kind = type;
		string who = EFTK_UiFmt.TraderName(trader);
		if (d && d.TraderName != "")
			who = d.TraderName;
		who = EFTK_UiFmt.Upper(who);
		EFQ_Ui.Say(m_Root, "PgEyebrow", EFQ_Ui.Fill("#STR_EFQ_" + kind + "_quest", who));

		string big = EFTK_UiFmt.Upper(EFTK_UiFmt.Tr(title));
		int size = 32;
		while (size > 22 && EFQ_Ui.TextW(big, size, EFQ_F_BOLD) > 505)
			size = size - 2;
		TextWidget titleW = TextWidget.Cast(m_Root.FindAnyWidget("PgTitle"));
		if (titleW)
		{
			EFQ_Ui.SetSizeOf(titleW, size, EFQ_Ui.TextScale());
			titleW.SetText(EFQ_Ui.Cut(big, size, 505, EFQ_F_BOLD));
		}

		Widget holder = m_Root.FindAnyWidget("PgPills");
		float at = StatusPill(holder, status);
		if (seconds > 0 && holder)
		{
			float leftF = seconds - (EFTK_ClientStore.Now() - m_DetailAt);
			int left = leftF;
			string clock = EFTK_UiFmt.Countdown(left);
			at = AddPill(holder, at, clock, EFQ_STEEL2, EFQ_STEELBG, EFQ_LINE2);
			if (m_Pills.Count() > 0)
				m_DetailTimer = TextWidget.Cast(m_Pills[m_Pills.Count() - 1].FindAnyWidget("PiText"));
		}
		if (place == "")
			place = EFTK_UiFmt.Tr("#STR_EFTK_any_location");
		at = AddPill(holder, at, place, EFQ_TEXT2, EFQ_BG2, EFQ_LINE2);
		if (kappa)
			at = AddPill(holder, at, EFTK_UiFmt.Tr("#STR_EFQ_r_collector"), EFQ_GOLD, EFQ_GOLDBG, EFQ_GOLDLINE);
	}

	protected float StatusPill(Widget holder, int status)
	{
		if (status == EFTK_READY)
			return AddPill(holder, 0, EFTK_UiFmt.Tr("#STR_EFQ_g_ready"), EFQ_DARK, EFQ_GOLD, EFQ_GOLD);
		if (status == EFTK_ACTIVE)
			return AddPill(holder, 0, EFTK_UiFmt.Tr("#STR_EFQ_g_active"), EFQ_OLIVE2, EFQ_OLIVEBG, EFQ_OLIVELN);
		if (status == EFTK_AVAILABLE)
			return AddPill(holder, 0, EFTK_UiFmt.Tr("#STR_EFQ_g_new"), EFQ_STEEL2, EFQ_STEELBG, EFQ_LINE2);
		if (status == EFTK_DONE)
			return AddPill(holder, 0, EFTK_UiFmt.Tr("#STR_EFQ_g_done"), EFQ_OLIVE2, EFQ_OLIVEBG, EFQ_OLIVELN);
		if (status == EFTK_RESTARTABLE)
			return AddPill(holder, 0, EFTK_UiFmt.Tr("#STR_EFQ_w_restart"), EFQ_RUST2, EFQ_RUSTBG, EFQ_RUST);
		if (status == EFTK_FAILED)
			return AddPill(holder, 0, EFTK_UiFmt.StatusText(EFTK_FAILED), EFQ_RUST2, EFQ_RUSTBG, EFQ_RUST);
		return AddPill(holder, 0, EFTK_UiFmt.StatusText(status), EFQ_DIM, EFQ_BG2, EFQ_LINE2);
	}

	protected string PageSignature()
	{
		EFTK_ViewTask d = m_Detail;
		if (!d)
			return "";
		bool timed = d.Seconds > 0;
		string sig = d.Id.ToString() + "." + d.Status.ToString() + "." + d.Actions.ToString() + "." + timed.ToString() + "|";
		foreach (EFTK_ViewObjective o : d.Objectives)
		{
			if (!o)
				continue;
			sig += o.Have.ToString() + "/" + o.Need.ToString() + "." + o.Done.ToString() + o.Failed.ToString() + o.Hidden.ToString() + o.CanHandIn.ToString();
			foreach (EFTK_ViewLine line : o.Lines)
			{
				if (line)
					sig += "," + line.Have.ToString() + "." + line.Owned.ToString() + "." + line.Blocked.ToString();
			}
			sig += ";";
		}
		foreach (EFTK_ViewLine q : d.QuestItems)
		{
			if (q)
				sig += "," + q.Owned.ToString();
		}
		foreach (EFTK_ViewReward r : d.Rewards)
		{
			if (r)
				sig += "+" + r.Applied.ToString();
		}
		return sig;
	}

	override protected void RenderDetailArea()
	{
		if (!m_Root)
			return;
		bool same = m_DrawnId == m_SelectedId;
		if (!same)
			m_AllItems = false;
		string sig = PageSignature();
		if (same && sig != "" && sig == m_PageSig && m_DetailRoots.Count() > 0)
			return;
		float scrollAt = 0;
		if (same && m_DetailScroll)
			scrollAt = m_DetailScroll.GetVScrollPos();
		super.RenderDetailArea();
		m_DrawnId = m_SelectedId;
		m_PageSig = sig;
		m_GrowPasses = 3;
		if (m_DetailScroll)
			m_DetailScroll.VScrollToPos(scrollAt);
		if (m_DetailEmpty)
		{
			bool nothing = m_SelectedId == 0 && CurrentList() != null;
			m_DetailEmpty.Show(nothing);
		}
	}

	override protected void ClearDetail()
	{
		super.ClearDetail();
		if (m_Grows)
			m_Grows.Clear();
		if (m_Heads)
			m_Heads.Clear();
		if (m_MoreBtns)
			m_MoreBtns.Clear();
	}

	override protected void BuildDetail(Widget wrap, float width)
	{
		EFTK_ViewTask d = m_Detail;
		if (!wrap || !d)
			return;
		if (!m_Grows)
			m_Grows = new array<ref EFQ_Grow>();
		if (!m_Heads)
			m_Heads = new array<Widget>();
		if (!m_MoreBtns)
			m_MoreBtns = new array<Widget>();
		bool admin = IsAdminView();
		if (admin)
			AddAdminStrip(wrap, d);
		AddObjectives(wrap, d, admin);
		AddCareful(wrap, d);
		AddItems(wrap, "#STR_EFTK_quest_items", d.QuestItems, true);
		AddItems(wrap, "#STR_EFQ_given", d.StartItems, false);
		AddRewards(wrap, d);
		AddStory(wrap, d);
		AddNext(wrap, d);
		AddPara(wrap, "", 14, EFQ_DIM, 0, 0);
	}

	protected void AddHead(Widget wrap, string label, string info, int ink)
	{
		Widget sec = EFQ_Ui.Make("section", wrap);
		if (!sec)
			return;
		sec.SetSize(1, EFQ_Ui.Px(52));
		EFQ_Ui.Say(sec, "SecName", EFTK_UiFmt.Upper(EFTK_UiFmt.Tr(label)));
		EFQ_Ui.Tint(sec, "SecName", ink);
		EFQ_Ui.Say(sec, "SecInfo", info);
		EFQ_Ui.Vis(sec, "SecLine", false);
		m_Heads.Insert(sec);
		AddRoot(sec);
	}

	protected void AddPara(Widget wrap, string text, float size, int ink, int bar, float pad)
	{
		Widget root = EFQ_Ui.Make("text", wrap);
		if (!root)
			return;
		AddRoot(root);
		TextWidget body = TextWidget.Cast(root.FindAnyWidget("TxText"));
		Widget side = root.FindAnyWidget("TxBar");
		if (!body)
			return;
		EFQ_Ui.SetSizeOf(body, size, EFQ_Ui.TextScale());
		body.SetText(text);
		body.SetColor(ink);
		if (side)
		{
			side.Show(bar != 0);
			side.SetColor(bar);
		}
		EFQ_Grow grow = new EFQ_Grow();
		grow.Root = root;
		grow.Body = body;
		if (bar != 0)
		{
			grow.Side = side;
			grow.TextX = 18.0 / 720;
		}
		grow.TextWide = 700.0 / 720;
		grow.LineHigh = EFQ_Ui.LinesPx(1, size);
		grow.Pad = EFQ_Ui.Px(pad);
		grow.Least = EFQ_Ui.Px(12);
		m_Grows.Insert(grow);
		grow.Place(grow.LineHigh * EFQ_Ui.Lines(text, size, 690, EFQ_F_BODY));
	}

	override protected void AddAdminStrip(Widget wrap, EFTK_ViewTask d)
	{
		int first = m_AdminBtns.Count();
		super.AddAdminStrip(wrap, d);
		TStringArray words = new TStringArray();
		words.Insert("#STR_EFTK_admin_items");
		words.Insert("#STR_EFTK_admin_goto");
		words.Insert("#STR_EFTK_admin_complete");
		words.Insert("#STR_EFTK_admin_reset");
		words.Insert("#STR_EFTK_admin_chain");
		int n = words.Count();
		if (m_AdminBtns.Count() != first + n)
			return;
		float room = 712 - 76 - (n - 1) * 6 - n * 14;
		float size = 17;
		float sum = room + 1;
		while (sum > room * 0.95 && size > 9)
		{
			size = size - 1;
			sum = 0;
			foreach (string word : words)
				sum += EFQ_Ui.TextW(EFTK_UiFmt.Tr(word), size, EFQ_F_BOLD);
		}
		float x = 76;
		for (int i = 0; i < n; i++)
		{
			int at = first + i;
			Widget btn = m_AdminBtns[at].Btn;
			float wide = EFQ_Ui.TextW(EFTK_UiFmt.Tr(words[i]), size, EFQ_F_BOLD) + 14 + (room - sum) / n;
			btn.SetPos(x / 720, 0.1);
			btn.SetSize(wide / 720, 0.8);
			x += wide + 6;
			TextWidget label = TextWidget.Cast(btn.FindAnyWidget(btn.GetName() + "Label"));
			if (label)
				EFQ_Ui.SetSizeOf(label, size, EFQ_Ui.TextScale());
		}
	}

	protected void AddObjectives(Widget wrap, EFTK_ViewTask d, bool admin)
	{
		int shown = 0;
		int finished = 0;
		foreach (EFTK_ViewObjective c : d.Objectives)
		{
			if (!c || c.Hidden)
				continue;
			shown++;
			if (c.Done)
				finished++;
		}
		if (shown == 0)
			return;
		AddHead(wrap, "#STR_EFQ_todo", EFQ_Ui.Fill("#STR_EFQ_todo_n", finished.ToString(), shown.ToString()), EFQ_GOLD);
		bool canHand = (d.Actions & EFTK_AB_HANDIN) != 0;
		foreach (EFTK_ViewObjective o : d.Objectives)
		{
			if (!o || o.Hidden)
				continue;
			AddObjective(wrap, d, o, canHand);
			if (admin)
				AddAdminObjective(wrap, d, o);
			if (!o.Done && o.Lines.Count() > 1)
				AddLines(wrap, o);
		}
	}

	protected void AddObjective(Widget wrap, EFTK_ViewTask d, EFTK_ViewObjective o, bool canHand)
	{
		Widget root = EFQ_Ui.Make("objective", wrap);
		if (!root)
			return;
		AddRoot(root);
		bool done = o.Done && !o.Failed;
		bool open = !o.Done && !o.Failed;
		bool hand = canHand && o.CanHandIn && open;
		bool far = o.ShowDistance && o.Position != vector.Zero && !done && !hand;
		DrawTick(root, o, done);

		EFTK_ViewLine only = null;
		if (!o.Done && o.Lines.Count() == 1)
			only = o.Lines[0];
		float textX = 42;
		if (only && EFQ_Ui.Item(root, "ObPic", only.ClassName, m_Previews))
			textX = 108;
		string text = EFTK_UiFmt.Keys(EFTK_UiFmt.Tr(o.Text));
		if (o.IsOptional)
			text = EFTK_UiFmt.Tr("#STR_EFTK_optional") + " " + text;

		TStringArray low = new TStringArray();
		TStringArray marks = new TStringArray();
		int subInk = EFQ_DIM;
		if (only)
		{
			string thing = EFTK_UiFmt.ItemName(only.ClassName);
			if (thing != "" && !EFQ_Ui.Has(text, thing))
				low.Insert(thing);
			if (only.Fir)
				marks.Insert(EFTK_UiFmt.Tr("#STR_EFQ_fir"));
		}
		if (open && o.Lines.Count() > 0 && d.Status != EFTK_LOCKED && d.Status != EFTK_TIMED)
			low.Insert(CarryLine(o, subInk));
		bool bar = low.Count() == 0 && marks.Count() == 0 && open && o.Need > 1;
		if (o.Shared && !bar)
			marks.Insert(EFTK_UiFmt.Tr("#STR_EFQ_shared"));
		EFQ_Ui.Vis(root, "ObGroup", bar && o.Shared);
		EFQ_Ui.Vis(root, "ObShare", bar && o.Shared);
		EFQ_Ui.Vis(root, "ObTrack", bar);
		EFQ_Ui.Tint(root, "ObSub", subInk);
		if (bar)
		{
			float part = o.Have;
			EFQ_Ui.Bar(root, "ObFill", part / o.Need);
		}

		EFTK_ObjHandle h = new EFTK_ObjHandle();
		m_Objs.Insert(h);
		h.ObjIndex = o.Index;
		h.ShowDistance = far;
		h.TargetPos = o.Position;
		h.ObjRoot = root;
		h.HandBtn = root.FindAnyWidget("ObBtnHand");
		h.DistText = TextWidget.Cast(root.FindAnyWidget("ObDist"));
		h.CountText = TextWidget.Cast(root.FindAnyWidget("ObCount"));
		if (h.DistText)
			h.DistText.Show(far);
		if (h.HandBtn)
		{
			EFQ_Ui.Paint(h.HandBtn, EFQ_LIT);
			h.HandBtn.Show(hand);
		}
		float free = 712;
		if (hand || far)
			free = 580;
		if (h.CountText)
		{
			string count = EFTK_UiFmt.Thousands(o.Have) + " / " + EFTK_UiFmt.Thousands(o.Need);
			if (EFQ_Ui.TextW(count, 18, EFQ_F_BOLD) > 196)
				count = EFQ_Ui.Num(o.Have) + " / " + EFQ_Ui.Num(o.Need);
			h.CountText.SetText(count);
			h.CountText.Show(o.Need > 1);
			if (done)
				h.CountText.SetColor(EFQ_DIM);
			if (!hand && !far)
				h.CountText.SetPos(520.0 / 720, 0);
			if (o.Need > 1)
				free = free - EFQ_Ui.TextW(count, 18, EFQ_F_BOLD) - 18;
		}

		TextWidget body = TextWidget.Cast(root.FindAnyWidget("ObText"));
		if (!body)
			return;
		body.SetText(text);
		if (done || o.IsOptional)
			body.SetColor(EFQ_DIM);
		else if (o.Failed)
			body.SetColor(EFQ_RUST2);
		float room = free - textX;
		int lows = SayLow(root, low, marks, room - 6);
		EFQ_Grow grow = new EFQ_Grow();
		grow.Root = root;
		grow.Body = body;
		grow.Core = root.FindAnyWidget("ObCore");
		grow.Low = root.FindAnyWidget("ObLow");
		grow.Rule = root.FindAnyWidget("ObLine");
		grow.TextX = textX / 720;
		grow.TextWide = room / 720;
		grow.LineHigh = EFQ_Ui.LinesPx(1, 18);
		grow.Pad = EFQ_Ui.Px(11);
		grow.Least = EFQ_Ui.Px(64);
		if (lows == 2)
			grow.LowH = EFQ_Ui.Px(42);
		else if (lows == 1 || bar)
			grow.LowH = EFQ_Ui.Px(22);
		if (grow.Core)
			grow.Core.SetSize(1, grow.Least);
		if (grow.Low)
			grow.Low.SetSize(604.0 / 720, EFQ_Ui.Px(20));
		m_Grows.Insert(grow);
		grow.Place(grow.LineHigh * EFQ_Ui.Lines(text, 18, room - 6, EFQ_F_BODY));
	}

	protected void DrawTick(Widget root, EFTK_ViewObjective o, bool done)
	{
		if (done)
		{
			EFQ_Ui.Pic(root, "ObKind", "check", EFQ_OLIVE2);
			EFQ_Ui.Tint(root, "ObBoxBg", EFQ_OLIVEBG);
			EFQ_Ui.Edge(root, "ObBoxEdge", EFQ_OLIVE);
		}
		else if (o.Failed)
		{
			EFQ_Ui.Pic(root, "ObKind", "cross", EFQ_RUST2);
			EFQ_Ui.Tint(root, "ObBoxBg", EFQ_RUSTBG);
			EFQ_Ui.Edge(root, "ObBoxEdge", EFQ_RUST);
		}
		else
		{
			EFQ_Ui.Pic(root, "ObKind", EFTK_UiFmt.KindIcon(o.Kind), EFQ_DIM);
		}
	}

	protected int SayLow(Widget root, TStringArray low, TStringArray marks, float room)
	{
		string first = EFTK_UiFmt.JoinWith(low, "  /  ");
		string second = EFTK_UiFmt.JoinWith(marks, "  /  ");
		string both = first + "  /  " + second;
		if (first == "")
		{
			first = second;
			second = "";
		}
		else if (second != "" && EFQ_Ui.TextW(both, 14, EFQ_F_HEAD) <= room)
		{
			first = both;
			second = "";
		}
		EFQ_Ui.Vis(root, "ObSub", first != "");
		EFQ_Ui.Vis(root, "ObSub2", second != "");
		EFQ_Ui.Say(root, "ObSub", EFQ_Ui.Cut(first, 14, room, EFQ_F_HEAD));
		EFQ_Ui.Say(root, "ObSub2", EFQ_Ui.Cut(second, 14, room, EFQ_F_HEAD));
		if (second != "")
			return 2;
		if (first != "")
			return 1;
		return 0;
	}

	protected string CarryLine(EFTK_ViewObjective o, out int ink)
	{
		bool pool = EFTK_Draw.IsPool(o);
		int carried = 0;
		bool blocked = false;
		foreach (EFTK_ViewLine line : o.Lines)
		{
			if (!line)
				continue;
			int useful = line.Owned;
			int lineLeft = line.Need - line.Have;
			if (!pool && useful > lineLeft)
				useful = lineLeft;
			if (useful > 0)
				carried = carried + useful;
			if (line.Blocked)
				blocked = true;
		}
		int left = o.Need - o.Have;
		if (left < 1)
			left = 1;
		if (carried > left)
			carried = left;
		ink = EFQ_DIM;
		if (carried <= 0)
			return EFTK_UiFmt.Tr("#STR_EFQ_carry_none");
		ink = EFQ_OLIVE2;
		string text = EFQ_Ui.Fill("#STR_EFQ_carry", carried.ToString(), left.ToString());
		if (blocked)
		{
			ink = EFQ_RUST2;
			text = text + ", " + EFTK_UiFmt.Tr("#STR_EFQ_attach");
		}
		return text;
	}

	protected void AddLines(Widget wrap, EFTK_ViewObjective o)
	{
		bool pool = EFTK_Draw.IsPool(o);
		array<EFTK_ViewLine> lines = new array<EFTK_ViewLine>();
		foreach (EFTK_ViewLine mine : o.Lines)
		{
			if (mine && mine.Owned > 0)
				lines.Insert(mine);
		}
		foreach (EFTK_ViewLine other : o.Lines)
		{
			if (other && other.Owned <= 0)
				lines.Insert(other);
		}
		int most = lines.Count();
		if (most > EFQ_ITEMS_MAX && !m_AllItems)
			most = EFQ_ITEMS_MAX - 1;
		for (int i = 0; i < most; i++)
		{
			EFTK_ViewLine line = lines[i];
			int got = line.Have + line.Owned;
			string count = "";
			bool enough = got >= line.Need;
			if (pool)
			{
				enough = got > 0;
				if (got > 0)
					count = "x" + EFQ_Ui.Num(got);
			}
			else
			{
				count = got.ToString() + " / " + line.Need.ToString();
			}
			AddItem(wrap, line, count, got > 0, enough);
		}
		AddMore(wrap, lines.Count() - most, 68);
	}

	protected void AddMore(Widget wrap, int rest, float tall)
	{
		Widget more = EFQ_Ui.More(wrap, rest, tall);
		if (!more)
			return;
		AddRoot(more);
		Widget btn = more.FindAnyWidget("EfqMoreBtn");
		if (btn)
			m_MoreBtns.Insert(btn);
	}

	protected void AddItem(Widget wrap, EFTK_ViewLine line, string count, bool some, bool enough)
	{
		Widget tile = EFQ_Ui.Make("item", wrap);
		if (!tile)
			return;
		tile.SetSize(EFQ_Ui.Px(EFQ_TILE), EFQ_Ui.Px(68));
		AddRoot(tile);
		EFQ_Ui.ItemOrIcon(tile, "ItPic", "ItIcon", line.ClassName, m_Previews);
		int most = 2;
		if (count == "")
		{
			most = 3;
			EFQ_Ui.Place(tile, "ItName", 62, 8, 156, 60, 68);
		}
		EFQ_Ui.Say(tile, "ItName", EFQ_Ui.CutLines(EFQ_Ui.NameOf(line.ClassName), 14, 152, EFQ_F_BODY, most));
		EFQ_Ui.Say(tile, "ItCount", count);
		if (enough)
		{
			EFQ_Ui.Tint(tile, "ItCount", EFQ_OLIVE2);
			EFQ_Ui.Edge(tile, "ItEdge", EFQ_OLIVELN);
		}
		else if (some)
		{
			EFQ_Ui.Tint(tile, "ItCount", EFQ_GOLD);
		}
		EFQ_Ui.Vis(tile, "ItFir", line.Fir);
		EFQ_Ui.Vis(tile, "ItWarn", line.Blocked);
	}

	protected void AddItems(Widget wrap, string label, array<ref EFTK_ViewLine> lines, bool toFind)
	{
		if (!lines || lines.Count() == 0)
			return;
		AddHead(wrap, label, "", EFQ_GOLD);
		foreach (EFTK_ViewLine line : lines)
		{
			if (!line)
				continue;
			string count = "";
			if (toFind)
				count = EFQ_Ui.Num(line.Owned) + " / " + EFQ_Ui.Num(line.Need);
			else if (line.Need > 1)
				count = "x" + EFQ_Ui.Num(line.Need);
			bool has = toFind && line.Owned >= line.Need;
			AddItem(wrap, line, count, line.Owned > 0, has);
		}
	}

	protected void AddCareful(Widget wrap, EFTK_ViewTask d)
	{
		TStringArray lines = new TStringArray();
		foreach (string rule : d.FailRules)
			lines.Insert(EFTK_UiFmt.Tr("#STR_EFTK_failure_condition") + " " + EFTK_UiFmt.Tr(rule));
		foreach (EFTK_ViewReward pen : d.Penalty)
		{
			if (pen)
				lines.Insert(EFTK_UiFmt.Tr("#STR_EFTK_failure_penalty") + ": " + PenaltyLine(pen, d.Trader));
		}
		if (d.Rivals.Count() > 0)
			lines.Insert(RivalsLine(d));
		if (lines.Count() == 0)
			return;
		AddHead(wrap, "#STR_EFQ_careful", "", EFQ_RUST2);
		foreach (string line : lines)
			AddPara(wrap, line, 17, EFQ_RUST2, EFQ_RUST, 8);
	}

	protected void AddRewards(Widget wrap, EFTK_ViewTask d)
	{
		bool paid = d.Status == EFTK_DONE;
		array<EFTK_ViewReward> sure = new array<EFTK_ViewReward>();
		array<EFTK_ViewReward> pick = new array<EFTK_ViewReward>();
		foreach (EFTK_ViewReward c : d.Choices)
		{
			if (c)
				pick.Insert(c);
		}
		foreach (EFTK_ViewReward r : d.Rewards)
		{
			if (!r)
				continue;
			if (r.Choice > 0)
				pick.Insert(r);
			else
				sure.Insert(r);
		}
		if (sure.Count() > 0)
		{
			string label = "#STR_EFQ_rewards";
			if (paid)
				label = "#STR_EFQ_got";
			AddHead(wrap, label, "", EFQ_GOLD);
			foreach (EFTK_ViewReward s : sure)
				AddTile(EFQ_Ui.Reward(wrap, s, d.Trader, paid, m_Previews));
		}
		if (d.ChoicePick > 0 && pick.Count() > 0)
		{
			AddHead(wrap, "#STR_EFTK_pick_one", d.ChoicePick.ToString(), EFQ_GOLD);
			for (int i = 0; i < pick.Count(); i++)
			{
				EFTK_TileHandle tile = EFQ_Ui.Reward(wrap, pick[i], d.Trader, paid, m_Previews);
				if (!tile)
					continue;
				int index = pick[i].Choice - 1;
				if (index < 0)
					index = i;
				tile.ChoiceIndex = index;
				bool picked = (m_ChoiceMask & (1 << index)) != 0;
				if (tile.SelPanel)
					tile.SelPanel.Show(picked);
				AddTile(tile);
			}
		}
		if (d.RandomDraws > 0 && d.RandomRows.Count() > 0)
		{
			AddHead(wrap, "#STR_EFQ_maybe", EFQ_Ui.Fill("#STR_EFQ_maybe_n", d.RandomDraws.ToString(), d.RandomRows.Count().ToString()), EFQ_GOLD);
			int most = d.RandomRows.Count();
			if (most > EFQ_DRAWS_MAX && !m_AllItems)
				most = EFQ_DRAWS_MAX - 1;
			for (int k = 0; k < most; k++)
				AddTile(EFQ_Ui.Reward(wrap, d.RandomRows[k], d.Trader, paid, m_Previews));
			AddMore(wrap, d.RandomRows.Count() - most, 88);
		}
	}

	protected void AddStory(Widget wrap, EFTK_ViewTask d)
	{
		string text = EFTK_Draw.BriefFor(d);
		string why = EFTK_Draw.LockReason(d);
		bool told = HintText(d, d.Actions) == why;
		if (told && why != "" && text.IndexOf(why) == 0)
			text = text.Substring(why.Length(), text.Length() - why.Length());
		text = text.Trim();
		string picture = "EFD_Tasks/GUI/pictures/task_" + d.Id.ToString() + ".paa";
		bool drawn = FileExist(picture);
		if (text != "" || drawn)
		{
			string who = d.TraderName;
			if (who == "")
				who = EFTK_UiFmt.TraderName(d.Trader);
			AddHead(wrap, EFQ_Ui.Fill("#STR_EFQ_from", EFTK_UiFmt.Upper(who)), "", EFQ_GOLD);
			if (drawn)
				AddPicture(wrap, picture);
		}
		if (text != "")
		{
			int ink = EFQ_TEXT2;
			if (d.Status == EFTK_FAILED)
				ink = EFQ_RUST2;
			AddPara(wrap, text, 18, ink, EFQ_KHAKI, 14);
		}
		TStringArray places = new TStringArray();
		string from = EFTK_UiFmt.JoinWith(d.GiverNames, ", ");
		if (from != "")
			places.Insert(EFQ_Ui.Fill("#STR_EFTK_accept_at", from));
		string back = EFTK_UiFmt.JoinWith(d.TurnInNames, ", ");
		if (back != "" && back != from)
			places.Insert(EFQ_Ui.Fill("#STR_EFTK_turn_in_at", back));
		if (places.Count() > 0)
			AddPara(wrap, EFTK_UiFmt.JoinWith(places, ", "), 15, EFQ_DIM, 0, 6);
	}

	protected void AddPicture(Widget wrap, string picture)
	{
		Widget root = EFQ_Ui.Make("picture", wrap);
		if (!root)
			return;
		root.SetSize(1, EFQ_Ui.Px(206));
		AddRoot(root);
		ImageWidget image = ImageWidget.Cast(root.FindAnyWidget("PcImage"));
		if (!image)
			return;
		image.LoadImageFile(0, picture);
		image.SetColor(EFQ_WHITE);
	}

	protected void AddNext(Widget wrap, EFTK_ViewTask d)
	{
		if (d.Status == EFTK_DONE)
			return;
		TStringArray names = new TStringArray();
		if (d.FollowUpId > 0 && d.FollowUpTitle != "")
			names.Insert(EFTK_UiFmt.Tr(d.FollowUpTitle));
		string key = "Complete " + d.Title + " first.";
		if (m_List)
		{
			foreach (EFTK_ViewRow r : m_List.Rows)
			{
				if (!r || r.Status != EFTK_LOCKED || r.Hint != key)
					continue;
				string name = EFTK_UiFmt.Tr(r.Title);
				if (names.Find(name) < 0)
					names.Insert(name);
			}
		}
		if (names.Count() == 0)
			return;
		AddHead(wrap, "#STR_EFQ_next", "", EFQ_GOLD);
		AddPara(wrap, EFTK_UiFmt.JoinWith(names, "   /   "), 17, EFQ_GOLD2, 0, 12);
	}

	override protected string HintText(EFTK_ViewTask d, int bits)
	{
		string text = super.HintText(d, bits);
		if (text != "" || !d)
			return text;
		if ((bits & EFTK_AB_COMPLETE) != 0)
			return EFTK_UiFmt.Tr("#STR_EFQ_h_complete");
		if ((bits & EFTK_AB_HANDIN) != 0)
			return EFTK_UiFmt.Tr("#STR_EFQ_h_hand");
		if ((bits & EFTK_AB_ACCEPT) != 0)
			return EFTK_UiFmt.Tr("#STR_EFQ_h_accept");
		if (d.Status == EFTK_DONE)
			return EFTK_UiFmt.Tr("#STR_EFQ_h_done");
		if (d.Status == EFTK_LOCKED || d.Status == EFTK_TIMED)
			return EFTK_Draw.LockReason(d);
		bool waits = d.Status == EFTK_AVAILABLE || d.Status == EFTK_READY || d.Status == EFTK_RESTARTABLE;
		if (waits && m_Anywhere && bits == 0)
			return EFTK_UiFmt.Tr("#STR_EFTK_hint_board_only");
		if (d.Status == EFTK_ACTIVE)
			return EFTK_UiFmt.Tr("#STR_EFQ_h_todo");
		return "";
	}

	override protected void RenderActions()
	{
		super.RenderActions();
		if (!m_Root)
			return;
		EFTK_ViewTask d = m_Detail;
		bool can = m_PrimaryAction >= 0;
		if (m_BtnPrimary)
		{
			bool shown = d != null && (can || (d.Status != EFTK_DONE && d.Status != EFTK_EXPIRED));
			m_BtnPrimary.Show(shown);
			if (can)
				EFQ_Ui.Paint(m_BtnPrimary, EFQ_GO);
			else
				EFQ_Ui.Paint(m_BtnPrimary, EFQ_GREY);
		}
		NamePrimary(d);
		EFQ_Ui.Paint(m_BtnAbandon, EFQ_REST);
		EFQ_Ui.Paint(m_BtnReplace, EFQ_REST);
		string word = "#STR_EFTK_btn_pin";
		int look = EFQ_REST;
		if (d && d.Pinned)
		{
			word = "#STR_EFTK_btn_unpin";
			look = EFQ_LIT;
		}
		EFQ_Ui.Paint(m_BtnPin, look);
		EFQ_Ui.Middle(m_BtnPin, EFTK_UiFmt.Tr(word), 15, 104, 42);

		string hint = "";
		if (d)
			hint = HintText(d, d.Actions);
		string mark = "warn";
		int ink = EFQ_GOLD;
		bool choose = d != null && m_PrimaryAction == EFTK_ACT_COMPLETE && d.ChoicePick > 0 && m_ChoiceMask == 0;
		if (can && !choose)
		{
			mark = "check";
			ink = EFQ_OLIVE;
		}
		else if (d && (d.Status == EFTK_LOCKED || d.Status == EFTK_TIMED))
		{
			mark = "lock";
			ink = EFQ_DIM;
		}
		else if (d && d.Status == EFTK_DONE)
		{
			mark = "check";
			ink = EFQ_OLIVE;
		}
		EFQ_Ui.Pic(m_Root, "HintIcon", mark, ink);
		EFQ_Ui.Vis(m_Root, "HintIcon", hint != "");
		if (!m_ActionHint)
			return;
		if (m_BtnHandAll)
		{
			bool handRest = d != null && (d.Actions & EFTK_AB_HANDIN) != 0 && m_PrimaryAction != EFTK_ACT_HANDIN;
			m_BtnHandAll.Show(handRest);
			EFQ_Ui.Paint(m_BtnHandAll, EFQ_LIT);
		}
		float x = 1040;
		x = PlaceButton(m_BtnAbandon, x, 110);
		x = PlaceButton(m_BtnReplace, x, 110);
		x = PlaceButton(m_BtnHandAll, x, 142);
		float room = x - 12 - 586;
		bool said = hint != "" && room > 150;
		m_ActionHint.Show(said);
		EFQ_Ui.Vis(m_Root, "HintIcon", said);
		EFQ_Ui.SetSizeOf(m_ActionHint, EFQ_Ui.FitSize(hint, 17, room - 6, 78, EFQ_F_BODY), EFQ_Ui.TextScale());
		m_ActionHint.SetText(hint);
		m_ActionHint.SetPos(586.0 / 1600, 858.0 / 944);
		m_ActionHint.SetSize(room / 1600, 78.0 / 944);
	}

	protected void NamePrimary(EFTK_ViewTask d)
	{
		Widget label = null;
		if (m_BtnPrimary)
			label = m_BtnPrimary.FindAnyWidget("BtnPrimaryLabel");
		if (!label)
			return;
		float room = 1;
		if (d && d.Status == EFTK_READY && PaysAnything(d))
		{
			room = 190.0 / 236;
			EFQ_Ui.Say(m_BtnPrimary, "BtnPrimaryLabel", EFTK_UiFmt.Tr("#STR_EFQ_collect"));
		}
		label.SetSize(room, 1);
	}

	protected bool PaysAnything(EFTK_ViewTask d)
	{
		return d.Rewards.Count() > 0 || d.Choices.Count() > 0 || d.RandomDraws > 0;
	}

	protected float PlaceButton(Widget button, float x, float wide)
	{
		if (!button || !button.IsVisible())
			return x;
		x = x - 8 - wide;
		button.SetPos(x / 1600, 872.0 / 944);
		return x;
	}

	override protected void PressPrimary()
	{
		if (m_Detail && m_PrimaryAction < 0 && DetailFresh())
		{
			string why = HintText(m_Detail, m_Detail.Actions);
			if (why != "")
				ShowBanner(why, 2, 4.0);
			return;
		}
		super.PressPrimary();
	}

	override protected void ShowBanner(string text, int tone, float seconds)
	{
		super.ShowBanner(text, tone, seconds);
		int fill = EFQ_GOLDBG;
		int ink = EFQ_GOLD2;
		if (tone == 1)
		{
			fill = EFQ_OLIVEBG;
			ink = EFQ_OLIVE2;
		}
		else if (tone == 2)
		{
			fill = EFQ_RUSTBG;
			ink = EFQ_RUST2;
		}
		float high = 20 + 20 * EFQ_Ui.Lines(text, 16, 700, EFQ_F_BOLD);
		if (m_BannerBg)
		{
			m_BannerBg.SetSort(EFQ_ABOVE - 10);
			m_BannerBg.SetColor(fill);
			m_BannerBg.SetPos(525.0 / 1600, (850 - high) / 944);
			m_BannerBg.SetSize(774.0 / 1600, high / 944);
		}
		if (m_BannerText)
		{
			m_BannerText.SetSort(EFQ_ABOVE - 10);
			m_BannerText.SetColor(ink);
			m_BannerText.SetPos(552.0 / 1600, (850 - high) / 944);
			m_BannerText.SetSize(720.0 / 1600, high / 944);
		}
	}

	override protected void PickChoice(int index)
	{
		super.PickChoice(index);
		if (m_ChoiceMask != 0 && m_BannerUntil > 0)
			HideBanner();
	}

	override protected void DismissComplete()
	{
		int next = 0;
		if (m_Complete)
		{
			EFTK_ViewRow row = FindRow(m_Complete.FollowUpId);
			if (row && row.Status == EFTK_LOCKED && !m_ShowLocked)
				m_Complete.FollowUpId = 0;
			next = m_Complete.FollowUpId;
		}
		super.DismissComplete();
		if (next > 0)
			ComeTo(next);
	}

	EFTK_ViewRow RowOf(int taskId)
	{
		EFTK_ViewRow row;
		if (m_ById && m_ById.Find(taskId, row))
			return row;
		return null;
	}

	int Selected()
	{
		return m_SelectedId;
	}

	EFQ_Bag Bag()
	{
		if (!m_Items)
			return null;
		return m_Items.Bag;
	}

	bool IsWaiting()
	{
		return m_PendingSerial > 0;
	}

	int Ask(int action, int taskId, int arg)
	{
		m_AskedAt = EFTK_ClientStore.Now();
		return EFTK_ClientStore.Send(action, taskId, arg, m_Context, m_Route);
	}

	float Pace()
	{
		return m_Pace;
	}

	void SlowDown()
	{
		if (m_Pace < EFQ_PACE_CALM)
			m_Pace = EFQ_PACE_CALM;
		else
			m_Pace = EFQ_PACE_SLOW;
	}

	bool MaySend()
	{
		float last = Math.Max(m_AskedAt, m_PendingAt);
		last = Math.Max(last, m_LastListAsk);
		last = Math.Max(last, m_LastDetailAsk);
		return EFTK_ClientStore.Now() - last >= m_Pace;
	}

	bool IsBusy(notnull EFTK_ViewList list)
	{
		if (list.Tone == 3)
			return true;
		string key = EFQ_Ui.Low(list.MessageKey);
		return key.IndexOf("busy") >= 0;
	}

	protected string ProgressOf(EFTK_ViewRow row)
	{
		return row.Status.ToString() + "." + row.Done.ToString() + "." + row.Pct.ToString();
	}

	protected string CarriedFor(EFTK_ViewTask d)
	{
		string sign = "";
		EFQ_Bag bag = Bag();
		if (!bag)
			return sign;
		foreach (EFTK_ViewObjective o : d.Objectives)
		{
			if (!o || o.Done)
				continue;
			foreach (EFTK_ViewLine line : o.Lines)
			{
				if (line)
					sign += bag.SignOf(line.ClassName);
			}
		}
		foreach (EFTK_ViewLine q : d.QuestItems)
		{
			if (q)
				sign += bag.SignOf(q.ClassName);
		}
		return sign;
	}

	protected EFQ_PageNote NoteOf(int taskId)
	{
		EFQ_PageNote note;
		if (s_Notes && s_Notes.Find(taskId, note))
			return note;
		return null;
	}

	bool IsPageKnown(EFTK_ViewRow row)
	{
		EFTK_ViewTask d = EFTK_ClientStore.CachedDetail(row.Id);
		EFQ_PageNote note = NoteOf(row.Id);
		if (!d || !note || d.Status != row.Status || d.Serial != note.Serial)
			return false;
		if (note.Progress != ProgressOf(row))
			return false;
		return note.Carried == CarriedFor(d);
	}

	protected bool IsPageOfHere(EFTK_ViewRow row)
	{
		if (!IsPageKnown(row))
			return false;
		EFQ_PageNote note = NoteOf(row.Id);
		if (note.Where != m_Context)
			return false;
		if (note.At >= m_BornAt)
			return true;
		if (EFTK_ClientStore.Now() - note.At > EFQ_PAGE_OLD)
			return false;
		vector here = EFQ_Ui.Here();
		return vector.Distance(note.Spot, here) < EFQ_PAGE_NEAR;
	}

	bool IsPageFresh(EFTK_ViewRow row)
	{
		return !m_ListOld && IsPageOfHere(row);
	}

	bool GoesHere(EFTK_ViewRow row)
	{
		if (!IsPageOfHere(row))
			return true;
		EFTK_ViewTask d = EFTK_ClientStore.CachedDetail(row.Id);
		int needs = EFTK_AB_HANDIN;
		if (row.Status == EFTK_READY)
			needs = EFTK_AB_COMPLETE;
		return (d.Actions & needs) != 0;
	}

	int PagesRead()
	{
		return m_PagesRead;
	}

	void OpenPages(notnull array<EFTK_ViewTask> pages)
	{
		if (!m_List)
			return;
		foreach (EFTK_ViewRow r : m_List.Rows)
		{
			if (!r || r.Status != EFTK_ACTIVE)
				continue;
			EFTK_ViewTask d = EFTK_ClientStore.CachedDetail(r.Id);
			if (d && d.Status == r.Status)
				pages.Insert(d);
		}
	}

	void QueuePages()
	{
		m_Prefetch.Clear();
		if (!m_List || !m_Items || m_ListOld)
			return;
		TIntArray paid = new TIntArray();
		if (m_HandAll)
			m_HandAll.WantPages(paid);
		foreach (int id : paid)
		{
			EFTK_ViewRow done = RowOf(id);
			if (done)
				QueuePage(done, EFQ_PAGES_MAX);
		}
		array<EFTK_ViewRow> asked = new array<EFTK_ViewRow>();
		HandRows(asked, false);
		foreach (EFTK_ViewRow a : asked)
		{
			if (!IsPageFresh(a))
				QueuePage(a, asked.Count() + paid.Count());
		}
		int named = EFTK_KindBit.Of(EFTK_OBJ_BUILD) | EFTK_KindBit.Of(EFTK_OBJ_QUESTITEM);
		foreach (EFTK_ViewRow r : m_List.Rows)
		{
			if (!r || r.Status != EFTK_ACTIVE)
				continue;
			bool wanted = m_Items.Has(r.Id) || (r.Kinds & named) != 0;
			if (wanted && !IsPageKnown(r))
				QueuePage(r, EFQ_PAGES_MAX);
		}
	}

	protected void QueuePage(EFTK_ViewRow row, int most)
	{
		if (m_Prefetch.Count() >= most || m_Prefetch.Find(row.Id) >= 0)
			return;
		if (m_PageSerial > 0 && row.Id == m_PageAsked)
			return;
		if (row.Id == m_SelectedId && EFTK_ClientStore.Now() - m_LastDetailAsk < 1.5)
			return;
		m_Prefetch.Insert(row.Id);
	}

	override protected void PrefetchOne()
	{
	}

	override protected void AskDetail(bool force)
	{
		if (m_Refused)
			m_DetailAskQueued = true;
		else
			super.AskDetail(force);
	}

	protected void NextPage()
	{
		if (!m_Shown || m_PendingSerial > 0)
			return;
		if (m_HandAll && m_HandAll.IsRunning())
			return;
		float now = EFTK_ClientStore.Now();
		if (m_PageSerial > 0)
		{
			if (now - m_PageAskedAt < EFQ_PAGE_LOST)
				return;
			m_PageSerial = 0;
			m_PagesLost++;
			SlowDown();
			if (m_PagesLost <= EFQ_PAGES_LOST && m_Prefetch.Find(m_PageAsked) < 0)
				m_Prefetch.Insert(m_PageAsked);
		}
		if (m_Prefetch.Count() == 0)
			return;
		if (m_SelectedId != 0 && m_DetailRetries < 4 && !DetailFresh())
			return;
		if (!MaySend())
			return;
		m_PageAsked = m_Prefetch[0];
		m_PageAskedAt = now;
		m_Prefetch.RemoveOrdered(0);
		m_PageSerial = Ask(EFTK_ACT_DETAIL, m_PageAsked, 0);
	}

	protected void NotePage(EFTK_ViewTask detail)
	{
		m_PagesRead++;
		if (m_PageSerial > 0 && detail.Serial == m_PageSerial)
			m_PageSerial = 0;
		EFTK_ViewRow row = RowOf(detail.Id);
		EFQ_Bag bag = Bag();
		if (row && bag && s_Notes)
		{
			bag.Look();
			EFQ_PageNote note = new EFQ_PageNote();
			note.Serial = detail.Serial;
			note.At = EFTK_ClientStore.Now();
			note.Progress = ProgressOf(row);
			note.Carried = CarriedFor(detail);
			note.Where = m_Context;
			note.Spot = EFQ_Ui.Here();
			s_Notes.Set(detail.Id, note);
		}
		if (m_Items)
			m_Items.Touch();
		if (m_HandAll)
			m_HandAll.Touch();
	}

	override protected void ApplyDetail(EFTK_ViewTask detail)
	{
		NotePage(detail);
		super.ApplyDetail(detail);
	}

	override protected void ApplyOtherDetail(EFTK_ViewTask detail)
	{
		NotePage(detail);
		super.ApplyOtherDetail(detail);
	}

	protected void NoteRows()
	{
		if (!m_ById)
			return;
		m_ById.Clear();
		foreach (EFTK_ViewRow r : m_List.Rows)
		{
			if (r)
				m_ById.Set(r.Id, r);
		}
	}

	override protected void ApplyList(EFTK_ViewList list)
	{
		m_ListOld = false;
		m_ListPart = false;
		m_List = list;
		NoteRows();
		bool refused = IsBusy(list);
		m_Refused = refused;
		super.ApplyList(list);
		m_Refused = false;
		if (m_PageSerial > 0 && list.Serial == m_PageSerial)
		{
			m_PageSerial = 0;
			refused = true;
		}
		if (refused)
			SlowDown();
		QueuePages();
		if (m_Items)
			m_Items.Touch();
		if (m_HandAll)
			m_HandAll.OnList(list);
	}

	override protected void ShowListMessage(EFTK_ViewList list)
	{
		if (m_HandAll && m_HandAll.IsRunning())
			return;
		if (m_PageSerial > 0 && list.Serial == m_PageSerial)
			return;
		super.ShowListMessage(list);
	}

	void HandRows(notnull array<EFTK_ViewRow> rows, bool collect)
	{
		if (!m_List)
			return;
		foreach (EFTK_ViewRow r : m_List.Rows)
		{
			if (!EFTK_Draw.HandAllTakes(r) || (collect && r.Status != EFTK_READY))
				continue;
			int at = rows.Count();
			while (at > 0 && CompareUsual(r, rows[at - 1]) < 0)
				at--;
			rows.InsertAt(r, at);
		}
	}

	void AskHandAll(bool collect)
	{
		if (!m_HandAll || !m_Root || m_ListPart)
			return;
		if (m_PendingSerial > 0)
		{
			ShowBanner(EFTK_UiFmt.Tr("#STR_EFTK_msg_busy"), 3, 3.0);
			return;
		}
		array<EFTK_ViewRow> rows = new array<EFTK_ViewRow>();
		HandRows(rows, collect);
		if (rows.Count() == 0)
		{
			string none = "#STR_EFTK_sim_handall_none";
			if (collect)
				none = "#STR_EFQ_col_nothing";
			ShowBanner(EFTK_UiFmt.Tr(none), 2, 4.0);
			return;
		}
		m_HandAll.Start(collect);
		if (m_HandAll.IsOpen())
			QueuePages();
		else if (!collect)
			m_Confirm.OpenModal(EFTK_UiFmt.Tr("#STR_EFQ_all_title"), EFTK_UiFmt.Tr("#STR_EFQ_all_ask"), "", "", EFTK_ACT_HANDALL, 0, 0);
		EFTK_Sound.Click();
	}

	void AfterHandAll(string text, bool finished)
	{
		if (text != "")
			ShowBanner(text, 1, 6.0);
		if (finished)
			EFTK_Sound.Complete();
		AskDetail(true);
	}

	void WantOpen(int taskId)
	{
		m_WantOpen = taskId;
	}

	int TakeWanted()
	{
		int id = m_WantOpen;
		m_WantOpen = 0;
		return id;
	}

	int HiddenBy(int taskId)
	{
		EFTK_ViewRow r = RowOf(taskId);
		int by = 0;
		if (!r)
			return by;
		if (!EFTK_KindFilter.Passes(r, m_KindGroup))
			by = by | EFQ_BY_KIND;
		if (m_Tab >= 0 && EFTK_UiFmt.TabOf(r.TaskType) != m_Tab)
			by = by | EFQ_BY_TAB;
		if (m_TraderFilter != "" && r.Trader != m_TraderFilter)
			by = by | EFQ_BY_TRADER;
		if (m_Search == "")
			return by;
		int kindWas = m_KindGroup;
		int tabWas = m_Tab;
		string traderWas = m_TraderFilter;
		m_KindGroup = 0;
		m_Tab = -1;
		m_TraderFilter = "";
		if (!PassesFilters(r))
			by = by | EFQ_BY_SEARCH;
		m_KindGroup = kindWas;
		m_Tab = tabWas;
		m_TraderFilter = traderWas;
		return by;
	}

	void OpenQuest(int taskId)
	{
		if (taskId == m_SelectedId)
			EFTK_Sound.Click();
		else
			SelectTask(taskId);
		ComeTo(taskId);
	}

	protected void ComeTo(int taskId)
	{
		ShowRow(taskId);
		m_ShowPasses = 2;
	}

	override void Update(float timeslice)
	{
		super.Update(timeslice);
		if (!m_Root)
			return;
		ReadPieces();
		AskListAgain();
		if (m_Items)
			m_Items.Update(timeslice);
		if (m_HandAll)
			m_HandAll.Update(timeslice);
		UpdateMotion(timeslice);
		NextPage();
		if (m_ShowPasses > 0)
		{
			m_ShowPasses--;
			ShowRow(m_SelectedId);
		}
		if (m_ListScroll && m_ListScroll.GetVScrollPos() != m_LinesAt)
			DrawLines();
		TrimLines();
		if (m_GrowPasses <= 0)
			return;
		m_GrowPasses--;
		Regrow();
	}

	protected void TrimLines()
	{
		if (!m_Heads)
			return;
		foreach (Widget head : m_Heads)
			EFQ_Ui.TrimLine(head, m_DetailScroll);
	}

	protected void Regrow()
	{
		if (!m_Grows)
			return;
		bool moved = false;
		foreach (EFQ_Grow g : m_Grows)
		{
			if (!g || !g.Body || !g.Root)
				continue;
			int wide;
			int high;
			g.Body.GetTextSize(wide, high);
			float real = high;
			real = Math.Round(real / g.LineHigh - 0.4) * g.LineHigh;
			if (real < g.TextH + g.LineHigh / 2 || real > g.TextH + g.LineHigh * 6)
				continue;
			g.Place(real);
			moved = true;
		}
		if (moved && m_DetailWrap)
			m_DetailWrap.Update();
	}

	bool IsAsking()
	{
		if (m_HandAll && m_HandAll.IsOpen())
			return true;
		if (m_SortBox && m_SortBox.IsOpen())
			return true;
		if (m_Confirm && m_Confirm.IsOpen())
			return true;
		return m_Complete && m_Complete.IsOpen();
	}

	void CloseBox()
	{
		if (m_HandAll && m_HandAll.IsOpen())
			m_HandAll.Leave();
		else if (m_SortBox && m_SortBox.IsOpen())
			m_SortBox.Shut();
		else if (m_Confirm && m_Confirm.IsOpen())
			m_Confirm.CloseModal();
		else if (m_Complete && m_Complete.IsOpen())
			DismissComplete();
	}

	override bool OnClick(Widget w, int x, int y, int button)
	{
		if (!w || button != MouseState.LEFT)
			return super.OnClick(w, x, y, button);
		if (m_HandAll && m_HandAll.IsOpen())
		{
			m_HandAll.OnClick(w);
			return true;
		}
		if (m_SortBox && m_SortBox.IsOpen())
		{
			int col = m_SortBox.OnClick(w);
			if (col == 0)
				return true;
			m_SortBox.Shut();
			if (col > 0)
				SortBy(col);
			return true;
		}
		if (IsAsking())
			return super.OnClick(w, x, y, button);
		if (w == m_BtnSort && m_SortBox)
		{
			m_SortBox.Open(m_SortCol, m_SortDesc);
			EFTK_Sound.Click();
			return true;
		}
		if (m_MoreBtns && m_MoreBtns.Find(w) >= 0)
		{
			m_AllItems = true;
			m_PageSig = "";
			RenderDetailArea();
			EFTK_Sound.Click();
			return true;
		}
		if (m_Items && m_Items.TaskOf(w) > 0)
		{
			WantOpen(m_Items.TaskOf(w));
			return true;
		}
		return super.OnClick(w, x, y, button);
	}

	override bool OnKeyPress(Widget w, int x, int y, int key)
	{
		if (m_HandAll && m_HandAll.IsOpen())
			return true;
		if (m_Root && !IsAsking())
		{
			if (key == KeyCode.KC_DOWN)
			{
				StepSelection(1);
				return true;
			}
			if (key == KeyCode.KC_UP)
			{
				StepSelection(-1);
				return true;
			}
		}
		return super.OnKeyPress(w, x, y, key);
	}

	protected void StepSelection(int step)
	{
		int at = -1;
		for (int i = 0; i < m_Visible.Count(); i++)
		{
			if (m_Visible[i] && m_Visible[i].Id == m_SelectedId)
				at = i;
		}
		int to = at + step;
		if (to < 0 || to >= m_Visible.Count())
			return;
		SelectTask(m_Visible[to].Id);
		ShowRow(m_SelectedId);
	}

	protected void ShowRow(int taskId)
	{
		if (!m_Lines || !m_ListScroll)
			return;
		foreach (EFQ_Line line : m_Lines)
		{
			if (!line.Quest || line.Quest.Id != taskId)
				continue;
			float at = m_ListScroll.GetVScrollPos();
			float low = line.Top + line.Tall - EFQ_Ui.Px(EFQ_LIST_HIGH);
			if (line.Top < at)
				m_ListScroll.VScrollToPos(line.Top);
			else if (low > at)
				m_ListScroll.VScrollToPos(low);
			return;
		}
	}
}
